"""The reserve of memory (FUN_0017b670 in port/app/boot.cpp): it only enters when the memory of the console is over, where the PS2 would stop, and the game goes on.
Needs the game built (tools/game_image/build.py --app)."""
import re
import subprocess
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from test_port_psp import DISC, GAME

ROOT = Path(__file__).resolve().parents[1]
PAD = "".join(f"{at}:CROSS {at + 6}: " for at in (200, *range(320, 1641, 60)))
IN_USE = "the reserve is in use"


@unittest.skipUnless(GAME.is_file() and DISC.is_dir(), "sem o jogo do port (JLH_GAME) ou o disco")
class ReserveTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp", ignore_cleanup_errors=True)
        self.addCleanup(folder.cleanup)
        self.folder = Path(folder.name)

    def play(self, name, steps):
        out = self.folder / name
        out.mkdir()
        done = subprocess.run([str(GAME), "-", "--disc", str(DISC), "--saves", f"{out}/saves", "--options", f"{out}/o", "--frames", "2301", "--every", "50", "--picture", f"{out}/", "--pad", PAD,
                               "--levels", "2000:e1l3", "--do", steps], cwd=ROOT, capture_output=True, timeout=115)
        text = (done.stdout + done.stderr).decode("utf-8", "replace")
        self.assertEqual(done.returncode, 0, f"{name}\n{text[-800:]}")
        self.assertEqual(re.findall(r"Level loaded (\w+)", text), ["intro", "e1l1a", "e1l3"], name)
        return text, {p.name: p.read_bytes() for p in out.glob("*.ppm") if p.stem.isdigit()}

    def test_the_game_goes_on_when_the_memory_is_over(self):
        # In the first level about 1 MB is free. The game asks for 8 MB (FUN_0017b478), the second time for what the console still has.
        with ThreadPoolExecutor(3) as pool:
            usual, over, small = pool.map(self.play, ("usual", "over", "small"), ("", "1900:17B478(800000,3D1058)", "1900:17B478(8000,3D1058)"))
        self.assertGreater(len(usual[1]), 40)
        self.assertNotIn(IN_USE, usual[0])
        self.assertNotIn(IN_USE, small[0])
        self.assertEqual(over[0].count(IN_USE), 1)
        for name, picture in usual[1].items():
            for case, (_, pictures) in (("over", over), ("small", small)):
                with self.subTest(case, picture=name):
                    if int(name[:-4]) < 2000:  # the same level
                        self.assertTrue(picture == pictures[name])
                    else:  # any other block of memory changes the addresses in the next level, and with them a few dots of a glow
                        changed = [abs(one - two) for one, two in zip(picture, pictures[name]) if one != two]
                        self.assertLess(max(changed, default=0), 24)
                        self.assertLess(len(changed), len(picture) // 100)


if __name__ == "__main__":
    unittest.main()
