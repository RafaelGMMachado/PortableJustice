"""port/app/button_words.cpp: START and SELECT, written in some notices, become the key or the button of whoever the notice is for. Each picture has to be the same,
dot by dot, as the one of a language file where the notice already has the other word written in it: the width, the middle and the breaks of the lines too.
Needs the game built (tools/game_image/build.py --app)."""
import os
import re
import struct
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
DISC = build.MAIN / "local-data/extracted-run1"  # a copy of the repository uses the data of the main one
TEMP = os.environ.get("JLH_TMP")
WORDS = {"keyboard": ("Right Ctrl", "Page Up"), "xbox": ("Menu", "View"), "playstation": ("Options", "Share")}
STAY = "Start, Select, RESTART, STARTED, SELECTED."  # not the buttons
TEXTS = {("uistrings", "gsNoControllerPS21"): f"{STAY} The first controller is gone: plug it in, then use the START button to go back", ("uistrings", "gsNoControllerPS22"): f"{STAY} Attach it and press START-SELECT",
         ("uistrings", "gs22"): "Press SELECT to see", ("uistrings", "gsChooseControl"): "Player 2, press START on your controller to continue",
         ("gamestrings", "PS2Tip20"): "Press the SELECT button to enter the Stats Screen"}


def press(button, *frames):
    return "".join(f"{at}:{button} {at + 6}: " for at in frames)


# A new game up to the first level. There: a tip that no level shows, called by hand; the screen of the powers with two players, where one leaves and then the other;
# the controller of the second one drops out and comes back, and then the one of the first.
ONE = press("CROSS", 200, *range(320, 1101, 60), *range(1240, 1701, 60)) + press("TRIANGLE", 2200) + press("SELECT", 2290) + press("TRIANGLE", 2410) + "2660:-"
TWO = press("START", 2010) + press("SELECT", 2100) + press("TRIANGLE", 2330) + "2460:- 2590: " + press("START", 2600)
TIP = "1900:575CD0='PS2Tip20 1901:16EC38(575CD0,0)"
BUTTONS = ("--buttons", "0:keyboard 1950:xbox 1970:playstation 1990:ps2 2005:keyboard 2270:xbox 2290:keyboard 2750:xbox 2770:playstation 2790:ps2",
           "--buttons2", "0:xbox 2390:playstation 2550:xbox 2570:keyboard")
SHOWN = {"tip": {1940: "keyboard", 1960: "xbox", 1980: "playstation"}, "powers, first player": {2260: "keyboard", 2280: "xbox"}, "powers, second player": {2380: "xbox", 2400: "playstation"},
         "second controller": {2540: "playstation", 2560: "xbox"}, "first controller": {2740: "keyboard", 2760: "xbox", 2780: "playstation"}}
AS_IT_WAS = (2000, 2580, 2800)  # with the buttons of the PS2; and the second player, who has no keyboard


@unittest.skipUnless(GAME.is_file() and DISC.is_dir(), "sem o jogo do port (JLH_GAME) ou o disco")
class ButtonWordsTest(unittest.TestCase):
    def setUp(self):
        folder = TemporaryDirectory(dir=TEMP, ignore_cleanup_errors=True)
        self.addCleanup(folder.cleanup)
        self.folder = Path(folder.name)
        controls = (ROOT / "port/input/controls_default.cfg").read_text(encoding="utf-8")
        for old, new in (("key P = START", "key RCTRL = START"), ("key PAGEUP = L1", ""), ("key TAB = SELECT", "key PAGEUP = SELECT")):
            self.assertIn(old, controls)
            controls = controls.replace(old, new)
        (self.folder / "controls.cfg").write_text(controls, encoding="utf-8")
        (self.folder / "languages").mkdir()
        for name, words in (("words", ("START", "SELECT")), *WORDS.items()):
            lines = [f"{table}\t{key}\t" + re.sub(r"\bSELECT\b", words[1], re.sub(r"\bSTART\b", words[0], text))
                     for (table, key), text in TEXTS.items()]
            (self.folder / f"languages/{name}.txt").write_text("\n".join([f"language\t{name}", *lines, ""]), encoding="utf-8")

    def play(self, name, language, frames, every, *more):
        out = self.folder / name
        out.mkdir()
        done = subprocess.run([str(GAME), "-", "--disc", str(DISC), "--languages", str(self.folder / "languages"), "--language", language, "--controls", str(self.folder / "controls.cfg"), "--saves", f"{out}/saves",
                               "--options", f"{out}/o", "--frames", str(frames), "--every", str(every), "--picture", f"{out}/", "--dump", f"{out}/ram", *more], cwd=ROOT, capture_output=True, timeout=170)
        self.assertEqual(done.returncode, 0, done.stderr[-500:])
        return {int(p.stem): p.read_bytes() for p in out.glob("*.ppm") if p.stem.isdigit()}

    def test_the_notices_of_a_game(self):
        game = ("--pad", ONE, "--pad2", TWO, "--do", TIP)
        with ThreadPoolExecutor(2) as pool:
            jobs = [pool.submit(self.play, name, language, 2801, 20, *game, *buttons) for name, language, buttons in
                    (("now", "words", BUTTONS), ("before", "words", ()), *((f"as {name}", name, (*BUTTONS[:3], "ps2")) for name in WORDS))]  # there nothing changes in the notices of the second player
            now, before, *written = [job.result() for job in jobs]
        written = dict(zip(WORDS, written))
        for notice, frames in SHOWN.items():
            for frame, device in frames.items():
                with self.subTest(notice, frame=frame, device=device):
                    self.assertTrue(now[frame] == written[device][frame], "not the picture with the word written")
                    self.assertFalse([other for other in WORDS if other != device and now[frame] == written[other][frame]], "the word does not show")
        for frame in AS_IT_WAS:
            with self.subTest(frame=frame):
                self.assertTrue(now[frame] == before[frame], "START and SELECT did not come back")
                self.assertFalse(now[frame] == written["xbox"][frame], "the word does not show")

    def test_the_second_player_is_asked_to_join(self):
        """A screen of the movie of the menus that only the Xbox reaches: the movie is told to go to it."""
        pad = ("--pad", press("CROSS", 200, 400), "--pad2", "0:")
        self.play("menu", "words", 541, 540, *pad)
        ram = (self.folder / "menu/ram").read_bytes()

        def word(at):
            return struct.unpack_from("<I", ram, at - 0x100000)[0]
        movie = word(word(word(word(0x3FA164))) + 12)
        go = ("--do", f"540:575D50='players_controller 541:332088({movie:X},575D50,0)", "--buttons", "keyboard", "--buttons2", "0:xbox 600:playstation 640:keyboard")
        with ThreadPoolExecutor(2) as pool:
            now, xbox, playstation = pool.map(lambda language: self.play(f"join {language}", language, 661, 20, *pad, *go), ("words", "xbox", "playstation"))
        self.assertTrue(now[580] == xbox[580] != playstation[580])
        self.assertTrue(now[620] == playstation[620] != xbox[620])
        self.assertFalse(now[660] in (xbox[660], playstation[660]))


if __name__ == "__main__":
    unittest.main()
