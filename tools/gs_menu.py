#!/usr/bin/env python3
"""Separate the CPU-uploaded background video of a GS dump from what the game draws over it.

The menu has a video in the background (Bink: the CPU uploads a frame every VSync and the game copies it to
the screen canvas as full-width sprites), so a pixel comparison against the PCSX2 capture mixes the video
(another instant) with what the port draws. This module:

1. finds the video layer in the primitives (tools/gs_prims.py): textured sprites without blending, from a
   PSMCT32 texture, that tile the whole canvas width in one VSync interval (FATO per dump: boxes and texture
   blocks are reported; that it IS a video is HIPÓTESE for dumps the person did not confirm);
2. replays the dump twice with every upload into those texture blocks replaced by flat black / flat white
   (only the RGB bytes; alpha is kept) and classifies each pixel by how much it moved: game, mixed (video seen
   through a translucent layer) or pure video (tools/gs_compare.video_classes);
3. reports the ±8 percentage of the port frame against the capture in each class, and, for dumps of the same
   menu taken at different instants, how much the capture itself varies between them.

Nothing here changes the ±8 tolerance or picks a frame by percentage. Outputs hold game images: keep them
under local-data/.
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gs_compare  # noqa: E402
import gs_image  # noqa: E402
import gs_prims  # noqa: E402
import gsdump  # noqa: E402

COVER_MIN = 0.95  # the video sprites of one interval must fill this share of their bounding box
WIDTH_MIN = 0.95  # ... and span this share of the frame buffer width
GRID = 8          # canvas pixels per cell when counting covered area

# Dumps of the 5th round, by the id in the file name (date+time). Labels come from the PCSX2 screenshot
# embedded in each dump (FATO), not from the person's list: 20261209193701 is gameplay and 20261209193725 is
# the pause menu over the frozen game, neither is the main menu.
MENUS = {
    "20261209193639": ("menu principal", "menu principal (vídeo de fundo)"),
    "20261209194642": ("menu principal", "menu principal (vídeo de fundo, outro instante)"),
    "20261209193717": ("poderes do Superman", "menu de personagem: poderes do Superman"),
    "20261209194620": ("poderes do Superman", "menu de personagem: poderes do Superman, outro instante"),
    "20261209193725": ("pausa", "menu de pausa sobre o jogo parado"),
    "20261209193701": ("jogo", "não é menu: jogo com HUD (chefe Darkseid)"),
}


def dump_id(name: str) -> str:
    """'Justice_League_Heroes_SLUS-21304_20261209193639' -> '20261209193639'."""
    return name.split(".gs")[0].replace(" ", "_").rsplit("_", 1)[-1]


def menu_label(name: str):
    """(group, label) of a known menu dump, or None."""
    return MENUS.get(dump_id(name))


def find_video(analysis) -> dict | None:
    """The video layer of the dump, or None. See the module docstring, item 1."""
    best = None
    by_interval = {}
    for prim in analysis.prims:
        texture, frame = prim["textura"], prim["quadro"]
        if (prim["tipo"] == "sprite" and texture and frame and not prim["alfa"] and texture["psm"] == "PSMCT32"
                and frame["largura"]):
            by_interval.setdefault((prim["vsync"], frame["base"], frame["largura"]), []).append(prim)
    for (interval, base, width), group in sorted(by_interval.items()):
        x0, y0 = min(p["x0"] for p in group), max(0.0, min(p["y0"] for p in group))
        x1, y1 = min(width, max(p["x1"] for p in group)), max(p["y1"] for p in group)
        if x1 - x0 < WIDTH_MIN * width or y1 <= y0:
            continue
        cells = set()
        for p in group:
            for cx in range(int(max(p["x0"], 0) // GRID), int(min(p["x1"], width) // GRID)):
                for cy in range(int(max(p["y0"], 0) // GRID), int(p["y1"] // GRID)):
                    cells.add((cx, cy))
        box_cells = ((x1 - x0) // GRID) * ((y1 - y0) // GRID)
        cover = len(cells) / box_cells if box_cells else 0.0
        if cover >= COVER_MIN and (best is None or cover > best["cobertura"]):
            best = {"intervalo": interval, "base_do_quadro": base, "largura_do_quadro": width,
                    "caixa": [x0, y0, x1, y1], "cobertura": round(cover, 3), "primitivas": len(group),
                    "texturas": sorted({p["textura"]["base"] for p in group})}
    return best


def payload_offsets(raw: bytes, dump: gsdump.GsDump) -> list[int]:
    """Byte offset in `raw` of the data of every packet of `dump` (the packets in the order of parse)."""
    position = 8 + struct.unpack_from("<I", raw, 4)[0] + dump.header["state_size"] + gsdump.REGISTERS_SIZE
    offsets = []
    for packet in dump.packets:
        if packet.kind == gsdump.TRANSFER:
            offsets.append(position + 6)
            position += 6 + len(packet.data)
        elif packet.kind == gsdump.VSYNC:
            offsets.append(position + 1)
            position += 2
        elif packet.kind == gsdump.READ_FIFO:
            offsets.append(position + 1)
            position += 5
        else:
            offsets.append(position + 1)
            position += 1 + len(packet.data)
        if packet.data and raw[offsets[-1]:offsets[-1] + len(packet.data)] != packet.data:
            raise gsdump.DumpError("desvio ao localizar os dados de um pacote do dump")
    return offsets


def neutralize(raw: bytes, dump: gsdump.GsDump, analysis, textures, value: int) -> tuple[bytes, int]:
    """`raw` with the RGB of every PSMCT32 upload into the texture blocks `textures` set to `value`;
    returns (new bytes, number of pixels changed)."""
    offsets = payload_offsets(raw, dump)
    out, changed = bytearray(raw), 0
    wanted = set(textures)
    for run in analysis.runs:
        destination = run["destino"]
        if not destination or destination["psm"] != "PSMCT32" or destination["dbp"] not in wanted:
            continue
        start = offsets[run["pacote"]] + run["inicio"]
        for at in range(start, start + run["tamanho"], 4):  # R, G, B, A: alpha stays
            out[at:at + 3] = bytes((value,) * 3)
            changed += 1
    return bytes(out), changed


def split_dump(exe, dump_path, vsyncs: int, tolerance: int = gs_compare.TOLERANCE, extra=()) -> dict:
    """Layer split of one dump: {"video": None} when it has no video layer, else the video description and
    `classes`, one pixel-class image (gs_compare.video_classes) per VSync, from replays with flat black and
    flat white video."""
    import gs_replay
    dump_path = Path(dump_path)
    raw = gsdump.decompress(dump_path.read_bytes(), dump_path.name)
    dump = gsdump.parse(raw)
    video = find_video(gs_prims.analyze(dump, last_vsync=0))  # the layer is drawn in every interval
    if video is None:
        return {"video": None}
    analysis = gs_prims.analyze(dump)
    frames = {}
    with tempfile.TemporaryDirectory() as tmp:
        for name, value in (("preto", 0), ("branco", 255)):
            patched, changed = neutralize(raw, dump, analysis, video["texturas"], value)
            if not changed:
                raise gsdump.DumpError("nenhum envio de dados para as texturas do vídeo foi encontrado")
            path = Path(tmp) / f"{name}.gs"
            path.write_bytes(patched)
            report = gs_replay.replay_and_compare(exe, path, Path(tmp) / f"{name}.ppm", Path(tmp) / f"{name}_v",
                                                  extra=extra, tolerance=tolerance)
            if len(report["quadros_detalhe"]) != vsyncs:
                raise gsdump.DumpError("o dump alterado tem outro número de VSync que o original")
            frames[name] = [gs_image.read_ppm(Path(tmp) / f"{name}_v{k}.ppm")[2] for k in range(vsyncs)]
    return {"video": video,
            "classes": [gs_compare.video_classes(frames["preto"][k], frames["branco"][k]) for k in range(vsyncs)]}


def no_video_classes(expected: bytes) -> bytes:
    """Every pixel is "jogo" when the dump has no video layer."""
    return bytes(len(expected) // 3)


def measure(frames: list, expected: bytes, classes: list, details: list, used: int, initial: bytes,
            tolerance: int = gs_compare.TOLERANCE) -> dict:
    """The numbers of one dump. `frames`: port image per VSync; `classes`: pixel classes per VSync;
    `details`: the replay report's `quadros_detalhe`; `initial`: the picture of PCSX2's own memory at the start
    of the dump composed by the port (nothing drawn by the port). Keys:
      oficial        ±tolerance of the used VSync split by class (the total is the official percentage);
      por_vsync      the same split for every VSync, with its field and inheritance (a VSync that still shows
                     what was rendered before the dump has no valid split: only its total);
      limite_memoria the PCSX2 memory picture x the capture split by the classes of the used VSync: what the
                     capture comparison gives with no drawing at all by the port;
      criterio_a     criterion A (see criterion_a()): the outside-the-video region of `oficial` against the limit."""
    result = {"oficial": gs_compare.split_agreement(frames[used], expected, classes[used], tolerance),
              "por_vsync": [{"vsync": k, "campo": details[k].get("campo"), "herdado": details[k].get("herdado"),
                             **(gs_compare.split_agreement(frames[k], expected, classes[k], tolerance)
                                if not details[k].get("herdado") else
                                {"total": gs_compare.agreement(frames[k], expected, classes[k], [0, 1, 2], tolerance)})}
                            for k in range(len(frames))],
              "limite_memoria": gs_compare.split_agreement(initial, expected, classes[used], tolerance)}
    result["criterio_a"] = criterion_a(result)
    return result


CRITERIO_A_MARGEM = 2.0  # points below the composition limit that still pass (decided by the person, option A)


def criterion_a(split: dict, margin: float = CRITERIO_A_MARGEM) -> dict | None:
    """Criterion A of docs/port/GRAPHICS_MENU_CRITERIO.md (DECIDIDO 2026-12-10): only the region outside the video
    (game + translucent) counts; the video is ignored; the threshold is the composition limit of the dump itself:
    `port >= limite - margin`. `split` is `measure()`'s result. None when the region is empty (no pixel to judge).
    The ±8 tolerance is not touched here."""
    port = split["oficial"]["fora_do_video"]["porcentagem"]
    limit = split["limite_memoria"]["fora_do_video"]["porcentagem"]
    if port is None or limit is None:
        return None
    verdict = {"port": port, "limite": limit, "margem": margin, "passa": port >= limit - margin}
    # Information only (the decision is the region above): the same test on the "jogo" class alone, because the
    # translucent class shows the video of another instant than the capture's.
    game = split["oficial"].get("jogo", {}).get("porcentagem")
    game_limit = split["limite_memoria"].get("jogo", {}).get("porcentagem")
    if game is not None and game_limit is not None:
        verdict["so_jogo"] = {"port": game, "limite": game_limit, "passa": game >= game_limit - margin}
    return verdict


def layer_summary(analysis, video: dict | None, interval: int, screen=(640, 480)) -> list[dict]:
    """Groups of what the game drew over the background in one VSync interval, in screen pixels (FATO: boxes
    of the primitives; the canvas -> screen scale is the ratio of the screen to the video box, HIPÓTESE for
    the vertical axis, within a few pixels)."""
    width = video["largura_do_quadro"] if video else 1280
    height = video["caixa"][3] if video else 448
    sx, sy = screen[0] / width, screen[1] / height
    groups = {}
    for prim in analysis.prims:
        if prim["vsync"] != interval or prim["quadro"] is None or prim["quadro"]["largura"] != width:
            continue
        texture = prim["textura"]
        if video and texture and texture["base"] in video["texturas"] and not prim["alfa"]:
            continue
        key = (prim["tipo"], texture and (texture["psm"], texture["tw"], texture["th"], texture["base"]), prim["alfa"])
        g = groups.setdefault(key, {"n": 0, "x0": 1e9, "y0": 1e9, "x1": -1e9, "y1": -1e9})
        g["n"] += 1
        g["x0"], g["y0"] = min(g["x0"], prim["x0"]), min(g["y0"], prim["y0"])
        g["x1"], g["y1"] = max(g["x1"], prim["x1"]), max(g["y1"], prim["y1"])
    out = []
    for (kind, texture, alpha), g in groups.items():
        box = [max(0, round(g["x0"] * sx)), max(0, round(g["y0"] * sy)),
               min(screen[0], round(g["x1"] * sx)), min(screen[1], round(g["y1"] * sy))]
        out.append({"tipo": kind, "textura": None if texture is None else
                    {"psm": texture[0], "tw": texture[1], "th": texture[2], "bloco": texture[3]},
                    "alfa": alpha, "primitivas": g["n"], "caixa_na_tela": box})
    return out


def instants(first: dict, second: dict, tolerance: int = gs_compare.TOLERANCE) -> dict:
    """How much two dumps of the same menu differ where both show the same layer. Each side holds `image`
    (port), `expected` (capture) and `classes`. `captura` is capture x capture (what PCSX2 itself varies
    between the instants: the limit of what a comparison can prove); `port` is port x port; `porta_vs_captura`
    is each side's own comparison, for the same pixels."""
    result = {}
    for name, wanted in (("jogo", {0}), ("video", {2}), ("fora_do_video", {0, 1})):
        common = bytes(1 if a in wanted and b in wanted else 0 for a, b in zip(first["classes"], second["classes"]))
        entry = {"parcela": gs_compare.agreement(first["expected"], first["expected"], common, [1], tolerance)["parcela"],
                 "captura": gs_compare.agreement(first["expected"], second["expected"], common, [1], tolerance)["porcentagem"],
                 "port": gs_compare.agreement(first["image"], second["image"], common, [1], tolerance)["porcentagem"],
                 "port_vs_captura": [gs_compare.agreement(side["image"], side["expected"], common, [1], tolerance)["porcentagem"]
                                     for side in (first, second)]}
        result[name] = entry
    return result


