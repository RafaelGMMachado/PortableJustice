"""Fontes de terceiros (newlib) no build relocável: tabela de saltos própria e exceção de símbolo por função."""
from __future__ import annotations

import tempfile
import unittest
from pathlib import Path
from unittest import mock

from decomp.tools import relocatable_c as rc
from decomp.tools import tool_paths
from tests.test_jump_tables import game_body, table_block

ROOT = Path(__file__).resolve().parents[1]
jt = rc.jt
COMPILERS = tool_paths.compilers_dir()
HAS_TOOLCHAIN = (COMPILERS / "ee-gcc2.95.3-136").is_dir()

SECTION = ".text.code_00100000"
GCC_ASM = """\
\t.text
\t.globl\tf
\t.ent\tf
f:
\tlui\t$2,%hi($L20) # high
\taddiu\t$2,$2,%lo($L20) # low
\tj\t$4
\t.p2align 2
\t.rdata
\t.align\t4
$L20:
\t.word\t$L7
\t.word\t$L8
\t.text
\t.p2align 2
$L7:
\tjal\tmemcpy
$L8:
\tj\t$31
\t.end\tf
"""


class ExtractJumpTableTests(unittest.TestCase):
    def test_default_still_refuses_any_own_rodata(self):
        with self.assertRaisesRegex(ValueError, "dado próprio"):
            rc.extract_function(GCC_ASM, "f", {}, SECTION)

    def test_jump_table_block_is_kept_for_use_game_tables_to_remove(self):
        out = rc.extract_function(GCC_ASM, "f", {"memcpy": "FUN_0037de80", "f": "FUN_00100000"}, SECTION,
                                  jump_tables=True)
        lines = [line.strip() for line in out.splitlines()]
        self.assertEqual(lines[0], f'.section {SECTION}, "ax",@progbits')
        self.assertIn(".rdata", lines)
        self.assertIn("$L20:", lines)
        self.assertIn("jal\tFUN_0037de80", out)
        # a rotina que troca a tabela precisa reconhecer o bloco
        self.assertEqual(len(jt._local_table_blocks(out.splitlines())), 1)

    def test_other_own_data_is_refused_even_with_jump_tables(self):
        constant = GCC_ASM.replace("\t.word\t$L7\n", "\t.word\t0x3ff80000\n")
        with self.assertRaisesRegex(ValueError, "dado próprio"):
            rc.extract_function(constant, "f", {}, SECTION, jump_tables=True)
        with_data = GCC_ASM.replace("\tj\t$31\n", "\t.data\n\t.word\t1\n\tj\t$31\n")
        with self.assertRaisesRegex(ValueError, "dado próprio"):
            rc.extract_function(with_data, "f", {}, SECTION, jump_tables=True)

    def test_check_object_still_refuses_populated_data_sections(self):
        sections = [{"name": ".rodata", "size": 8, "align": 4, "type": 1, "offset": 0, "info": 0}]
        with tempfile.TemporaryDirectory() as temp, \
                mock.patch.object(rc.probe, "object_function", return_value=(bytes(8), [], None, [])), \
                mock.patch.object(rc.probe, "elf_sections", return_value=sections):
            o_path = Path(temp) / "x.o"
            o_path.write_bytes(b"")
            self.assertIn("dados próprios em .rodata", rc.check_object("f", o_path, 0x100000, 0x100008))


class OverrideFileTests(unittest.TestCase):
    def write(self, text: str) -> Path:
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        path = Path(tmp.name) / "o.tsv"
        path.write_text(text, encoding="utf-8")
        return path

    def test_parse_comments_and_missing_file(self):
        path = self.write("# c\nFUN_1\tmemcpy\tFUN_A  # fim\nFUN_1\tstrlen\tFUN_B\nFUN_2\tmemcpy\tFUN_C\n")
        self.assertEqual(rc.load_newlib_overrides(path),
                         {"FUN_1": {"memcpy": "FUN_A", "strlen": "FUN_B"}, "FUN_2": {"memcpy": "FUN_C"}})
        self.assertEqual(rc.load_newlib_overrides(path.with_name("nao-existe.tsv")), {})

    def test_malformed_and_duplicate_rows_are_refused(self):
        with self.assertRaises(SystemExit):
            rc.load_newlib_overrides(self.write("FUN_1\tmemcpy\n"))
        with self.assertRaises(SystemExit):
            rc.load_newlib_overrides(self.write("FUN_1\tmemcpy\tA\nFUN_1\tmemcpy\tB\n"))

    def test_repository_file_redirects_only_the_fread_memcpy(self):
        overrides = rc.load_newlib_overrides()
        self.assertEqual(overrides["FUN_0037deb0"], {"memcpy": "FUN_0037de80"})
        self.assertEqual(rc.load_newlib_map()["memcpy"][1], "FUN_00374a44")
        listed = {name: src for name, _s, _e, src in rc.rows(ROOT / "decomp/src/functions.tsv")}
        self.assertTrue(listed["FUN_0037deb0"].endswith("libc/stdio/fread.c::fread"))
        self.assertTrue(listed["FUN_00377b80"].endswith("libc/stdlib/strtod.c::_strtod_r"))


