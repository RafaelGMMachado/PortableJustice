"""The videos and the first screen in a wider window (port/app/movies.cpp, Video::fit): the scenes of the story, which are 16:9 with black bands, without
the bands; what is left at the sides, and beside the first screen, has the picture out of focus."""
import os
import sys
import subprocess
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import xbox_disc  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
GAME = Path(os.environ.get("JLH_GAME", ROOT / "local-data/build/game-app/game.exe"))
DISC = ROOT / "local-data/extracted-run1"
PAD = " ".join(f"{i}:CROSS {i + 6}:" for i in (200, *range(320, 1200, 60)))
LOGO, MENU, SCENE, LEVEL = 200, 540, 1100, 1400
LOADING = 1140  # in 21:9, where another level is asked for a little before
SIZES = {"4:3": (720, 540), "16:9": (960, 540), "21:9": (1260, 540), "32:9": (1920, 540)}


@unittest.skipUnless(GAME.exists() and DISC.is_dir(), "sem o jogo construído ou sem o disco")
class WideMoviesTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        def play(wide, more=()):
            with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
                done = subprocess.run([str(GAME), "-", "--disc", str(DISC), "--saves", tmp, "--frames", str({"4:3": LEVEL + 100, "16:9": SCENE, "21:9": LOADING, "32:9": LOADING}[wide] + 1), *(("--levels", f"{LOADING - 5}:e9l1") if wide in ("21:9", "32:9") else ()), "--every", "20", "--picture", f"{tmp}/", "--wide", wide,
                                       "--window", "{}x{}".format(*SIZES[wide]), "--pad", PAD, *more], cwd=ROOT, capture_output=True, timeout=110)
                if done.returncode:
                    raise AssertionError(done.stderr[-500:])
                return {frame: cls.read(Path(tmp, f"{frame}_janela.ppm")) for frame in (LOGO, MENU, SCENE, LOADING, LEVEL, LEVEL + 100) if Path(tmp, f"{frame}_janela.ppm").exists()}

        with ThreadPoolExecutor(3) as pool:
            other = pool.submit(play, "16:9", ("--movies", str(xbox_disc.IMAGE))) if xbox_disc.IMAGE.is_file() else None
            cls.got = dict(zip(SIZES, pool.map(play, SIZES)))
            cls.xbox = other and other.result()

    @staticmethod
    def read(path):
        data = path.read_bytes()
        across, down = map(int, data.split(b"\n", 2)[1].split())
        return np.frombuffer(data, np.uint8, across * down * 3, len(data) - across * down * 3).reshape(down, across, 3).astype(int)

    def test_a_scene_has_no_bands(self):
        usual, wide, wider, widest = (self.got[name][SCENE] for name in SIZES)
        self.assertEqual(usual[:60].max(), 0)  # in 4:3 the bands are there: an eighth of the height
        self.assertEqual(usual[-60:].max(), 0)
        for name, picture in (("16:9", wide), ("21:9", wider[:, 150:-150]), ("32:9", widest[:, 480:-480])):
            for edge in (picture[2], picture[-3]):
                self.assertGreater(edge.max(), 20, name)
        for side in (wider[:, :148], wider[:, -148:], widest[:, :478], widest[:, -478:]):  # a 16:9 picture does not fill 21:9: the sides have it out of focus
            self.assertGreater(side.mean(), 5)
            self.assertLess(np.abs(np.diff(side, axis=1)).max(), 6)
        self.assertLess(np.abs(wide - wider[:, 150:-150]).mean(), 1)
        self.assertLess(np.abs(wide - widest[:, 480:-480]).mean(), 1)
        # Nothing is stretched: the middle is that of 4:3, 4/3 larger.
        rows, columns = np.arange(540) * 3 // 4 + 67, np.arange(960) * 3 // 4
        self.assertLess(np.abs(usual[rows][:, columns] - wide).mean(), 4)

    def test_the_movies_of_the_xbox(self):
        """The same pictures at the same time and in the same place, though with other lines: 360 where there were 336."""
        if not self.xbox:
            self.skipTest("sem o disco de Xbox (JLH_XBOX)")
        for frame in (LOGO, MENU, SCENE):
            usual, other = self.got["16:9"][frame], self.xbox[frame]
            apart = lambda a, b: np.abs(a - b).mean()
            self.assertGreater(apart(usual, other), 0.05, frame)
            self.assertLess(apart(usual, other), 4, frame)
            for moved in (np.roll(other, 4, 0), np.roll(other, -4, 0)):
                self.assertGreater(apart(usual, moved), apart(usual, other), frame)

    def test_first_screen(self):
        usual, wide, wider, widest = (self.got[name][MENU] for name in SIZES)
        self.assertGreater(usual[400:, :100].mean(), 15)  # the ground of the Moon
        for picture, side in ((wide, 120), (wider, 270), (widest, 600)):
            self.assertLess(np.abs(picture[:, side:-side] - usual).max(), 2)  # what 4:3 shows, as it is
            near = min(side, 720)
            for edge, inside in ((picture[:, :side], usual[:, :near]), (picture[:, -side:], usual[:, -near:])):
                self.assertGreater(edge[400:].mean(), 5)
                self.assertLess(edge.mean(), 0.9 * inside.mean())  # darker
                detail = lambda part: np.abs(np.diff(part, axis=1)).mean() + np.abs(np.diff(part, axis=0)).mean()
                self.assertLess(detail(edge), 0.3 * detail(inside))  # and out of focus

    def test_loading_screen(self):
        for name, room in (("21:9", 270), ("32:9", 600)):
            with self.subTest(name):
                self.check_loading(self.got[name][LOADING], room)

    def check_loading(self, picture, room):
        middle = picture[:, room:-room]
        self.assertTrue(((middle[380:460] > (150, 120, -1)) & (middle[380:460] < (256, 256, 90))).all(2).any())  # "Loading...", in yellow
        for side in (picture[:, :room - 2], picture[:, 2 - room:]):
            self.assertGreater(side.mean(), 0.2 * middle.mean())  # not black
            self.assertLess(side.mean(), 0.9 * middle.mean())
            self.assertLess(np.abs(np.diff(side, axis=1)).max(), 6)  # out of focus

    def test_no_notice_of_the_memory_card(self):
        """port/app/card_notices.c: the first logo comes at once, and a new game does not stop to talk about the memory card."""
        self.assertGreater(self.got["4:3"][LOGO].max(), 60)
        a, b = self.got["4:3"][LEVEL], self.got["4:3"][LEVEL + 100]
        self.assertGreater(np.abs(a - b).mean(), 0.05)  # nothing is waiting for a button
        blue = (b[..., 2] > b[..., 0] + 60) & (b[..., 1] < 90)
        self.assertLess(blue[150:300, 200:520].mean(), 0.2)


if __name__ == "__main__":
    unittest.main()
