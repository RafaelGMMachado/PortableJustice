#!/usr/bin/env python3
"""Replay a PCSX2 GS dump (.gs or .gs.xz) with port/graphics, write the last frame and compare.

Builds the renderer if needed (tools/build_port.py). Outputs hold game images: keep them under
local-data/ (the default).
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_port  # noqa: E402
import gs_compare  # noqa: E402
import gs_image  # noqa: E402
import gsdump  # noqa: E402

DEFAULT_OUT = build_port.ROOT / "local-data" / "build" / "gs-replay"


class ReplayError(Exception):
    pass


def replay(exe, dump, output, extra=()) -> dict:
    """Runs the renderer on `dump`, writes `output` (.ppm or .png) and returns its report."""
    dump, output = Path(dump), Path(output).resolve()
    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output.parent) as work:
        try:
            raw = gsdump.decompress(dump.read_bytes(), dump.name)
        except (OSError, gsdump.DumpError) as error:
            raise ReplayError(f"{dump}: {error}") from error
        source, ppm, report = Path(work) / "dump.gs", Path(work) / "out.ppm", Path(work) / "report.json"
        source.write_bytes(raw)
        result = subprocess.run([str(exe), str(source), str(ppm), "--report", str(report), *map(str, extra)],
                                capture_output=True, text=True, encoding="utf-8", errors="replace")
        if result.returncode:
            raise ReplayError(f"gs_replay falhou ({result.returncode}): {result.stderr.strip()}")
        gs_image.write(output, *gs_image.read_ppm(ppm))
        return json.loads(report.read_text(encoding="utf-8"))


def replay_and_compare(exe, dump, output, frames, extra=(), tolerance=gs_compare.TOLERANCE) -> dict:
    """replay() plus one PPM per VSync at `<frames><n>.ppm` and the report's `comparacao`."""
    report = replay(exe, dump, output, [*extra, "--frames", Path(frames).resolve(), "--provenance"])
    try:
        expected = gs_compare.reference(dump)[2]
        report["comparacao"] = gs_compare.evaluate(report, Path(frames).resolve(), expected, tolerance)
    except (ValueError, gsdump.DumpError) as error:  # no screenshot, no VSync or another --size
        raise ReplayError(f"sem comparação: {error}") from error
    return report


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("dump", type=Path)
    parser.add_argument("-o", "--output", type=Path, help="imagem de saída (.ppm ou .png)")
    parser.add_argument("--report", type=Path, help="relatório JSON (padrão: ao lado da imagem)")
    parser.add_argument("--exe", type=Path, help="usa este gs_replay.exe em vez de compilar")
    parser.add_argument("--size", help="LARGURAxALTURA da saída (padrão: a do screenshot do dump)")
    parser.add_argument("--frames", action="store_true", help="grava também um PPM por VSync")
    parser.add_argument("--clear-display", action="store_true",
                        help="zera antes o buffer exibido no fim (prova que a imagem veio do replay)")
    parser.add_argument("--hardware", action="store_true", help="usa a GPU em vez do WARP")
    args = parser.parse_args(argv)

    name = args.dump.name.split(".gs")[0]
    output = (args.output or DEFAULT_OUT / f"{name}.ppm").resolve()
    report_path = args.report or output.with_suffix(".json")
    extra = ["--size", args.size] if args.size else []
    if args.clear_display:
        extra.append("--clear-display")
    if args.hardware:
        extra.append("--hardware")
    try:
        exe = args.exe or build_port.build()
        output.parent.mkdir(parents=True, exist_ok=True)
        if args.size:  # another size cannot be compared with the screenshot
            frames = ["--frames", output.with_name(output.stem + "_vsync")] if args.frames else []
            report = replay(exe, args.dump, output, extra + frames)
        else:
            with tempfile.TemporaryDirectory(dir=output.parent) as work:
                prefix = output.with_name(output.stem + "_vsync") if args.frames else Path(work) / "vsync"
                report = replay_and_compare(exe, args.dump, output, prefix, extra)
    except (build_port.BuildError, ReplayError) as error:
        print(f"erro: {error}", file=sys.stderr)
        return 1
    text = json.dumps(report, indent=2, ensure_ascii=False)
    report_path.write_text(text + "\n", encoding="utf-8")
    print(text)
    if "comparacao" in report:
        print(gs_compare.describe(report["comparacao"]))
    print(f"imagem: {output}")
    print(f"relatório: {report_path}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