class SymbolExceptionTests(unittest.TestCase):
    """build_one entrega ao passo de C o nome do jogo certo: a exceção vale só para a função dela."""

    def renames(self, overrides: dict, game_function: str) -> dict:
        seen: dict = {}

        def fake(compiler, name, start, source, symbol, flags, work, rename, size, tables=None):
            seen.update(rename)

        with tempfile.TemporaryDirectory() as temp, \
                mock.patch.object(rc, "build_third_party", fake), \
                mock.patch.object(rc, "check_object", return_value=None), \
                mock.patch.object(rc, "load_newlib_map", return_value={"memcpy": (0x374A44, "FUN_00374a44")}), \
                mock.patch.object(rc, "load_newlib_overrides", return_value=overrides):
            err, _hit = rc.build_one({}, (game_function, 0x100000, 0x100010, Path(temp) / "x.c", None, "fread", None),
                                     rc.THIRD_PARTY_FLAGS, "", Path(temp), None)
        self.assertIsNone(err)
        return seen

    def test_exception_applies_only_to_its_function(self):
        overrides = {"FUN_0037deb0": {"memcpy": "FUN_0037de80"}}
        self.assertEqual(self.renames(overrides, "FUN_0037deb0")["memcpy"], "FUN_0037de80")
        self.assertEqual(self.renames(overrides, "FUN_00100000")["memcpy"], "FUN_00374a44")
        self.assertEqual(self.renames({}, "FUN_0037deb0")["memcpy"], "FUN_00374a44")

    def test_exception_changes_the_cache_key(self):
        with tempfile.TemporaryDirectory() as temp:
            source = Path(temp) / "libc" / "f.c"
            source.parent.mkdir()
            source.write_text("int f;\n", encoding="utf-8")
            plain = rc.third_party_key(source, "fread", {"memcpy": "FUN_00374a44"})
            other = rc.third_party_key(source, "fread", {"memcpy": "FUN_0037de80"})
            self.assertNotEqual(plain, other)


SWITCH = ("extern void a(int);\nvoid f(int x)\n{\n    switch (x) {\n"
          + "".join(f"    case {i}: a({i * 3 + 1}); break;\n" for i in range(6)) + "    }\n}\n")
CONSTANT = 'const char *f(void)\n{\n    return "abc";\n}\n'  # a string literal vai para .rdata


