import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import function_names  # noqa: E402

SRC = ROOT / "decomp/src"


class FunctionNamesTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        rows = [line.split("\t") for line in function_names.OUT.read_text(encoding="utf-8").splitlines() if line[0] != "#"]
        cls.names = {int(at, 16): name for at, name, _, _ in rows}
        cls.rows = rows

    def test_one_name_for_each(self):
        listed = (ROOT / "decomp/config/symbol_addrs.txt").read_text(encoding="utf-8")
        self.assertEqual(len(set(self.names.values())), len(self.rows))
        self.assertEqual([name for name in self.names.values() if not re.fullmatch(r"[A-Za-z_]\w*", name)], [])
        self.assertEqual(set(self.names.values()) & set(re.findall(r"^(\w+) = ", listed, re.M)), set())

    def test_the_names_do_what_they_say(self):
        """O que se lê no C de cada uma."""
        for at, name in {0x100D20: "script_sin1000", 0x103B58: "script_timerMsgSetTime", 0x326368: "script_floatstr", 0x1002C0: "Blocker_construct", 0x268320: "TileActor_construct", 0x326E38: "FBitmap_destroy",
                         0x217308: "SpellPowerKick_destroy", 0x30A080: "boss_WMLeader_destroy", 0x39D620: "WMLeaderStateAttack_destroy",
                         0x162950: "task_deathTask", 0x14BE00: "task_drawFloorSprites", 0x374BEC: "lib_memset", 0x176EC0: "lump_get",
                         0x3942B0: "StandardCreature_v10", 0x3942B8: "StandardCreature_v11"}.items():
            self.assertEqual(self.names[at], name)

    def test_they_agree_with_the_comments(self):
        """Quem escreveu o C de uma função não conhecia estes nomes, e muitas vezes disse que ela era um construtor ou um destrutor."""
        seen = {"construct": 0, "destroy": 0}
        for at, name in self.names.items():
            path = SRC / f"FUN_{at:08x}.c"
            said = path.exists() and re.match(r"\s*/\*[\s*]*(?:FUN_\w+:\s*)?(constru|destru)(?:t|ct)or", path.read_text(encoding="utf-8", errors="replace"), re.I)
            if said:
                kind = "construct" if said[1].lower() == "constru" else "destroy"
                self.assertIn(f"_{kind}", name, path.name)
                seen[kind] += 1
        self.assertGreater(seen["construct"], 100)
        self.assertGreater(seen["destroy"], 20)

    def test_the_chosen_ones_are_needed(self):
        """Um nome escolhido à mão só vale para quem não tem um do executável."""
        chosen = [line.split("\t") for line in function_names.CHOSEN.read_text(encoding="utf-8").splitlines() if line[0] != "#"]
        listed = {int(at, 16): (name, source) for at, name, source, _ in self.rows}
        self.assertEqual([row for row in chosen if row[2] not in ("chosen", "library") or listed[int(row[0], 16)] != (row[1], row[2])], [])
        self.assertGreater(len(chosen), 300)

    def test_code(self):
        include = '#include "../include/function_names.h"'
        code = '/* FUN_00100d20 */\r\nextern int FUN_00100d20(void *);\r\nasm(".extern FUN_00100d20, 4");\r\n#define X FUN_00100d20\r\nint a = FUN_00100d20(0) + FUN_00142d50(1);\r\n'
        named = function_names.named(code, include)
        self.assertEqual(named, '/* FUN_00100d20 */\r\n' + include + '\r\nextern int script_sin1000(void *);\r\nasm(".extern FUN_00100d20, 4");\r\n#define X FUN_00100d20\r\n'
                                'int a = script_sin1000(0) + FUN_00142d50(1);\r\n')
        self.assertEqual(function_names.plain(named), code)
        self.assertEqual(function_names.named(named, include), named)
        pasted = "#define CALL(f) (c##f = f)\nint a = FUN_00100d20(0);\n"
        self.assertEqual(function_names.named(pasted, include), pasted)

    def test_a_name_comes_with_the_header(self):
        """Um nome sem o cabeçalho viraria outro símbolo, que não existe."""
        wrong, used = [], 0
        for path in SRC.glob("*.c"):
            text = path.read_text(encoding="utf-8", errors="replace")
            code = function_names.KEEP.sub(" ", text)
            if set(re.findall(r"\b[A-Za-z_]\w*\b", code)) & function_names.aliases().keys():
                used += 1
                if "function_names.h" not in text:
                    wrong.append(path.name)
        self.assertEqual(wrong, [])
        self.assertGreater(used, 5000)

    @unittest.skipUnless(function_names.ELF.exists(), "sem o executável do jogo")
    def test_up_to_date(self):
        program = function_names.Program()
        rows = function_names.names(program)
        self.assertEqual(function_names.content(rows), function_names.OUT.read_text(encoding="utf-8"), "rode python tools/function_names.py")
        self.assertEqual(function_names.header(rows, program), function_names.HEADER.read_text(encoding="utf-8"), "rode python tools/function_names.py")
        # script_getHitPoints chama o método 41 de um objeto e o 11 do que ele devolve; script_setHitPoints, o 10: a posição do nome é a que o C usa.
        classes = function_names.Classes(program)
        (_, entries), = classes.tables[next(at for at, name in classes.names.items() if name == "StandardCreature")]
        self.assertEqual([self.names[entries[k]] for k in (10, 11)], ["StandardCreature_v10", "StandardCreature_v11"])


if __name__ == "__main__":
    unittest.main()
