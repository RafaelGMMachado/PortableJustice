"""The options that turn something off (Options), in the whole game: the trail of the last picture, the heat haze and the voices. Each one takes only its
own effect away, and the memory of the game stays the same."""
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
FRAMES = ROOT / "local-data/build/game-app/frames"


@unittest.skipUnless(GAME.exists() and (FRAMES / "7/state.bin").exists(), "sem o jogo construído ou sem os estados")
class EffectsTest(unittest.TestCase):
    def play(self, scene, frames, every, *more):
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
            done = subprocess.run([str(GAME), str(FRAMES / scene / "state.bin"), "--frames", str(frames), "--every", str(every), "--steps", "1", "--picture", f"{tmp}/", "--dump", f"{tmp}/ram.bin",
                                   "--audio", f"{tmp}/sound.wav", "--saves", tmp, *more], cwd=ROOT, capture_output=True, text=True, errors="replace", timeout=100)
            self.assertEqual(done.returncode, 0, done.stderr[-500:])
            pictures = {n: np.asarray(Image.open(f"{tmp}/{n}.ppm")).astype(int) for n in range(0, frames, every)}
            return pictures, Path(tmp, "ram.bin").read_bytes(), np.fromfile(f"{tmp}/sound.wav", np.int16)[22:].astype(int)

    def together(self, *cases):
        with ThreadPoolExecutor(2) as pool:
            return list(pool.map(lambda case: self.play(*case), cases))

    def test_trail(self):
        """The game asks for it (FUN_00145d00), as when the camera changes its distance."""
        asked = ("0", 41, 1, "--pad", "0:LSTICK_RIGHT", "--do", "20:145D00(60)")
        (usual, memory, _), (without, same, _), (never, _, _) = self.together(asked, (*asked, "--trail", "0"), asked[:-2])
        self.assertTrue(all((usual[n] == without[n]).all() for n in range(20)))
        self.assertGreater(np.abs(usual[22] - without[22]).mean(), 1)
        self.assertTrue(all((without[n] == never[n]).all() for n in without))
        changed = [i + 0x100000 for i, (a, b) in enumerate(zip(memory, same)) if a != b]
        self.assertEqual(changed, [0x55E834])  # the opacity in the packet that copies the picture; the game's own count goes on

    def test_heat(self):
        asked = ("7", 101, 5, "--pad", "20:CROSS 26: 50:R1,CROSS 60: 90:SQUARE 96:")
        (usual, _, sound), (without, _, same) = self.together(asked, (*asked, "--heat", "0"))
        different = {n: np.abs(usual[n] - without[n]).max(axis=2) for n in usual}
        changed = [n for n in usual if different[n].any()]
        self.assertTrue(changed)
        self.assertGreater(max(different[n].max() for n in changed), 8)
        self.assertLess(max((different[n] > 0).mean() for n in changed), 0.2)  # only around the hot air
        self.assertTrue((sound == same).all())

    def test_voice(self):
        """A hero speaks (FUN_001c87a0): the option changes this and nothing else, neither the music nor the effects."""
        asked = ("0", 181, 180, "--pad", "20:CROSS 26: 60:SQUARE 66:", "--do")
        speaks, seed = "30:1C87A0(0,1) ", "30:3F7278=1234"  # which line it is comes from the random numbers of the game: they go on from the same one
        (_, memory, usual), (_, same, half), (_, _, without), (_, _, quiet) = self.together(*((*asked, speaks + seed, *more) for more in ((), ("--voice", "50"), ("--voice", "0"))), (*asked, seed))
        self.assertTrue(memory == same)
        self.assertGreater(np.abs(quiet).mean(), 5)  # the rest of the game sounds too
        self.assertTrue((without == quiet).all())
        voice, lower = usual - quiet, half - quiet
        self.assertGreater(np.abs(voice).mean(), 20)
        self.assertAlmostEqual(np.abs(lower).sum() / np.abs(voice).sum(), 0.5, delta=0.02)


if __name__ == "__main__":
    unittest.main()
