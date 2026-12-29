"""A iluminação extra (Gs::lightScene): o que brilha clareia o que está perto, a HUD fica como é, e fora do jogo nada muda."""
import os
import subprocess
import sys
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "game_image"))
import build  # noqa: E402

FRAMES = ROOT / "local-data" / "build" / "game-app" / "frames"
OUT = Path(os.environ.get("JLH_APP_OUT") or ROOT / "local-data" / "build" / "game-app")
CASES = {  # estado, quadro, o resto
    "cave": ("5", 60, ()), "large": ("5", 60, ("--scale", "4")), "console": ("5", 60, ("--fine", "0", "--scale", "1")),
    "street": ("18", 60, ()), "no bars": ("18", 60, ("--do", " ".join(f"{n}:3F6ED0=1" for n in range(40, 61)))), "heroes": ("16", 40, ()), "powers": ("13", 200, ())}


@unittest.skipUnless((FRAMES / "18" / "state.bin").exists(), "sem os quadros gravados")
class LightTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = build.build(ROOT, OUT, 3, True)[0]
        jobs = [(name, light) for name in CASES for light in ("0", "1")] + [("cave", None)]
        with ThreadPoolExecutor(3) as pool:
            cls.got = dict(zip(jobs, pool.map(lambda job: cls.play(*job), jobs)))

    @classmethod
    def play(cls, name, light):
        scene, frame, more = CASES[name]
        with tempfile.TemporaryDirectory() as folder:
            done = subprocess.run([str(cls.exe), str(FRAMES / scene / "state.bin"), "--frames", str(frame + 1), "--every", str(frame), "--picture", folder + "/", "--window", "640x480", "--saves", folder,
                                   "--dump", folder + "/ram.bin", *(("--light", light) if light else ()), *(() if "--scale" in more else ("--scale", "2")), *more], cwd=ROOT, capture_output=True, text=True, errors="replace")
            if done.returncode:
                raise AssertionError(done.stderr)
            pixels = np.frombuffer((Path(folder) / f"{frame}_janela.ppm").read_bytes()[-640 * 480 * 3:], np.uint8).reshape(480, 640, 3).astype(int)
            return pixels, (Path(folder) / "ram.bin").read_bytes()

    def change(self, name):
        return self.got[name, "1"][0] - self.got[name, "0"][0]

    def test_off_unless_chosen(self):
        np.testing.assert_array_equal(self.got["cave", None][0], self.got["cave", "0"][0])

    def test_what_shines_lights_what_is_near(self):
        for name in ("cave", "large"):
            before, change = self.got[name, "0"][0], self.change(name)
            pool = (before[..., 0] < 60) & (before[..., 1] > 230) & (before[..., 2] > 230)
            pool[:, :380] = pool[:260] = False  # a poça grande, embaixo à direita
            y, x = np.nonzero(pool)
            self.assertGreater(len(x), 2000)
            down, across = np.mgrid[0:480, 0:640]
            apart = np.hypot((across - x.mean()) / (np.ptp(x) / 2), (down - y.mean()) / (np.ptp(y) / 2))
            dark = before.max(axis=2) < 150
            near, far = change[(apart > 1.1) & (apart < 1.5) & dark], change[(apart > 2.2) & (apart < 2.8) & dark]
            self.assertGreater(near[:, 1:].mean(), far[:, 1:].mean() + 6, name)
            self.assertGreater(near[:, 1:].mean(), near[:, 0].mean() + 6, name)  # na cor da poça
            self.assertLess(np.abs(change[pool]).mean(), 3, name)

    def test_the_bars_stay_as_they_are(self):
        for x in (80, 558):  # os dois retratos
            face = (slice(60, 84), slice(x - 12, x + 12))
            self.assertLessEqual(np.abs(self.change("cave")[face]).max(), 2)
            self.assertGreater(np.ptp(self.got["cave", "0"][0][face]), 100)

    def test_closed_corners(self):
        """Com a profundidade: o carro escurece em volta da placa do teto, e a rua aberta quase não."""
        change = self.change("street").mean(axis=2)
        self.assertGreater(np.abs(change).max(), 5)
        self.assertLess(change.min(), -8)
        self.assertGreater(change[330:400, 420:500].mean(), -2.5)

    def test_a_scene_without_bars(self):
        """O jogo esconde o painel nas cenas (D_003F6ED0)."""
        self.assertGreater(np.abs(self.change("no bars")).max(), 8)

    def test_only_in_the_game(self):
        for name in ("console", "heroes", "powers"):
            np.testing.assert_array_equal(self.got[name, "0"][0], self.got[name, "1"][0], name)

    def test_the_game_does_not_know(self):
        for name in ("cave", "street"):
            self.assertEqual(self.got[name, "0"][1] == self.got[name, "1"][1], True, name)


if __name__ == "__main__":
    unittest.main()
