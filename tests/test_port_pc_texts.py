"""What the game says about the memory card, the DUALSHOCK 2 and the console, said for the PC (port/app/pc_texts.hpp), in the six languages."""
import re
import subprocess
import tempfile
import unittest
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from test_port_translation import DISC, GAME, MARKS, ROOT, TEMP, compile_, texts

MAIN = """
#include <cstdio>
#include "pc_texts.hpp"
int main(int, char** names) {
    for (const auto& [place, text] : jlh::app::pcTexts(names[1])) {
        std::printf("%s\\t%s\\t", place.first.c_str(), place.second.c_str());
        for (const char16_t letter : text) std::printf("%04X", letter);
        std::puts("");
    }
}
"""
CONSOLE = re.compile(r"memory card|playstation|dualshock|\bps2\b|xbox|\bconsole\b|controller port|puerto de (?:mando|controlador)|controller-anschluss|port de manette|(?:porta del|ingresso) controller", re.I)
# In the tables, but only the Xbox asks for them; the words of the second kind are names of things of a level
NOT_SHOWN = re.compile(r"XboxTip\d+|xboxDiscError")
LANGUAGES = ("english", "spanish", "german", "french", "italian", "portuguese")


def pc_texts(tool, language):
    lines = subprocess.run([str(tool), language], capture_output=True, text=True, check=True, timeout=30).stdout.splitlines()
    return {(table, key): bytes.fromhex(text).decode("utf-16-be") for table, key, text in (line.split("\t") for line in lines)}


@unittest.skipUnless(DISC.is_dir(), "sem o disco")
class TableTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        folder = tempfile.TemporaryDirectory(dir=TEMP, ignore_cleanup_errors=True)
        cls.addClassCleanup(folder.cleanup)
        cls.tool = compile_(Path(folder.name), MAIN)
        cls.disc = texts((DISC / "GAME/DATA/GAMETEXT.LMP;1").read_bytes())

    def test_nothing_of_the_console_stays(self):
        usual = pc_texts(self.tool, "english")
        found = 0
        for language in LANGUAGES[:5]:
            now = pc_texts(self.tool, language)
            self.assertLessEqual(set(now), set(self.disc))
            for place, row in self.disc.items():
                if NOT_SHOWN.fullmatch(place[1]) or not row.get("english"):
                    continue
                before = row.get(language) or row["english"]
                with self.subTest(language, place=place):
                    self.assertNotRegex(now.get(place) or row.get(language) or usual.get(place) or row["english"], CONSOLE)
                found += bool(CONSOLE.search(before))
        self.assertGreater(found, 150)

    def test_the_marks_stay(self):
        """The buttons and the numbers that the game puts in the texts; but the (R) of the names, and the count of blocks of the Xbox."""
        for place, text in pc_texts(self.tool, "english").items():
            marks = Counter(MARKS.findall(self.disc[place]["english"]))
            del marks['$btn("res")']
            if place[1] == "gs188a":
                del marks['$blockreq("add")']
            with self.subTest(place):
                self.assertEqual(Counter(MARKS.findall(text)), marks)


@unittest.skipUnless(GAME.is_file() and DISC.is_dir(), "sem o jogo do port (JLH_GAME) ou o disco")
class GameTest(unittest.TestCase):
    def test_what_the_game_has_in_memory(self):
        def play(language):
            with tempfile.TemporaryDirectory(dir=TEMP, ignore_cleanup_errors=True) as tmp:
                done = subprocess.run([str(GAME), "-", "--disc", str(DISC), "--languages", str(ROOT / "port/languages"), "--language", language, "--saves", f"{tmp}/s", "--options", f"{tmp}/o",
                                       "--frames", "400", "--dump", f"{tmp}/ram"], cwd=ROOT, capture_output=True, timeout=115)
                self.assertEqual(done.returncode, 0, done.stderr[-500:])
                return Path(tmp, "ram").read_bytes()

        wanted = {"english": "Controller 2 is not connected.", "spanish": "Vuelve a conectar el mando 2 y", "german": "Bitte Controller 2 wieder", "french": "Veuillez reconnecter la manette 2 et",
                  "italian": "Ricollegare il controller 2 e", "portuguese": "O controle 2 não está ligado."}
        saving = "Progress is saving. While the below icon is on the screen, do not close the game."
        with ThreadPoolExecutor(3) as pool:
            for language, ram in zip(LANGUAGES, pool.map(play, LANGUAGES)):
                with self.subTest(language):
                    self.assertTrue(wanted[language].encode("utf-16-le") in ram, wanted[language])
                    now = "Salvando o progresso. Enquanto o ícone abaixo estiver na tela, não feche o jogo." if language == "portuguese" else saving
                    self.assertTrue(now.encode("utf-16-le") in ram, now)
                    for old in ("DUALSHOCK", "PlayStation", "memory card", "MEMORY CARD", "Hard Disk"):
                        self.assertFalse(old.encode("utf-16-le") in ram, old)


if __name__ == "__main__":
    unittest.main()
