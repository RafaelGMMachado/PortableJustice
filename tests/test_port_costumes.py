"""The hero on the pedestal changes clothes with the portrait, at once (port/app/select_costume.c). What is on it is found by its texture, in the packages of the disc."""
import struct
import unittest

import test_port_armor as armor
from test_port_armor import AGAIN, LOAD, NEW, script
from test_port_psp import DISC, GAME

SUPERMAN, BATMAN, WONDER_WOMAN = 0, 2, 3
SHOP = " ".join(f"{1900 + i}:1C0070({item:X},1)" for i, item in enumerate((1, 2, 3, 4, 6, 7, 8, 9, 10, 11, 14, 15, 16, 18, 21)))  # every costume
TO_HER = [("RIGHT", 1240, 1290), ("DOWN", 1340), ("LEFT", 1390)]


@unittest.skipUnless(GAME.is_file() and DISC.is_dir(), "sem o jogo do port (JLH_GAME) ou o disco")
class CostumesTest(armor.Runs):
    @classmethod
    def setUpClass(cls):
        super().setUpClass()
        cls.files = {name: (DISC / f"GAME/DATA/{name.upper()}.LMP;1").read_bytes() for name in ("superman", "wwoman", "wwtoga", "wwblack", "wwo_armd")}
        cls.play("shop", None, 2301, NEW, f"{SHOP} 2000:19BDC0()")

    def shown(self, name, frames, *presses, **more):
        """(the package on each side, the costume that each of the two heroes will wear)"""
        self.play(name, "shop", frames, script(*AGAIN, *presses), **more)
        ram = self.ram

        def word(at):
            return struct.unpack_from("<I", ram, at - 0x100000)[0]
        sides = []
        for side in (0, 1):
            texture = word(0x4C0080 + 16 * side)
            data = ram[texture - 0x100000 + 0x2000:texture - 0x100000 + 0x2400] if texture else b""
            sides.append(next((name for name, file in self.files.items() if data and data in file), None))
        return sides, [ram[0x2A5CE1 + 0x78 * hero] & 15 for hero in (SUPERMAN, WONDER_WOMAN)]

    def test_each_press_and_the_way_out(self):
        cases = {
            "first": ([], ["wwoman", None], [0, 0]),
            "toga": ([("SQUARE", 1450)], ["wwtoga", None], [0, 0]),
            "black": ([("SQUARE", 1450, 1490)], ["wwblack", None], [0, 0]),
            "armor": ([("SQUARE", 1450, 1490, 1530)], ["wwo_armd", None], [0, 0]),
            "around": ([("SQUARE", 1450, 1490, 1530, 1570)], ["wwoman", None], [0, 0]),
            "left and back": ([("SQUARE", 1450, 1490, 1530), ("RIGHT", 1580), ("LEFT", 1640)], ["wwoman", None], [0, 0]),  # as the portrait: only looking does not dress her
            "confirmed": ([("SQUARE", 1450, 1490, 1530), ("CROSS", 1600)], ["wwo_armd", "superman"], [0, 3]),
            "confirmed and back": ([("SQUARE", 1450), ("CROSS", 1530), ("TRIANGLE", 1600)], ["wwtoga", None], [0, 1]),
        }
        with armor.ThreadPoolExecutor(3) as pool:
            jobs = {name: pool.submit(self.shown, name, 1701, *TO_HER, *presses) for name, (presses, _, _) in cases.items()}
        for name, (_, sides, worn) in cases.items():
            with self.subTest(name):
                got = jobs[name].result()
                self.assertEqual((got[0][0], got[1]), (sides[0], worn))
                if sides[1]:
                    self.assertEqual(got[0][1], sides[1])


if __name__ == "__main__":
    unittest.main()
