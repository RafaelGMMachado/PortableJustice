#!/usr/bin/env python3
"""Compare replayed frames with the screenshot embedded in a GS dump.

`gs_compare.py <dump>` replays the dump and lists every VSync; `gs_compare.py <image> <dump>`
compares one PPM. A pixel matches when R, G and B are each within the tolerance (default 8). The
difference image shows matching pixels as a dark grey copy of the reference and the others in red,
brighter the larger the error.

Which frame is used: the screenshot shows the screen when the dump starts, before any packet, so
no VSync of the replay is that same moment. The one used is the first VSync whose picture owes
nothing to what was rendered before the dump (`herdado` = 0), never the best percentage.
"""
from __future__ import annotations

import argparse
import struct
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gs_image  # noqa: E402
import gsdump  # noqa: E402

TOLERANCE = 8


def reference(dump_path) -> tuple[int, int, bytes]:
    """The embedded screenshot (RGBA in the dump) as RGB."""
    dump_path = Path(dump_path)
    data = gsdump.decompress(dump_path.read_bytes(), dump_path.name)
    header = gsdump.parse(data).header
    width, height = header["width"], header["height"]
    if header["screenshot_size"] != width * height * 4 or not width:
        raise gsdump.DumpError("o dump não tem screenshot RGBA do tamanho declarado")
    start = 8 + header["screenshot_offset"]
    pixels = data[start:start + header["screenshot_size"]]
    rgb = bytearray(width * height * 3)
    for channel in range(3):
        rgb[channel::3] = pixels[channel::4]
    return width, height, bytes(rgb)


