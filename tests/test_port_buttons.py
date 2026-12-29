"""port/app/buttons.cpp: the buttons that the game shows become keys, Xbox or PlayStation buttons, nothing else in the picture changes, and going back to the ones of
the PS2 gives the original picture. Needs the game built (tools/game_image/build.py --app)."""
import os
import subprocess
import sys
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "game_image"))
import build  # noqa: E402

GAME = Path(os.environ.get("JLH_GAME", ROOT / "local-data/build/game-app/game.exe"))
DATA = build.MAIN / "local-data"  # a copy of the repository uses the data of the main one
STATE, DISC = DATA / "build/game-app/frames/{}/state.bin", DATA / "extracted-run1"
# scene, pad, and where the buttons are at frames 40, 60 and 80 (left, top, right, bottom; scale 1)
CASES = {
    "text": (7, "", [(204, 330, 228, 356)]),
    "wheel": (2, "1:L1", [(88, 274, 148, 358), (144, 270, 176, 302)]),
    "menu": (2, "1:START 4:", [(229, 360, 257, 388), (339, 360, 367, 388)]),
}
STYLES = "0:teclado 45:xbox 65:ps2"


def picture(path):
    data = path.read_bytes()
    _, size, _, dots = data.split(b"\n", 3)
    width, height = map(int, size.split())
    return width, height, dots


@unittest.skipUnless(GAME.exists() and all(Path(str(STATE).format(n)).exists() for n in (2, 7)), "sem o jogo montado ou sem as cenas em local-data")
class ButtonsTest(unittest.TestCase):
    def test_only_the_buttons_change_and_the_original_ones_come_back(self):
        with TemporaryDirectory() as folder:
            def play(job):
                name, styled = job
                scene, pad, _ = CASES[name]
                out = Path(folder) / f"{name}{styled}"
                out.mkdir()
                command = [str(GAME), str(STATE).format(scene), "--disc", str(DISC), "--frames", "81", "--every", "20", "--picture", f"{out}/", "--saves", str(out)]
                command += (["--pad", pad] if pad else []) + (["--controls", "port/input/pad_default.cfg", "--buttons", STYLES] if styled else [])
                result = subprocess.run(command, cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=100)
                return result, {frame: picture(out / f"{frame}.ppm") for frame in (40, 60, 80) if (out / f"{frame}.ppm").exists()}
            jobs = [(name, styled) for name in CASES for styled in (0, 1)]
            with ThreadPoolExecutor(3) as pool:
                played = dict(zip(jobs, pool.map(play, jobs)))
        for name, (_, _, places) in CASES.items():
            with self.subTest(name):
                (first, plain), (second, styled) = played[name, 0], played[name, 1]
                self.assertEqual((first.returncode, second.returncode), (0, 0), second.stderr[-300:])
                self.assertEqual(plain[80], styled[80], "the original buttons did not come back")
                changed = {}
                for frame in (40, 60):
                    (width, _, a), (_, _, b) = plain[frame], styled[frame]
                    dots = {(i // 3 % width, i // 3 // width) for i in range(len(a)) if a[i] != b[i]}
                    inside = [{p for p in dots if left <= p[0] < right and top <= p[1] < bottom} for left, top, right, bottom in places]
                    self.assertTrue(all(len(some) > 40 for some in inside), f"frame {frame}: {[len(some) for some in inside]}")
                    outside = dots.difference(*inside)
                    self.assertFalse(outside, f"frame {frame}: {len(outside)} dots, {min(outside, default=0)} to {max(outside, default=0)}")
                    if name == "menu":  # Select and Back: the same size, another letter
                        looks = [[b[3 * (y * width + x):][:3] for y in range(top, bottom) for x in range(left, right)] for left, top, right, bottom in places]
                        light = [[i for i, dot in enumerate(look) if min(dot) > 200 or (frame == 60 and max(dot) - min(dot) > 120 and dot[1] > 150)] for look in looks]
                        self.assertNotEqual(*light, "two buttons with the same letter")
                    changed[frame] = [b[3 * (y * width + x):][:3] for x, y in sorted(set().union(*inside))]
                self.assertNotEqual(changed[40], changed[60], "keys and Xbox buttons look the same")

    def test_the_ones_of_playstation(self):
        """The pictures of the game are already the right ones, but for a button with another function."""
        usual = (ROOT / "port/input/controls_default.cfg").read_text(encoding="utf-8")
        changed = usual.replace("xinput A = CROSS", "xinput A = L1").replace("xinput B = CIRCLE", "xinput B = SQUARE").replace("xinput X = SQUARE", "xinput X = CIRCLE").replace("xinput LB = L1", "xinput LB = CROSS")
        scene, pad, places = CASES["wheel"]
        with TemporaryDirectory() as folder:
            pictures = []
            for name, text, style in (("ps2", usual, "ps2"), ("usual", usual, "playstation"), ("changed", changed, "playstation"), ("xbox", changed, "xbox")):
                out = Path(folder) / name
                out.mkdir()
                (out / "controles.cfg").write_text(text, encoding="utf-8")
                result = subprocess.run([str(GAME), str(STATE).format(scene), "--disc", str(DISC), "--frames", "41", "--every", "40", "--picture", f"{out}/", "--saves", str(out), "--pad", pad,
                                         "--controls", str(out / "controles.cfg"), "--buttons", style], cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=100)
                self.assertEqual(result.returncode, 0, result.stderr[-300:])
                pictures.append(picture(out / "40.ppm"))
        ps2, same, other, xbox = pictures
        self.assertEqual(ps2, same)
        left, top, right, bottom = places[0]
        dots = {(i // 3 % ps2[0], i // 3 // ps2[0]) for i in range(len(ps2[2])) if ps2[2][i] != other[2][i]}
        self.assertGreater(len(dots), 120)  # the cross, the circle and the square; the triangle is where it was
        self.assertFalse([p for p in dots if not (left <= p[0] < right and top <= p[1] < bottom)])
        self.assertFalse([p for p in dots if p[1] < top + 20 and left + 20 <= p[0] < right - 20])
        self.assertNotEqual(other, xbox)


if __name__ == "__main__":
    unittest.main()
