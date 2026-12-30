"""The armor of Wonder Woman, of the last episode, as one more costume of hers once the story is finished (port/app/armor.c)."""
import re
import shutil
import struct
import subprocess
import tempfile
import threading
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from test_port_psp import DISC, GAME

ROOT = Path(__file__).resolve().parents[1]
WONDER_WOMAN, BATMAN, ARMOR = 3, 2, 3


def script(*presses):
    """("CROSS", 200, 260), ..., in any order."""
    return "".join(f"{at}:{button} {at + 6}: " for at, button in sorted((at, button) for button, *frames in presses for at in frames))


NEW = script(("CROSS", 200, *range(320, 1901, 60)))
AGAIN = [("CROSS", 200, 560, *range(760, 1161, 80)), ("DOWN", 660)]
LOAD = [("CROSS", 200, 560, *range(800, 1101, 60)), ("DOWN", 660, 720)]


def pair(at, costume):
    """In the screen of the heroes: Wonder Woman, that many times the button of the costume, and Batman."""
    return [("RIGHT", at, at + 50, at + 400, at + 450), ("DOWN", at + 100), ("LEFT", at + 150), ("SQUARE", *range(at + 200, at + 200 + 40 * costume, 40)), ("CROSS", at + 340, at + 540, at + 640, at + 740)]


class Runs(unittest.TestCase):
    last = threading.local()  # the memory at the end of the last game of each thread

    @property
    def ram(self):
        return self.last.ram

    @classmethod
    def setUpClass(cls):
        folder = tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp", ignore_cleanup_errors=True)
        cls.addClassCleanup(folder.cleanup)
        cls.root = Path(folder.name)

    @classmethod
    def play(cls, name, before, frames, pad, steps="", levels=""):
        """(the levels loaded, the pair, the costume in use or just picked, the package of her model)"""
        saves = cls.root / name
        shutil.copytree(cls.root / before, saves) if before else saves.mkdir()
        done = subprocess.run([str(GAME), "-", "--disc", str(DISC), "--saves", str(saves), "--options", str(saves / "options"), "--frames", str(frames), "--pad", pad, "--do", steps, "--levels", levels,
                               "--dump", str(saves / "ram")], cwd=ROOT, capture_output=True, timeout=115)
        text = (done.stdout + done.stderr).decode("utf-8", "replace")
        if done.returncode:
            raise AssertionError(f"{name}: {done.returncode}\n{text[-800:]}")
        ram = cls.last.ram = (saves / "ram").read_bytes()
        (saves / "ram").unlink()
        costume = ram[0x2A5E49] & 15 if ram[0x2A5E4A] == 0xFF else ram[0x2A5E4A]
        model = struct.unpack_from("<I", ram, 0x2A7360)[0] - 0x100000
        return (re.findall(r"Level loaded (\w+)", text), [struct.unpack_from("b", ram, 0x5C2D60 + 0xB8 * i)[0] for i in (0, 1)], costume,
                ram[model:model + 16].split(b"\0")[0].decode().lower())


@unittest.skipUnless(GAME.is_file() and DISC.is_dir(), "sem o jogo do port (JLH_GAME) ou o disco")
class ArmorTest(Runs):
    @classmethod
    def setUpClass(cls):
        super().setUpClass()
        with ThreadPoolExecutor(2) as pool:
            won, usual = pool.submit(cls.play, "won", None, 2301, NEW, "2000:19BDC0()"), pool.submit(cls.play, "usual", None, 2301, NEW, "2000:19A118()")
            won.result(), usual.result()
        cls.worn = cls.play("worn", "won", 3000, script(*AGAIN, *pair(1240, 1), ("CROSS", *range(2300, 2701, 60))))

    def test_it_is_worn_and_the_save_keeps_it(self):
        self.assertEqual(self.worn, (["intro", "charsel", "e1l1a"], [WONDER_WOMAN, BATMAN], ARMOR, "wwo_armd.lmp"))
        self.assertEqual(self.play("loaded", "worn", 1700, script(*LOAD)), (["intro", "e1l1a"], [WONDER_WOMAN, BATMAN], ARMOR, "wwo_armd.lmp"))

    def test_it_comes_off(self):
        """In the next choice of heroes the button takes her back to the first costume."""
        got = self.play("off", "worn", 3400, script(*LOAD, *pair(1900, 1), ("CROSS", *range(2700, 3101, 60))), levels="1500:e5l1")
        self.assertEqual(got, (["intro", "e1l1a", "charsel", "e5l1"], [WONDER_WOMAN, BATMAN], 0, "wwoman.lmp"))

    def test_all_her_moves(self):
        """The package of the armor has fewer blows, no lasso and no cape: every button, the powers and the flight, in a level with enemies and in one of flying."""
        blows = [("CROSS", *range(1500, 1600, 12)), ("CIRCLE", *range(1610, 1710, 14)), ("TRIANGLE", 1730, 1745, 1900, 1915), ("CROSS", 1760, 1775, 1930), ("CIRCLE", 1800, 1945), ("SQUARE", 1830, 1860), ("R1", 1880)]
        powers = "".join(f"{at}:L1 {at + 10}:L1,{button} {at + 18}: " for at, button in zip(range(2000, 2641, 80), ("CROSS", "CIRCLE", "SQUARE", "TRIANGLE") * 2))
        ranks = " ".join(f"{1400 + i}:{0x3A5E48 + 0x14 + 11 * i:X}.b=3" for i in range(9))  # all her powers
        with ThreadPoolExecutor(3) as pool:
            for level, got in zip(("e1l3", "e2l1", "e4l2"), pool.map(lambda level: self.play(f"moves {level}", "worn", 2700, script(*LOAD, *blows) + powers, ranks, f"1200:{level}"), ("e1l3", "e2l1", "e4l2"))):
                with self.subTest(level):
                    self.assertEqual(got[0][:2], ["intro", "e1l1a"])

    def test_not_before_the_end(self):
        load = [(button, *(frame for frame in frames if (button, frame) != ("DOWN", 720))) for button, *frames in LOAD]
        # In episode 8 the second team starts on her, and she has a single costume.
        got = self.play("picked", "usual", 2141, script(*load, ("CROSS", 1700, 1760, 1820, 1880, 2060), ("SQUARE", 2000)), levels="1500:e8l1")
        self.assertEqual((got[0], got[2]), (["intro", "e1l1a", "charsel"], 0))


if __name__ == "__main__":
    unittest.main()
