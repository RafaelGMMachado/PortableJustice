#!/usr/bin/env python3
"""Gera a entrada do PS2Recomp (referência/oráculo) a partir do censo de funções.

Escreve em um diretório de trabalho FORA do repositório (padrão: `JLH-ps2recomp-work` ao lado da pasta do repositório, ou `$JLH_PS2RECOMP_WORK`):
  - `jlh_functions.csv`  Name,Start,End,Size  (só funções do censo; `dead_code` e padding são lacunas
                         do censo e por isso nunca aparecem; `end` é exclusivo);
  - `jlh_config.toml`    ELF de entrada (somente leitura), CSV, pasta de saída e, se `--asm-dir` for
                         dado, as tabelas de salto (`jtbl_`) do asm do splat.
Nenhum código do PS2Recomp é usado aqui; o formato do TOML foi conferido contra o clone (config_manager.cpp). Saída determinística (ordem por endereço,
sem datas), então duas execuções geram arquivos idênticos.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_CENSUS = ROOT / "docs/census/functions.json"
DEFAULT_OUT = Path(os.environ.get("JLH_PS2RECOMP_WORK") or (ROOT.parent / "JLH-ps2recomp-work"))
ELF_REL = Path("local-data/target/SLUS_213.04")

_BLOCK = re.compile(r"(?ms)^dlabel (jtbl_[0-9A-Fa-f]{8})[ \t]*$(.*?)^enddlabel \1[ \t]*$")
_WORD = re.compile(r"\.word\s+(\S+)\s*$")
_TARGET = re.compile(r"\.L([0-9A-Fa-f]{8})")


def load_functions(census_path: Path) -> list[tuple[str, int, int, int]]:
    """[(name, start, end, size)] ordenado por endereço; valida sobreposição e tamanho."""
    data = json.loads(census_path.read_text(encoding="utf-8"))
    rows = []
    for fn in data["functions"]:
        start, size = int(fn["start"], 16), int(fn["size"])
        if size <= 0 or start % 4 or size % 4:
            raise ValueError(f"{fn['name']}: início/tamanho inválidos (0x{start:08x}, {size})")
        rows.append((fn["name"], start, start + size, size))
    rows.sort(key=lambda r: (r[1], r[0]))
    for a, b in zip(rows, rows[1:]):
        if a[2] > b[1]:
            raise ValueError(f"funções sobrepostas: {a[0]} e {b[0]}")
    return rows


def render_csv(rows: list[tuple[str, int, int, int]]) -> str:
    lines = ["Name,Start,End,Size"]
    lines += [f"{n},0x{s:08x},0x{e:08x},{z}" for n, s, e, z in rows]
    return "\n".join(lines) + "\n"


def parse_jump_tables(asm_text: str) -> list[tuple[int, list[int]]]:
    """[(endereço da tabela, [destinos])] de blocos `dlabel jtbl_XXXXXXXX` limpos
    (`.word .L<end>` seguidos só de zeros). Blocos fora do padrão são ignorados."""
    out = []
    for block in _BLOCK.finditer(asm_text):
        targets: list[int] = []
        padding = False
        ok = True
        for line in block.group(2).splitlines():
            if not line.strip():
                continue
            word = _WORD.search(line)
            label = _TARGET.fullmatch(word.group(1)) if word else None
            if label and not padding:
                targets.append(int(label.group(1), 16))
            elif word and word.group(1) == "0x00000000":
                padding = True
            else:
                ok = False
                break
        if ok and targets:
            out.append((int(block.group(1)[5:], 16), targets))
    return sorted(out)


def render_toml(elf: str, csv_path: str, out_dir: str,
                tables: list[tuple[int, list[int]]]) -> str:
    q = lambda s: '"' + s.replace("\\", "/") + '"'
    lines = [
        "# Gerado por tools/make_ps2recomp_config.py; não editar à mão.",
        "# Formato conferido contra o config_manager.cpp do PS2Recomp (ccc1655).",
        "[general]",
        f"input = {q(elf)}",
        f"ghidra_output = {q(csv_path)}",
        f"output = {q(out_dir)}",
        "",
    ]
    for addr, targets in tables:
        lines.append("[[jump_tables.table]]")
        lines.append(f"address = 0x{addr:08x}")
        lines.append("entries = [" + ", ".join(
            f"{{ index = {i}, target = 0x{t:08x} }}" for i, t in enumerate(targets)) + "]")
        lines.append("")
    return "\n".join(lines)


def resolve_elf(arg: str | None) -> Path:
    if arg:
        return Path(arg)
    main_repo = os.environ.get("ORQ_MAIN_REPO")
    if not main_repo:
        raise SystemExit("defina ORQ_MAIN_REPO ou passe --elf")
    return Path(main_repo) / ELF_REL


def generate(census: Path, out_dir: Path, elf: Path, asm_dir: Path | None) -> list[Path]:
    rows = load_functions(census)
    tables: list[tuple[int, list[int]]] = []
    if asm_dir:
        seen: dict[int, list[int]] = {}
        for path in sorted(asm_dir.rglob("*.s")):
            for addr, targets in parse_jump_tables(path.read_text(encoding="utf-8", errors="replace")):
                seen[addr] = targets
        tables = sorted(seen.items())
    out_dir.mkdir(parents=True, exist_ok=True)
    csv_path, toml_path = out_dir / "jlh_functions.csv", out_dir / "jlh_config.toml"
    csv_path.write_text(render_csv(rows), encoding="utf-8", newline="\n")
    toml_path.write_text(render_toml(elf.as_posix(), csv_path.as_posix(),
                                     (out_dir / "generated").as_posix(), tables),
                         encoding="utf-8", newline="\n")
    return [csv_path, toml_path]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--census", type=Path, default=DEFAULT_CENSUS)
    ap.add_argument("--out-dir", type=Path, default=DEFAULT_OUT)
    ap.add_argument("--elf", help="padrão: $ORQ_MAIN_REPO/local-data/target/SLUS_213.04 (só leitura)")
    ap.add_argument("--asm-dir", type=Path, help="asm do splat com os blocos jtbl_ (opcional)")
    a = ap.parse_args()
    for p in generate(a.census, a.out_dir, resolve_elf(a.elf), a.asm_dir):
        print(p)
    return 0


if __name__ == "__main__":
    sys.exit(main())
