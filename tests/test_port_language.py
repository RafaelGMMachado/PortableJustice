"""The languages that the disc has and the game never offers (lumpInLanguage, in port/app/psp.cpp): the texts of one take the place of the English ones."""
import subprocess
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from test_port_psp import DISC, GAME

ROOT = Path(__file__).resolve().parents[1]
# The place in g_languages, and "Start New Game", "empty" and "Options" in each
WORDS = {1: ("Empezar partida nueva", "vacío", "Opciones"), 2: ("Neues Spiel starten", "leer", "Optionen"), 3: ("Nouvelle partie", "vide", "Options"), 4: ("Inizia una nuova partita", "vuoto", "Opzioni")}


def press(button, *frames):
    return "".join(f"{at}:{button} {at + 6}: " for at in frames)


@unittest.skipUnless(GAME.is_file() and DISC.is_dir(), "sem o jogo do port (JLH_GAME) ou o disco")
class GameTest(unittest.TestCase):
    def play(self, language, saves, frames, pad, steps=""):
        done = subprocess.run([str(GAME), "-", "--disc", str(DISC), "--saves", str(saves), "--language", str(language), "--frames", str(frames), "--pad", pad, "--do", steps, "--dump", f"{saves}/ram"],
                              cwd=ROOT, capture_output=True, timeout=115)
        self.assertEqual(done.returncode, 0, (done.stdout + done.stderr)[-500:])
        ram = Path(saves, "ram")
        data = ram.read_bytes()
        ram.unlink()
        return [line.split()[2].rstrip(b":") for line in done.stdout.splitlines() + done.stderr.splitlines() if line.startswith(b"Level loaded")], data

    def test_a_game_in_each(self):
        """A save made in English opens in the others: the names that have no translation are the English ones, and not missing."""
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
            Path(tmp, "0").mkdir()
            start = press("CROSS", 200, *range(320, 1101, 60))
            _, english = self.play(0, f"{tmp}/0", 2300, start + press("CROSS", *range(1240, 1701, 60)), "2000:19A118()")
            for words in WORDS.values():
                self.assertNotIn(words[0].encode("utf-16-le"), english)

            def one(language):
                folder = Path(tmp, str(language))
                subprocess.run(["cmd", "/c", "xcopy", str(Path(tmp, "0")), str(folder), "/E", "/I", "/Q"], check=True, capture_output=True)
                return self.play(language, folder, 1600, press("CROSS", 200, 560) + press("DOWN", 660) + press("CROSS", *range(760, 1101, 60)))

            with ThreadPoolExecutor(2) as pool:
                for language, (loaded, ram) in zip(WORDS, pool.map(one, WORDS)):
                    with self.subTest(language):
                        self.assertEqual(loaded, [b"intro", b"e1l1a"])
                        for word in WORDS[language]:
                            self.assertIn((word + "\0").encode("utf-16-le"), ram)
                        self.assertNotIn("Start New Game".encode("utf-16-le"), ram)


if __name__ == "__main__":
    unittest.main()
