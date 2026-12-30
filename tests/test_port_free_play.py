"""With the story finished, and in the Continued Play: any pair of heroes, and the list of levels in the pause menu (port/app/free_play.c)."""
import shutil
import struct
import subprocess
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from test_port_psp import DISC, GAME

ROOT = Path(__file__).resolve().parents[1]
BATMAN, WONDER_WOMAN, FLASH = 2, 3, 4


def press(button, *frames):
    return "".join(f"{at}:{button} {at + 6}: " for at in frames)


NEW = press("CROSS", 200, *range(320, 1901, 60))
LOAD = press("CROSS", 200, 560) + press("DOWN", 660, 720) + press("CROSS", *range(800, 1101, 60))
# Pause, Options, Gameplay, and its last line
LIST = press("START", 1300) + press("DOWN", 1380, 1410, 1440) + press("CROSS", 1500) + press("DOWN", 1580, 1600) + press("CROSS", 1660) + press("UP", 1700) + press("CROSS", 1760)
PAIR = press("RIGHT", 2300, 2360) + press("CROSS", 2420) + press("DOWN", 2470) + press("RIGHT", 2530) + press("CROSS", 2600, 2700, 2800, 2900)


@unittest.skipUnless(GAME.is_file() and DISC.is_dir(), "sem o jogo do port (JLH_GAME) ou o disco")
class FreePlayTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        folder = tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp", ignore_cleanup_errors=True)
        cls.addClassCleanup(folder.cleanup)
        cls.root = Path(folder.name)
        with ThreadPoolExecutor(2) as pool:
            won = pool.submit(cls.play, "won", None, 2301, NEW, "2000:19BDC0()")  # what the game does after the last scene
            cls.usual = pool.submit(cls.play, "usual", None, 2301, NEW, "2000:19A118()").result()
            won.result()
        # The game does not load a finished save: it only starts the Continued Play.
        cls.again = cls.play("again", "won", 3000, press("CROSS", 200, 560) + press("DOWN", 660) + press("CROSS", *range(760, 2701, 80)))

    @classmethod
    def play(cls, name, before, frames, pad, steps="", levels="", more=()):
        """(the levels loaded, the pair, the level, what it printed); the saves stay in the folder of that name."""
        saves = cls.root / name
        shutil.copytree(cls.root / before, saves) if before else saves.mkdir()
        done = subprocess.run([str(GAME), "-", "--disc", str(DISC), "--saves", str(saves), "--options", str(saves / "options"), "--frames", str(frames), "--pad", pad, "--do", steps, "--levels", levels,
                               "--dump", str(saves / "ram"), *more], cwd=ROOT, capture_output=True, timeout=115)
        text = (done.stdout + done.stderr).decode("utf-8", "replace")
        if done.returncode:
            raise AssertionError(f"{name}: {done.returncode}\n{text[-800:]}")
        ram = (saves / "ram").read_bytes()
        (saves / "ram").unlink()
        heroes = [struct.unpack_from("b", ram, 0x5C2D60 + 0xB8 * i)[0] for i in (0, 1)]
        return [line.split()[2].rstrip(":") for line in text.splitlines() if line.startswith("Level loaded")], heroes, ram[0x475A21:0x475A2A].split(b"\0")[0].decode(), text

    def test_continued_play(self):
        loaded, heroes, level, _ = self.again
        self.assertEqual((loaded, level), (["intro", "charsel", "e1l1a"], "e1l1a"))
        self.assertEqual(heroes, [0, 1])  # the first two of the screen, and not Superman and Batman

    def test_before_the_end_nothing_changes(self):
        self.assertEqual(self.usual[:3], (["intro", "e1l1a"], [0, BATMAN], "e1l1a"))
        # The same presses: the last line of the page is another one, and nothing is picked.
        loaded, heroes, level, _ = self.play("locked", "usual", 3300, LOAD.replace(press("DOWN", 660, 720), press("DOWN", 660)) + LIST + press("CROSS", 2100) + PAIR)
        self.assertEqual((loaded, heroes, level), (["intro", "e1l1a"], [0, BATMAN], "e1l1a"))

    def test_the_list(self):
        """From City Streets 1, the first: five by five with the sides, one by one with up and down."""
        def pick(name, right, down):
            keys = press("RIGHT", *range(1840, 1840 + 20 * right, 20)) + press("DOWN", *range(1980, 1980 + 20 * down, 20)) + press("CROSS", 2100)
            return self.play(name, "again", 3500, LOAD + LIST + keys + PAIR)

        with ThreadPoolExecutor(3) as pool:
            middle = pool.submit(pick, "e2l5", 2, 1)
            team = pool.submit(pick, "e6l3", 6, 1)  # its own is the second team of the episode, which nobody has chosen yet
            flying = pool.submit(pick, "e7l1", 6, 0)
        self.assertEqual(middle.result()[:3], (["intro", "e1l1a", "charsel", "e2l5"], [BATMAN, FLASH], "e2l5"))
        self.assertEqual(team.result()[:3], (["intro", "e1l1a", "charsel", "e6l3"], [BATMAN, FLASH], "e6l3"))
        self.assertEqual(flying.result()[:3], (["intro", "e1l1a", "e7l1"], [0, WONDER_WOMAN], "e7l1"))
        with ThreadPoolExecutor(2) as pool:
            for name, out in zip(("e2l5", "e6l3"), pool.map(lambda name: self.play(f"{name} loaded", name, 1700, LOAD), ("e2l5", "e6l3"))):
                with self.subTest(f"{name}, from the save"):
                    self.assertEqual(out[1:3], ([BATMAN, FLASH], name))

    def test_the_next_level_keeps_the_pair(self):
        keys = press("RIGHT", 1840, 1860) + press("DOWN", 1980) + press("CROSS", 2100)
        with ThreadPoolExecutor(2) as pool:
            same = pool.submit(self.play, "next", "again", 4200, LOAD + LIST + keys + PAIR, "", "3500:e2l6")
            other = pool.submit(self.play, "new episode", "again", 4200, LOAD + LIST + keys + PAIR, "", "3500:e3l1")
        self.assertEqual(same.result()[:3], (["intro", "e1l1a", "charsel", "e2l5", "e2l6"], [BATMAN, FLASH], "e2l6"))
        self.assertEqual(other.result()[0][-2:], ["e2l5", "charsel"])  # where the story changes the pair, one is asked

    levels = {}

    def test_a_cheat_that_the_save_keeps(self):
        """No achievements in that save, ever: loaded, saved again, and in its Continued Play. A new game has them, and so has the other save."""
        def play(name, before, frames, pad, steps=""):
            self.levels[name], _, _, text = self.play(name, before, frames, pad, steps, more=("--achievements", str(self.root / f"{name}.json")))
            slots = [path.read_bytes() for path in sorted((self.root / name).glob("**/slot*.bin")) if "backup" not in path.parts]
            return "achievement: variant-cover" in text, [data[0xCFFC:0xD000] == b"CHAT" for data in slots if data[0]]

        SAVE, BUY = "3FAC6B.b=1", "1C0070(1,1)"  # a checkpoint, by the counter of the game
        again = press("CROSS", 200, 560) + press("DOWN", 660) + press("CROSS", *range(760, 2701, 80))
        load = LOAD.replace(press("DOWN", 660, 720), press("DOWN", 660))  # the only save there
        cheat = "1990:1115D8(4C0120,4)"
        with ThreadPoolExecutor(3) as pool:
            jobs = [pool.submit(play, *case) for case in (("cheated", None, 2301, NEW, f"{cheat} 2000:{SAVE}"), ("honest", None, 2301, NEW, f"2000:{SAVE}"),
                                                          ("cheated end", None, 2301, NEW, f"{cheat} 2000:19BDC0()"))]
            self.assertEqual([job.result() for job in jobs], [(False, [True]), (False, [False]), (False, [True])])
            jobs = [pool.submit(play, *case) for case in (
                ("cheated loaded", "cheated", 2101, load, f"1700:{BUY} 1710:{SAVE}"), ("honest loaded", "honest", 2101, load, f"1700:{BUY} 1710:{SAVE}"),
                ("cheated again", "cheated end", 3301, again, f"2900:{BUY} 2910:{SAVE}"), ("honest again", "won", 3301, again, f"2900:{BUY}"),
                ("new", None, 2101, NEW, f"100:1115D8(4C0120,4) 2000:{BUY}"))]
            got = [job.result() for job in jobs]
        self.assertEqual([out[0] for out in got], [False, True, False, True, True])
        self.assertEqual(got[0][1], [True])
        self.assertEqual(got[1][1], [False])
        self.assertIn(True, got[2][1])
        self.assertEqual([self.levels[name] for name in ("cheated loaded", "honest loaded")], [["intro", "e1l1a"]] * 2)


if __name__ == "__main__":
    unittest.main()
