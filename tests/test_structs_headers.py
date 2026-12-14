"""Headers de structs do jogador e do ator: compilam em 64 e 32 bits (os JLH_ASSERT_* valem)
e os ids de herói batem com o complemento do mapeamento."""
import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
INC = ROOT / "decomp/include"
PLAYER = INC / "structs/player.h"
ACTOR = INC / "structs/hero_actor.h"
ZIG = shutil.which("zig")

HEROES = ["SUPERMAN", "MARTIAN_MANHUNTER", "BATMAN", "WONDER_WOMAN", "FLASH",
          "GREEN_LANTERN_JOHN_STEWART", "ZATANNA", "GREEN_LANTERN_KYLE_RAYNER",
          "GREEN_LANTERN_HAL_JORDAN", "GREEN_ARROW", "AQUAMAN", "HAWKGIRL", "HUNTRESS"]


class StructHeaderText(unittest.TestCase):
    def test_hero_ids_0_to_12(self):
        text = PLAYER.read_text(encoding="utf-8")
        found = re.findall(r"JLH_HERO_(\w+) = (\d+)", text)
        self.assertEqual(found, [(n, str(i)) for i, n in enumerate(HEROES)])

    def test_power_buttons(self):
        text = ACTOR.read_text(encoding="utf-8")
        found = re.findall(r"JLH_POWER_(\w+) = (-?\d+)", text)
        self.assertEqual(found, [("NONE", "-1"), ("CROSS", "0"), ("CIRCLE", "1"),
                                 ("TRIANGLE", "2"), ("SQUARE", "3"), ("R1", "4")])

    def test_actions_and_size_assert(self):
        text = ACTOR.read_text(encoding="utf-8")
        self.assertIn("JLH_ACTION_DOWN = 0x0C", text)
        self.assertIn("JLH_ACTION_USING_POWER = 0x11", text)
        self.assertIn("JLH_ASSERT_SIZE(Player, 0xB8)", PLAYER.read_text(encoding="utf-8"))
        self.assertNotIn("JLH_ASSERT_SIZE(HeroActor", text)  # tamanho desconhecido

    def test_no_pointer_fields(self):
        for path in (PLAYER, ACTOR):
            for line in path.read_text(encoding="utf-8").splitlines():
                self.assertNotRegex(line.split("/*")[0], r"\*\s*\w+\s*;", f"{path.name}: {line}")

    def test_no_energy_cost_constants(self):
        for path in (PLAYER, ACTOR):
            self.assertNotRegex(path.read_text(encoding="utf-8").upper(), r"ENERGY_COST|POWER_COST")


@unittest.skipUnless(ZIG, "zig não encontrado")
class StructHeaderCompile(unittest.TestCase):
    def run_cc(self, target, source):
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp) / "t.c"
            src.write_text(source, encoding="utf-8")
            return subprocess.run([ZIG, "clang", "-cc1", "-triple", target, "-fsyntax-only",
                                   "-std=gnu89", "-ffreestanding", "-I", str(INC), str(src)],
                                  capture_output=True, text=True)

    BOTH = '#include "structs/player.h"\n#include "structs/hero_actor.h"\nint main(void) { return 0; }\n'

    def test_x86_64(self):
        r = self.run_cc("x86_64-unknown-linux-gnu", self.BOTH)
        self.assertEqual(r.returncode, 0, r.stderr)

    def test_x86_32(self):
        r = self.run_cc("i686-unknown-linux-gnu", self.BOTH)
        self.assertEqual(r.returncode, 0, r.stderr)

    def test_wrong_offset_fails(self):
        r = self.run_cc("x86_64-unknown-linux-gnu",
                        '#include "structs/player.h"\nJLH_ASSERT_OFFSET(Player, energy, 0x40);\n')
        self.assertNotEqual(r.returncode, 0)


if __name__ == "__main__":
    unittest.main()
