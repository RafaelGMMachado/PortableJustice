"""The screen of powers, boosts, bio and log, in the whole game: as sharp as the rest, and with the shape chosen for the picture."""
import itertools
import os
import subprocess
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
GAME = Path(os.environ.get("JLH_GAME", ROOT / "local-data/build/game-app/game.exe"))
STATE = ROOT / "local-data/build/game-app/frames/0/state.bin"
TABS = {60: "powers", 140: "boosts", 200: "bio", 280: "log"}
LISTS = {60: (170, 340, 0.8), 140: (180, 330, 0.91), 200: (320, 420, 0.6), 280: (330, 380, 0.9), 340: (330, 400, 0.9)}  # the rows, of 540, that a list takes, and how alike they
# are at least (cut: 0.54, 0.86, 0.11, 0.72 and 0); 340: what the shields buy
PAD = "10:SELECT| 14: 90:RIGHT| 94: 160:RIGHT| 164: 230:RIGHT| 234: 300:CROSS| 304:"


@unittest.skipUnless(GAME.exists() and STATE.exists(), "sem o jogo construído ou sem o estado")
class PowersScreenTest(unittest.TestCase):
    def pictures(self, shape):
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
            result = subprocess.run([str(GAME), str(STATE), "--scale", "2", "--wide", shape, "--pad", PAD, "--frames", "341", "--every", "20", "--picture", f"{tmp}/"],
                                    capture_output=True, text=True, errors="replace", timeout=60)
            self.assertEqual(result.returncode, 0, result.stderr[-500:])
            return {n: np.asarray(Image.open(f"{tmp}/{n}_grande.ppm").convert("L")).astype(float) for n in LISTS}

    def test_sharp_and_in_shape(self):
        usual, wide = self.pictures("4:3"), self.pictures("16:9")
        for shape, pictures in (("4:3", usual), ("16:9", wide)):
            for n, name in TABS.items():
                with self.subTest(shape=shape, tab=name):
                    body = pictures[n][100:360, 300:520]  # the hero
                    self.assertGreater(float(body.std()), 5)
                    first, last, beside = body[:, :-2:2][::2], body[:, 1:-2:2][1::2], body[:, 2::2][::2]
                    same = float((first == last)[first != beside].mean())  # only where the picture changes from one pixel of the console to the next
                    self.assertLess(same, 0.7)  # 1: the pixels of the console, enlarged
        for n, name in TABS.items():
            with self.subTest(tab=name):
                height, width = usual[n].shape
                middle = round(width * 0.75)
                left = (width - middle) // 2
                narrow = np.asarray(Image.fromarray(usual[n].astype(np.uint8)).resize((middle, height), Image.BOX)).astype(float)
                panel = np.s_[24:340, round(middle * 0.53):round(middle * 0.95)]
                hero = np.s_[100:330, round(middle * 0.25):round(middle * 0.45)]
                for part in (panel, hero):
                    same = np.corrcoef(narrow[part].ravel(), wide[n][:, left:left + middle][part].ravel())[0, 1]
                    stretched = np.corrcoef(usual[n][:, left:left + middle][part].ravel(), wide[n][:, left:left + middle][part].ravel())[0, 1]
                    self.assertGreater(same, 0.9)
                    self.assertLess(stretched, same - 0.2)

    def test_the_lists_are_whole(self):
        """What scrolls is clipped by a rectangle: in a wider picture it has to go with the list, or the left of the icons and of the text is lost."""
        usual, wider, widest = ThreadPoolExecutor(3).map(self.pictures, ("4:3", "21:9", "32:9"))
        for (n, (top, bottom, alike)), (wide, across) in itertools.product(LISTS.items(), ((wider, 0.5625), (widest, 0.375))):
            with self.subTest(picture=n, across=across):
                height, width = usual[n].shape
                middle = round(width * across)
                left = (width - middle) // 2
                narrow = np.asarray(Image.fromarray(usual[n].astype(np.uint8)).resize((middle, height), Image.BOX)).astype(float)
                part = np.s_[top * height // 540:bottom * height // 540, round(middle * 0.522):round(middle * 0.545)]
                self.assertGreater(float(narrow[part].std()), 3)
                self.assertGreater(np.corrcoef(narrow[part].ravel(), wide[n][:, left:left + middle][part].ravel())[0, 1], alike)


if __name__ == "__main__":
    unittest.main()
