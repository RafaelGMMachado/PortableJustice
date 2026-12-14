import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import make_ps2recomp_config as m  # noqa: E402

CENSUS = {
    "text_start": "0x00100000", "text_end": "0x00100040",
    "functions": [
        {"name": "FUN_00100020", "start": "0x00100020", "size": 32, "status": "c"},
        {"name": "FUN_00100000", "start": "0x00100000", "size": 24, "status": "asm"},
    ],
    "gaps": [{"start": "0x00100018", "size": 8, "kind": "dead_code"}],
}
ASM = """dlabel jtbl_00200000
/* 200000 */ .word .L00100004
/* 200004 */ .word .L00100008
/* 200008 */ .word 0x00000000
enddlabel jtbl_00200000
dlabel jtbl_00200010
/* x */ .word 0x12345678
enddlabel jtbl_00200010
"""


class MakeConfigTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.dir = Path(self.tmp.name)
        self.census = self.dir / "functions.json"
        self.census.write_text(json.dumps(CENSUS), encoding="utf-8")
        (self.dir / "asm").mkdir()
        (self.dir / "asm" / "a.s").write_text(ASM, encoding="utf-8")

    def tearDown(self):
        self.tmp.cleanup()

    def run_gen(self, out, asm=True):
        return m.generate(self.census, self.dir / out, Path("X:/ro/SLUS_213.04"),
                          self.dir / "asm" if asm else None)

    def test_csv_format_sorted_and_without_dead_code(self):
        csv, _ = self.run_gen("o")
        self.assertEqual(csv.read_text(encoding="utf-8").splitlines(), [
            "Name,Start,End,Size",
            "FUN_00100000,0x00100000,0x00100018,24",
            "FUN_00100020,0x00100020,0x00100040,32"])

    def test_toml_has_elf_and_clean_jump_table_only(self):
        _, toml = self.run_gen("o")
        text = toml.read_text(encoding="utf-8")
        self.assertIn('input = "X:/ro/SLUS_213.04"', text)
        self.assertIn("address = 0x00200000", text)
        self.assertIn("{ index = 0, target = 0x00100004 }, { index = 1, target = 0x00100008 }", text)
        self.assertNotIn("00200010", text)

    def test_two_runs_identical(self):
        a = [p.read_bytes() for p in self.run_gen("o")]
        b = [p.read_bytes() for p in self.run_gen("o")]
        self.assertEqual(a, b)

    def test_overlap_rejected(self):
        bad = dict(CENSUS, functions=[
            {"name": "a", "start": "0x00100000", "size": 32},
            {"name": "b", "start": "0x00100010", "size": 16}])
        self.census.write_text(json.dumps(bad), encoding="utf-8")
        with self.assertRaises(ValueError):
            self.run_gen("o", asm=False)

    def test_real_census_loads_without_overlap(self):
        rows = m.load_functions(m.DEFAULT_CENSUS)
        self.assertGreater(len(rows), 10000)


if __name__ == "__main__":
    unittest.main()