def compare(image: bytes, expected: bytes, tolerance: int = TOLERANCE) -> tuple[float, int, bytes]:
    """(percentage of matching pixels, largest channel error, difference image)."""
    if len(image) != len(expected):
        raise ValueError("as imagens têm tamanhos diferentes")
    difference = bytearray(len(expected))
    matching = largest = 0
    for at in range(0, len(expected), 3):
        error = max(abs(image[at] - expected[at]), abs(image[at + 1] - expected[at + 1]),
                    abs(image[at + 2] - expected[at + 2]))
        largest = max(largest, error)
        if error <= tolerance:
            matching += 1
            grey = (expected[at] + expected[at + 1] + expected[at + 2]) // 12
            difference[at:at + 3] = bytes((grey, grey, grey))
        else:
            difference[at] = min(255, 96 + error * 2)
    return 100.0 * matching / (len(expected) // 3), largest, bytes(difference)


# Region classes of the reference: the largest channel step to the right or down neighbour.
FLAT_MAX, EDGE_MIN = 6, 40
REGION_NAMES = ("liso", "textura", "borda")


def regions(image: bytes, expected: bytes, width: int, tolerance: int = TOLERANCE) -> dict:
    """Share of the picture and ±tolerance percentage in smooth areas, textures and edges of the reference.

    Smooth: the reference changes by at most FLAT_MAX per channel between neighbours; edge: by at least
    EDGE_MIN; texture: in between. A smooth area that does not match is a colour/blend/timing difference;
    edges and textures also move with any sub-pixel shift of the reference.
    """
    stride = width * 3
    total, matching = [0, 0, 0], [0, 0, 0]
    for at in range(0, len(expected), 3):
        step = 0
        if (at // 3 + 1) % width:
            step = max(abs(expected[at] - expected[at + 3]), abs(expected[at + 1] - expected[at + 4]),
                       abs(expected[at + 2] - expected[at + 5]))
        if at + stride < len(expected):
            step = max(step, abs(expected[at] - expected[at + stride]), abs(expected[at + 1] - expected[at + stride + 1]),
                       abs(expected[at + 2] - expected[at + stride + 2]))
        kind = 0 if step <= FLAT_MAX else 2 if step >= EDGE_MIN else 1
        total[kind] += 1
        if (abs(image[at] - expected[at]) <= tolerance and abs(image[at + 1] - expected[at + 1]) <= tolerance
                and abs(image[at + 2] - expected[at + 2]) <= tolerance):
            matching[kind] += 1
    count = sum(total) or 1
    return {name: {"parcela": round(100.0 * total[i] / count, 3),
                   "porcentagem": round(100.0 * matching[i] / total[i], 3) if total[i] else None}
            for i, name in enumerate(REGION_NAMES)}


def best_shift(image: bytes, expected: bytes, width: int, radius: int = 2, tolerance: int = TOLERANCE,
               row_step: int = 4) -> dict:
    """Diagnostic only: the whole-picture shift (dx, dy in output pixels, |d| <= radius) of the port picture
    that gives the most pixels within tolerance, searched on every `row_step`-th row; ties go to the smaller
    shift. A reference that is displaced as a whole (different capture) shows up here; the official
    percentage never uses it."""
    height = len(expected) // 3 // width
    rows = range(0, height, row_step)

    def score(dx, dy):
        matching = counted = 0
        lo, hi = max(0, -dx), min(width, width - dx)
        for y in rows:
            sy = y + dy
            if not 0 <= sy < height:
                continue
            a = (sy * width + lo + dx) * 3
            b = (y * width + lo) * 3
            for k in range(0, (hi - lo) * 3, 3):
                counted += 1
                if (abs(image[a + k] - expected[b + k]) <= tolerance and
                        abs(image[a + k + 1] - expected[b + k + 1]) <= tolerance and
                        abs(image[a + k + 2] - expected[b + k + 2]) <= tolerance):
                    matching += 1
        return matching / counted if counted else 0.0

    candidates = sorted(((dx, dy) for dy in range(-radius, radius + 1) for dx in range(-radius, radius + 1)),
                        key=lambda d: (abs(d[0]) + abs(d[1]), d))
    best = max(candidates, key=lambda d: score(*d))  # max keeps the first of equals: the smaller shift
    dx, dy = best
    shifted = bytearray(len(expected))
    for y in range(height):
        sy = y + dy
        if not 0 <= sy < height:
            continue
        for x in range(max(0, -dx), min(width, width - dx)):
            shifted[(y * width + x) * 3:(y * width + x) * 3 + 3] = image[(sy * width + x + dx) * 3:(sy * width + x + dx) * 3 + 3]
    percentage = compare(bytes(shifted), expected, tolerance)[0] if (dx or dy) else compare(image, expected, tolerance)[0]
    return {"dx": dx, "dy": dy, "porcentagem": round(percentage, 3), "raio": radius}


# Menu split (tools/gs_menu.py): how much of each pixel depends on the CPU-uploaded background video. The port
# frame is rendered twice with the video replaced by flat black and flat white; a pixel that does not move
# between the two does not show the video at all ("jogo"), one that moves by (almost) the full range is pure
# video, and the rest sees the video through a translucent game layer ("misto"). The two limits are choices
# (HIPÓTESE), not measurements: 16/255 is about 6% of the video showing, 240/255 about 94%.
CLASS_NAMES = ("jogo", "misto", "video")
GAME_MAX, VIDEO_MIN = 16, 240
CLASS_COLORS = {0: (225, 225, 225), 1: (205, 170, 60), 2: (60, 90, 170)}


def video_classes(black: bytes, white: bytes, game_max: int = GAME_MAX, video_min: int = VIDEO_MIN) -> bytes:
    """One byte per pixel: 0 jogo, 1 misto, 2 video, from the port frames rendered with flat black / white video."""
    if len(black) != len(white):
        raise ValueError("as imagens têm tamanhos diferentes")
    classes = bytearray(len(black) // 3)
    for pixel in range(len(classes)):
        at = pixel * 3
        spread = max(abs(white[at] - black[at]), abs(white[at + 1] - black[at + 1]), abs(white[at + 2] - black[at + 2]))
        classes[pixel] = 0 if spread <= game_max else 2 if spread >= video_min else 1
    return bytes(classes)


def class_image(classes: bytes) -> bytes:
    return b"".join(bytes(CLASS_COLORS[c]) for c in classes)


def agreement(image: bytes, expected: bytes, classes: bytes, wanted, tolerance: int = TOLERANCE) -> dict:
    """Share of the picture in the classes `wanted` and the ±tolerance percentage of `image` x `expected` there."""
    wanted = set(wanted)
    total = matching = 0
    for pixel, kind in enumerate(classes):
        if kind not in wanted:
            continue
        total += 1
        at = pixel * 3
        if (abs(image[at] - expected[at]) <= tolerance and abs(image[at + 1] - expected[at + 1]) <= tolerance
                and abs(image[at + 2] - expected[at + 2]) <= tolerance):
            matching += 1
    return {"parcela": round(100.0 * total / (len(classes) or 1), 3),
            "porcentagem": round(100.0 * matching / total, 3) if total else None}


def split_agreement(image: bytes, expected: bytes, classes: bytes, tolerance: int = TOLERANCE) -> dict:
    """±tolerance percentage of the whole picture split as `total`, `jogo`, `misto`, `video` and `fora_do_video`
    (game + translucent: everything but the pure video)."""
    out = {name: agreement(image, expected, classes, [i], tolerance) for i, name in enumerate(CLASS_NAMES)}
    out["fora_do_video"] = agreement(image, expected, classes, [0, 1], tolerance)
    out["total"] = agreement(image, expected, classes, [0, 1, 2], tolerance)
    return out


def select_frame(details) -> tuple[int, str]:
    """(VSync to compare, why), from the report's `quadros_detalhe`; percentages play no part."""
    if not details:
        raise ValueError("o dump não tem VSync")
    inherited = [frame["herdado"] for frame in details]
    best = min(inherited)
    index = inherited.index(best)
    if best == 0:
        return index, ("primeiro VSync que não herda nada do que foi renderizado antes do dump: é o mais "
                       "próximo, no tempo, da captura entre os desenhados só pelo port")
    return index, (f"nenhum VSync é independente do que foi renderizado antes do dump; este é o de menor "
                   f"herança ({best:.3f}%), o primeiro em caso de empate")


def evaluate(report: dict, prefix, expected: bytes, tolerance: int = TOLERANCE) -> dict:
    """Percentages of the PPMs `<prefix>inicial.ppm` and `<prefix><vsync>.ppm` of a replay report."""
    def percentage(name):
        image = gs_image.read_ppm(f"{prefix}{name}.ppm")[2]
        return round(compare(image, expected, tolerance)[0], 3)

    frames = [{"vsync": i, "base": frame["base"], "herdado": frame["herdado"], "porcentagem": percentage(i)}
              for i, frame in enumerate(report["quadros_detalhe"])]
    used, reason = select_frame(report["quadros_detalhe"])
    return {"tolerancia": tolerance,
            "inicial": {"base": report["quadro_inicial"]["base"], "porcentagem": percentage("inicial")},
            "quadros": frames, "usado": used, "porcentagem": frames[used]["porcentagem"], "motivo": reason}


def describe(evaluation: dict) -> str:
    initial = evaluation["inicial"]
    lines = [f"pixels a até ±{evaluation['tolerancia']} por canal, contra a captura do dump (tirada no começo dele):",
             f"  começo (buffer {initial['base']}): {initial['porcentagem']:.3f}%  "
             "[memória gravada pelo PCSX2, nada desenhado pelo port]"]
    for frame in evaluation["quadros"]:
        mark = "  <- usado" if frame["vsync"] == evaluation["usado"] else ""
        lines.append(f"  VSync {frame['vsync']} (buffer {frame['base']}): {frame['porcentagem']:.3f}%  "
                     f"herdado {frame['herdado']:.3f}%{mark}")
    lines.append(f"usado: VSync {evaluation['usado']}, {evaluation['porcentagem']:.3f}%: {evaluation['motivo']}")
    return "\n".join(lines)


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("image", type=Path, nargs="?",
                        help="PPM gravado pelo gs_replay; sem ele, o dump é reproduzido e todo VSync é comparado")
    parser.add_argument("dump", type=Path)
    parser.add_argument("--diff", type=Path, help="imagem de diferença (.png ou .ppm)")
    parser.add_argument("--save-reference", type=Path, help="grava o screenshot do dump (.png ou .ppm)")
    parser.add_argument("--tolerance", type=int, default=TOLERANCE)
    parser.add_argument("--min", type=float, help="sai com código 1 abaixo desta porcentagem")
    parser.add_argument("--exe", type=Path, help="usa este gs_replay.exe em vez de compilar")
    args = parser.parse_args(argv)
    import build_port  # these two are only needed to replay; gs_replay imports this module
    import gs_replay
    try:
        ref_width, ref_height, expected = reference(args.dump)
        with tempfile.TemporaryDirectory() as tmp:
            image_path, evaluation = args.image, None
            if image_path is None:
                output = Path(tmp) / "ultimo.ppm"
                report = gs_replay.replay_and_compare(args.exe or build_port.build(), args.dump, output,
                                                      frames=Path(tmp) / "vsync", tolerance=args.tolerance)
                evaluation = report["comparacao"]
                image_path = Path(tmp) / f"vsync{evaluation['usado']}.ppm"
            width, height, image = gs_image.read_ppm(image_path)
        if (width, height) != (ref_width, ref_height):
            raise ValueError(f"imagem {width}x{height}, referência {ref_width}x{ref_height}")
        percentage, largest, difference = compare(image, expected, args.tolerance)
        if args.diff:
            gs_image.write(args.diff, width, height, difference)
        if args.save_reference:
            gs_image.write(args.save_reference, width, height, expected)
    except (OSError, ValueError, gsdump.DumpError, struct.error, build_port.BuildError,
            gs_replay.ReplayError) as error:
        print(f"erro: {error}", file=sys.stderr)
        return 2
    if evaluation:
        print(describe(evaluation))
    else:
        print(f"pixels a até ±{args.tolerance} por canal: {percentage:.3f}% (maior erro de canal: {largest})")
    return 1 if args.min is not None and percentage < args.min else 0


if __name__ == "__main__":
    sys.exit(main())
