#!/usr/bin/env python3
"""Cruza os JR/JALR que o PS2Recomp não resolveu com o asm do decomp.

Entrada: o log do `ps2_recomp` (linhas `unresolved JR/JALR at 0x...`) e o asm versionado
(`decomp/asm/cod/000000.s`). Para cada ponto: se é `jalr` (chamada indireta, ponteiro de função) ou
`jr` (salto indireto: switch), e, para os `jr`, se a função já referencia alguma tabela `jtbl_`
(`known`) ou não (`sem_tabela`: candidata a tabela que falta no censo).
Só lê; usa apenas o log e o asm do projeto, nenhum código do PS2Recomp. Saída determinística.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LOG_RE = re.compile(r"function=(\S+) addr=0x[0-9a-fA-F]+ - unresolved JR/JALR at ((?:0x[0-9a-fA-F]+ ?)+);")
INSN_RE = re.compile(r"/\*\s*\S+\s+([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]{8}\s*\*/\s+(\w+)\s*(.*)")
LABEL_RE = re.compile(r"^glabel\s+(\S+)")


def read_asm(path: Path):
    insn: dict[int, tuple[str, str]] = {}
    uses_table: set[str] = set()
    func = ""
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        m = LABEL_RE.match(line)
        if m:
            func = m.group(1)
            continue
        m = INSN_RE.search(line)
        if m:
            insn[int(m.group(1), 16)] = (m.group(2), m.group(3).strip())
            if "jtbl_" in line:
                uses_table.add(func)
    return insn, uses_table


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("log", type=Path, help="log do ps2_recomp")
    ap.add_argument("--asm", type=Path, default=ROOT / "decomp/asm/cod/000000.s")
    ap.add_argument("--out", type=Path, help="TSV com um ponto por linha")
    a = ap.parse_args()
    insn, uses_table = read_asm(a.asm)
    rows = []
    for line in a.log.read_text(encoding="utf-8", errors="replace").splitlines():
        m = LOG_RE.search(line)
        if not m:
            continue
        for tok in m.group(2).split():
            addr = int(tok, 16)
            mn, ops = insn.get(addr, ("?", ""))
            if mn == "jalr":
                kind = "jalr"
            elif mn == "jr":
                kind = "jr_ra" if ops.startswith("$ra") else ("jr_known" if m.group(1) in uses_table else "jr_sem_tabela")
            else:
                kind = "fora_do_asm"
            rows.append((addr, m.group(1), kind, f"{mn} {ops}".strip()))
    rows = sorted(set(rows))
    if a.out:
        a.out.write_text("addr\tfunction\tkind\tinsn\n" + "".join(
            f"0x{r[0]:08x}\t{r[1]}\t{r[2]}\t{r[3]}\n" for r in rows), encoding="utf-8", newline="\n")
    counts: dict[str, int] = {}
    funcs: dict[str, set[str]] = {}
    for r in rows:
        counts[r[2]] = counts.get(r[2], 0) + 1
        funcs.setdefault(r[2], set()).add(r[1])
    print(f"pontos: {len(rows)}")
    for k in sorted(counts):
        print(f"  {k:15s} {counts[k]:5d} pontos em {len(funcs[k]):4d} funções")
    return 0


if __name__ == "__main__":
    sys.exit(main())
