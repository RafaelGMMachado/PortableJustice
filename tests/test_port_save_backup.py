"""The copies of the saves (port/app/saves.cpp): before each time the game saves, the folder as it was goes to "backup"."""
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

from test_port_free_play import LOAD, NEW, press
from test_port_psp import DISC, GAME

ROOT = Path(__file__).resolve().parents[1]
NAME = "BASLUS-21304"
SAVE, BUY = "3FAC6B.b=1", "1C0070(1,1)"  # a checkpoint, by the counter of the game
ONLY = LOAD.replace(press("DOWN", 660, 720), press("DOWN", 660))  # the only save there


def files(folder):
    return {path.name: path.read_bytes() for path in folder.iterdir()}


@unittest.skipUnless(GAME.is_file() and DISC.is_dir(), "sem o jogo do port (JLH_GAME) ou o disco")
class SaveCopyTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        folder = tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp", ignore_cleanup_errors=True)
        cls.addClassCleanup(folder.cleanup)
        cls.root = Path(folder.name)
        cls.play("new", None, 2301, NEW, f"2000:{SAVE}")

    @classmethod
    def play(cls, name, before, frames, pad, steps):
        saves = cls.root / name
        shutil.copytree(cls.root / before, saves) if before else saves.mkdir()
        done = subprocess.run([str(GAME), "-", "--disc", str(DISC), "--saves", str(saves), "--options", str(saves / "options"), "--frames", str(frames), "--pad", pad, "--do", steps],
                              cwd=ROOT, capture_output=True, timeout=115)
        if done.returncode:
            raise AssertionError(f"{name}: {done.returncode}\n{(done.stdout + done.stderr).decode('utf-8', 'replace')[-800:]}")
        return saves

    def start(self, name):
        """The save of "new", with no copies."""
        shutil.copytree(self.root / "new", self.root / name)
        shutil.rmtree(self.root / name / "backup", ignore_errors=True)
        # Other points in the list: the game writes them again when it saves, so both files change in the same time.
        index = self.root / name / NAME / NAME
        data = bytearray(index.read_bytes())
        data[0x33] ^= 0x40  # the high byte, which the game never reaches by itself
        index.write_bytes(bytes(data))
        return name

    def copies(self, saves):
        return sorted((saves / "backup").glob("save *"))

    def test_one_copy_for_each_time(self):
        before = self.start("plain")
        kept = files(self.root / before / NAME)
        saves = self.play("once", before, 2101, ONLY, f"1700:{BUY} 1710:{SAVE}")
        after = files(saves / NAME)
        self.assertEqual(sum(after[name] != kept[name] for name in kept), 2)  # the slot and the list, in the same time
        self.assertEqual([files(copy / NAME) == kept for copy in self.copies(saves)], [True])
        twice = self.play("twice", before, 2101, ONLY, f"1700:{BUY} 1710:{SAVE} 1800:{BUY} 1810:{SAVE}")
        self.assertEqual(len(self.copies(twice)), 2)
        self.assertEqual(files(self.copies(twice)[0] / NAME), kept)
        self.assertNotEqual(files(self.copies(twice)[1] / NAME), kept)

    def test_nothing_saved_nothing_copied(self):
        saves = self.play("loaded", self.start("still"), 1500, ONLY, "")
        self.assertEqual(self.copies(saves), [])

    def test_the_newest_stay(self):
        before = self.start("full")
        backup = self.root / before / "backup"
        for name in [f"save 2000-01-{day:02} 00h00m00s" for day in range(1, 21)] + ["import 1999-01-01 00h00m00s", "mine"]:
            (backup / name).mkdir(parents=True)
        saves = self.play("pruned", before, 2101, ONLY, f"1700:{BUY} 1710:{SAVE}")
        names = sorted(path.name for path in (saves / "backup").iterdir())
        self.assertEqual(len(self.copies(saves)), 20)
        self.assertNotIn("save 2000-01-01 00h00m00s", names)
        for name in ("save 2000-01-02 00h00m00s", "import 1999-01-01 00h00m00s", "mine"):
            self.assertIn(name, names)


if __name__ == "__main__":
    unittest.main()