def main(argv=None) -> int:
    import build_port
    import gs_replay
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("dump", type=Path)
    parser.add_argument("--exe", type=Path)
    parser.add_argument("--layers", action="store_true", help="lista também o que o jogo desenhou por cima")
    parser.add_argument("--weave", action="store_true", help="compõe os dois campos (gs_replay --weave)")
    args = parser.parse_args(argv)
    extra = ["--weave"] if args.weave else []
    try:
        exe = args.exe or build_port.build()
        with tempfile.TemporaryDirectory() as tmp:
            report = gs_replay.replay_and_compare(exe, args.dump, Path(tmp) / "u.ppm", Path(tmp) / "v", extra=extra)
            used = report["comparacao"]["usado"]
            details = report["quadros_detalhe"]
            frames = [gs_image.read_ppm(Path(tmp) / f"v{k}.ppm")[2] for k in range(len(details))]
            initial = gs_image.read_ppm(Path(tmp) / "vinicial.ppm")[2]
        expected = gs_compare.reference(args.dump)[2]
        split = split_dump(exe, args.dump, len(details), extra=extra)
    except (OSError, ValueError, gsdump.DumpError, gs_replay.ReplayError, build_port.BuildError) as error:
        print(f"erro: {error}", file=sys.stderr)
        return 1
    if split["video"] is None:
        print("sem camada de vídeo detectada: toda a imagem é 'jogo'")
        classes = [no_video_classes(expected)] * len(details)
    else:
        print(json.dumps(split["video"], ensure_ascii=False))
        classes = split["classes"]
    print(json.dumps(measure(frames, expected, classes, details, used, initial), ensure_ascii=False, indent=1))
    if args.layers and split["video"]:
        analysis = gs_prims.analyze(gsdump.load(args.dump))
        for group in layer_summary(analysis, split["video"], max(0, used - 1)):
            print(json.dumps(group, ensure_ascii=False))
    return 0


if __name__ == "__main__":
    sys.exit(main())