@unittest.skipUnless(HAS_TOOLCHAIN, "toolchain fixado indisponível")
class ThirdPartyTableBuildTests(unittest.TestCase):
    """relocatable_c.prepare com o compilador real, fonte de terceiros (`arquivo.c::símbolo`) e um "jogo"
    montado a partir do próprio objeto: tabela igual é aceita, tabela diferente e outro dado são recusados."""

    START = 0x100000

    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self._tmp.cleanup)
        self.root = Path(self._tmp.name)
        self.compiler = next(c for c in rc.probe.candidates(COMPILERS, ["sn-2.95.3-136"])
                             if c["id"] == "sn-2.95.3-136+loop6")

    def game_from_compiler(self, source: str):
        (self.root / "f.c").write_text(source, encoding="utf-8")
        s, o = self.root / "probe.s", self.root / "probe.o"
        self.assertTrue(rc.probe.compile_s(self.compiler, self.root / "f.c", rc.THIRD_PARTY_FLAGS, s, "-S")[0])
        self.assertTrue(rc.probe.sn_assemble(self.compiler["assembler"], s, o)[0])
        obj = jt.read_object(o, "f")
        refs, tables = [], {}
        for off, (kind, shndx, field) in sorted(obj.local_references().items()):
            table = f"jtbl_{0x300000 + field:08X}"
            refs.append((off, "lui" if kind == jt.R_MIPS_HI16 else "addiu", table))
            if kind == jt.R_MIPS_LO16:
                tables[table] = obj.local_table(shndx, field, 6)
        return len(obj.words()) * 4, refs, tables

    def prepare(self, size, refs, tables, work="work", cache=None):
        asm = self.root / "text.s"
        asm.write_text(f'.section .text.code_{self.START:08x}, "ax",@progbits\n'
                       + game_body("FUN_00100000", self.START, refs), encoding="utf-8")
        rodata = self.root / "rodata.s"
        rodata.write_text("".join(table_block(n, [f".L{self.START + o:08X}" for o in offs])
                                  for n, offs in tables.items()), encoding="utf-8")
        (self.root / "functions.tsv").write_text(
            f"FUN_00100000 {self.START:#x} {self.START + size:#x} f.c{rc.THIRD_PARTY_SEP}f\n", encoding="utf-8")
        stats: dict = {}
        rc.prepare(asm, self.root / "functions.tsv", self.root, self.root / work, COMPILERS, False, cache, 1, stats, rodata)
        return self.root / work, rodata, stats

    def test_equal_table_is_accepted_and_points_to_the_game_table(self):
        size, refs, tables = self.game_from_compiler(SWITCH)
        self.assertEqual(len(tables), 1)
        work, rodata, _ = self.prepare(size, refs, tables)
        obj = jt.read_object(work / "FUN_00100000.o", "FUN_00100000")
        self.assertEqual(obj.local_references(), {})
        self.assertEqual({off: s["name"] for off, s, _k, _w in obj.text_relocations() if s["name"].startswith("jtbl_")},
                         {off: table for off, _op, table in refs})
        self.assertFalse([s for s in obj.sections if s["name"] in (".rodata", ".rdata") and s["size"]])
        specs, replaced = jt.load_manifest((work / rc.JTBL_MANIFEST).read_text(encoding="utf-8"))
        out = jt.rewrite_rodata(rodata.read_text(encoding="utf-8"), specs, replaced)
        for offs in tables.values():
            for off in offs:
                self.assertIn(f".word FUN_00100000 + 0x{off:X}\n", out)

    def test_different_table_is_refused(self):
        size, refs, tables = self.game_from_compiler(SWITCH)
        entries = tables["jtbl_00300000"]
        entries[0], entries[1] = entries[1], entries[0]
        with self.assertRaises(SystemExit) as cm:
            self.prepare(size, refs, tables)
        self.assertIn("difere de jtbl_00300000", str(cm.exception))

    def test_cache_gives_the_same_object(self):
        size, refs, tables = self.game_from_compiler(SWITCH)
        cache = self.root / "cache"
        first, _, st1 = self.prepare(size, refs, tables, "w1", cache)
        second, _, st2 = self.prepare(size, refs, tables, "w2", cache)
        self.assertEqual((st1["misses"], st2["hits"]), (1, 1))
        for name in ("FUN_00100000.o", "FUN_00100000.s", "FUN_00100000.section.s", rc.JTBL_MANIFEST):
            self.assertEqual((first / name).read_bytes(), (second / name).read_bytes(), name)

    def test_own_constant_in_rodata_is_still_refused(self):
        (self.root / "f.c").write_text(CONSTANT, encoding="utf-8")
        (self.root / "text.s").write_text(
            f'.section .text.code_{self.START:08x}, "ax",@progbits\nnonmatching FUN_00100000, 0x10\n'
            "glabel FUN_00100000\nendlabel FUN_00100000\n", encoding="utf-8")
        (self.root / "functions.tsv").write_text(
            f"FUN_00100000 {self.START:#x} {self.START + 0x10:#x} f.c{rc.THIRD_PARTY_SEP}f\n", encoding="utf-8")
        with self.assertRaises(SystemExit) as cm:
            rc.prepare(self.root / "text.s", self.root / "functions.tsv", self.root, self.root / "work", COMPILERS, False)
        self.assertIn("dado próprio", str(cm.exception))


if __name__ == "__main__":
    unittest.main()
