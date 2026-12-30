"""The pieces that the graphics card draws in place of VU1 programs 66, 68, 70 and 72: in the scenes of local-data, `game.exe --check-vu 1` compares each
one with the packet that the program of the game sends, bit by bit. Needs the game built (tools/game_image/build.py --app)."""
import os
import re
import subprocess
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT / "local-data/build/game-app"
GAME = Path(os.environ.get("JLH_GAME", APP / "game.exe"))
LEAST = {5: 7000, 12: 4500, 14: 2000, 2: 8000}  # scene: pieces in three frames. 66 and 70 are in all of them, 68 in all but 14, 72 in 5 and 14
SCENES = {number: APP / f"frames/{number}/state.bin" for number in LEAST}


@unittest.skipUnless(GAME.exists() and all(path.exists() for path in SCENES.values()), "sem o jogo montado ou sem as cenas em local-data")
class MeshesTest(unittest.TestCase):
    def test_the_same_as_the_programs(self):
        def play(number):
            with TemporaryDirectory() as saves:
                return subprocess.run([str(GAME), str(SCENES[number]), "--frames", "3", "--check-vu", "1", "--saves", saves], cwd=ROOT, capture_output=True, text=True,
                                      encoding="utf-8", errors="replace", timeout=100)
        with ThreadPoolExecutor(2) as pool:
            for number, result in zip(SCENES, pool.map(play, SCENES)):
                with self.subTest(scene=number):
                    self.assertEqual(result.returncode, 0, result.stderr[-500:])
                    self.assertGreater(int(re.search(r"(\d+) meshes", result.stdout)[1]), LEAST[number])


if __name__ == "__main__":
    unittest.main()
