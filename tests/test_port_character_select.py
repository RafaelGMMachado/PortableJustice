"""The screen where the heroes are chosen, in the whole game: it has the shape of the picture, and each hero stands on their pedestal."""
import os
import re
import subprocess
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
GAME = Path(os.environ.get("JLH_GAME", ROOT / "local-data/build/game-app/game.exe"))
DISC = ROOT / "local-data/extracted-run1"
# From the start of the game: a new one, the first level, and another whose heroes the player chooses (the first two), which starts.
PAD = "200:CROSS 206: " + " ".join(f"{i}:CROSS {i + 6}:" for i in range(320, 2300, 60)) + " 4260:CROSS 4266: 4400:CROSS 4406: 4560:CROSS 4566: 4720:CROSS 4726:"
CHOICE, LEVEL = 4650, 5400


@unittest.skipUnless(GAME.exists() and DISC.is_dir(), "sem o jogo construído ou sem o disco")
class CharacterSelectTest(unittest.TestCase):
    def pictures(self, shape):
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
            done = subprocess.run([str(GAME), "-", "--saves", tmp, "--frames", str(LEVEL + 1), "--levels", "2400:e9l1", "--pad", PAD, "--wide", shape, "--scale", "2", "--every", "150",
                                   "--picture", f"{tmp}/"], cwd=ROOT, capture_output=True, text=True, errors="replace", timeout=100)
            self.assertEqual(done.returncode, 0, done.stderr[-500:])
            self.assertEqual(re.findall(r"Level loaded (\w+)", done.stdout + done.stderr)[-2:], ["charsel", "e9l1"])
            across, down = map(int, shape.split(":"))
            return [np.asarray(Image.open(f"{tmp}/{n}_grande.ppm").convert("RGB").resize((round(448 * across / down), 448), Image.BOX)).astype(float) for n in (CHOICE, LEVEL)]

    def test_in_shape_and_on_the_pedestals(self):
        (usual, level), *wide = ThreadPoolExecutor(3).map(self.pictures, ("4:3", "16:9", "64:27", "32:9"))

        def part(picture, center, half, top, bottom):  # `center`: of the width; the rest in lines of the picture
            x = round(picture.shape[1] * center)
            return picture[top:bottom, x - half:x + half]

        def found(piece, picture, left, top, near):  # how much it is like what is at most `near` pixels from there
            height, width = piece.shape[:2]
            return max(np.corrcoef(piece.ravel(), picture[top:top + height, x:x + width].ravel())[0, 1] for x in range(max(left - near, 0), left + near + 1))

        for picture, later in wide:
            with self.subTest(width=picture.shape[1]):
                for name, center, half, top, bottom in (("faces", .5, 80, 100, 372), ("title", .5, 60, 30, 50), ("name on the left", .155, 75, 365, 396), ("name on the right", .845, 75, 365, 396)):
                    self.assertGreater(found(part(usual, center, half, top, bottom), picture, round(picture.shape[1] * center) - half, top, 2), 0.88, name)
                # A hero is seen a little more from the side: only where they stand is compared, by the yellow of the belts, which the background has not.
                for center in (.155, .845):
                    belts = [np.nonzero((p[:, :, 0] > 130) & (p[:, :, 1] > 90) & (p[:, :, 2] < 70))[1] for p in (part(usual, center, 60, 160, 210), part(picture, center, 60, 160, 210))]
                    self.assertGreater(min(map(len, belts)), 60)
                    self.assertAlmostEqual(belts[0].mean(), belts[1].mean(), delta=8)
                # The background has the whole width.
                self.assertGreater(picture[200:300, :8].mean(), 15)
                self.assertGreater(picture[200:300, -8:].mean(), 15)
                # In the level that starts, the panel of the heroes is whole again, near the side: the margin is a part of the width.
                self.assertGreater(found(level[38:92, 45:200], later, round(picture.shape[1] * 0.075), 38, 20), 0.8)


if __name__ == "__main__":
    unittest.main()
