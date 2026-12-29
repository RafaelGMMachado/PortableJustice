"""The whole game, in the picture of the window: it does not shake from one field to the other, and keeps its shape and its pixels when the game falls to
30 frames per second, makes one buffer of the two of the screen, and comes back."""
import os
import subprocess
import tempfile
import unittest
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
GAME = Path(os.environ.get("JLH_GAME", ROOT / "local-data/build/game-app/game.exe"))
STATE = ROOT / "local-data/build/game-app/frames/9/state.bin"
FIRST, LAST = 28, 46


def shift(a, b):
    """How many lines `b` is below `a`, in tenths."""
    rows = np.arange(4, a.shape[0] - 4)
    errors = {}
    for step in range(-30, 31):
        at = rows + step / 10
        low = np.floor(at).astype(int)
        part = (at - low)[:, None]
        errors[step] = float(((b[low] * (1 - part) + b[low + 1] * part - a[rows]) ** 2).mean())
    return min(errors, key=errors.get) / 10


@unittest.skipUnless(GAME.exists() and STATE.exists(), "sem o jogo construído ou sem o estado")
class SteadyTest(unittest.TestCase):
    def test_steady_and_sharp(self):
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
            command = [str(GAME), str(STATE), "--scale", "2", "--wide", "16:9", "--sharp", "0", "--window", "1920x1080", "--pad", "0:LSTICK_RIGHT",
                       "--frames", str(LAST + 1), "--every", "1", "--picture", f"{tmp}/"]
            result = subprocess.run(command, capture_output=True, text=True, errors="replace", timeout=60)
            self.assertEqual(result.returncode, 0, result.stderr[-500:])
            bars, heights, blocks = {}, {}, {}
            for n in range(FIRST, LAST + 1):
                with Image.open(f"{tmp}/{n}_grande.ppm") as large:
                    heights[n] = large.height
                    gray = np.asarray(large.convert("L"))[:2 * 223]
                    blocks[n] = float((gray[::2, ::2] == gray[1::2, 1::2]).mean())  # 1: the pixels of the console, enlarged
                with Image.open(f"{tmp}/{n}_janela.ppm") as window:
                    bars[n] = np.asarray(window.convert("L")).astype(float)[96:164, 330:500]  # the bars of the first hero
        self.assertEqual(set(heights.values()), {2 * 224, 2 * 447})  # both modes ran
        self.assertGreater(float(bars[FIRST].std()), 10)
        shifts = {n: shift(bars[FIRST], bars[n]) for n in bars}
        slow = [n for n in heights if heights[n] == 2 * 447]
        self.assertLess(slow[-1], LAST - 5)  # and the game came back
        # The slow mode copies the picture half a line higher, on the console too.
        self.assertLessEqual(max(abs(shifts[n]) for n in slow), 2, shifts)
        enlarged = [n for n in blocks if blocks[n] > 0.6]
        self.assertLessEqual(len(enlarged), 1, enlarged)  # only the first picture after coming back
        self.assertLessEqual(max(abs(shifts[n]) for n in heights if n not in slow + enlarged), 0.6, shifts)


if __name__ == "__main__":
    unittest.main()
