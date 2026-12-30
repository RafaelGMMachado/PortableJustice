"""Tabelas do lote 20261207-144320-001-fase8-001abf78 (não lê o ELF de referência)."""
import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from function_names import plain  # noqa: E402
BATCH = "20261207-144320-001-fase8-001abf78"
START, END = 0x001ABF78, 0x001CD518
# asm vazio não gera instrução: só segura a ordem ou o registrador no compilador do PS2 (docs/CODEGEN_MAP.md).
EMPTY_ASM = {"FUN_001ad6f8", "FUN_001c0750", "FUN_001c5478", "FUN_001cd318"}
# Instruções do PS2 aceitas em asm, sempre dentro de #ifdef __mips__, com a versão em C para o PC ao lado.
MIPS_ASM = {"max.s %0,%1,%2", "min.s %0,%1,%2", "abs.s %0,%1", "sync", "sync.p", "add %0,$0,$28", ""}
HEADERS = {"common.h", "ee_abi.h", "ee_float.h", "target_mask.h"}
ASM = re.compile(r'\b(?:asm|__asm__)\s*(?:(?:volatile|__volatile__)\s*)?\(\s*"([^"]*)"')


def split_mips(source):
    """Separa o texto em (comum e PC, só do PS2) pelos blocos #ifdef/#ifndef __mips__."""
    common, mips, stack = [], [], []
    for line in source.splitlines():
        directive = re.match(r"\s*#\s*(ifdef|ifndef|if|else|elif|endif)\b\s*(.*)", line)
        if directive:
            kind, rest = directive[1], directive[2].split()
            if kind in ("ifdef", "ifndef", "if"):
                stack.append(kind if kind != "if" and rest[:1] == ["__mips__"] else None)
            elif kind == "endif":
                stack.pop()
            elif stack[-1]:
                stack[-1] = {"ifdef": "ifndef", "ifndef": "ifdef"}[stack[-1]]
            continue
        (mips if "ifdef" in stack else common).append(line)
    return "\n".join(common), "\n".join(mips)


def table(path):
    lines = (ROOT / path).read_text(encoding="utf-8-sig").splitlines()
    return [line.split("\t") for line in lines if line and not line.startswith("#")]


def batch_c_rows():
    return [r for r in table("decomp/src/functions.tsv") if START <= int(r[1], 16) < END]


class Batch001abf78Tables(unittest.TestCase):
    def test_c_sources_are_plain_c(self):
        rows = batch_c_rows()
        self.assertTrue(rows)
        for row in rows:
            with self.subTest(name=row[0]):
                source = plain((ROOT / "decomp/src" / row[3]).read_text(encoding="utf-8"))
                common, mips = split_mips(source)
                for statement in ASM.findall(common):
                    if not (statement == "" and row[0] in EMPTY_ASM):
                        self.assertRegex(statement, r"^\.(extern|set)\b")
                for statement in ASM.findall(mips):
                    self.assertIn(statement, MIPS_ASM)
                # só os cabeçalhos do projeto são aceitos
                for line in re.findall(r"^\s*#\s*include.*$", source, re.M):
                    self.assertIn(line.strip(), {'#include "../include/%s"' % name for name in HEADERS})

    def test_instruction_outside_mips_block_is_seen(self):
        common, mips = split_mips('#ifdef __mips__\nasm("a");\n#else\nasm("b");\n#endif\nasm("c");')
        self.assertEqual((ASM.findall(common), ASM.findall(mips)), (["b", "c"], ["a"]))

    def test_skipped_are_not_in_c(self):
        names = {r[0] for r in table("decomp/src/functions.tsv")}
        for row in table("docs/matching/skipped.tsv"):
            if row[1] == BATCH:
                with self.subTest(name=row[0]):
                    self.assertNotIn(row[0], names)
                    self.assertTrue(row[2].strip())


if __name__ == "__main__":
    unittest.main()
