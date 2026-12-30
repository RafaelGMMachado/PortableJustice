"""port/app/settings.hpp: the configuration file of the game opened with a double click."""
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

MAIN = r"""
#include <cstring>
#include <fstream>
#include <iterator>
#include "settings.hpp"
int main(int argc, char** argv) {
    std::string text = jlh::app::kSettingsText;
    if (argc > 1) {
        std::ifstream in(argv[1], std::ios::binary);
        text.assign(std::istreambuf_iterator<char>(in), {});
    }
    jlh::app::Settings s;
    if (argc < 2) s.fullScreen = false, s.width = s.height = s.scale = s.rate = s.voice = 5, s.placed = s.lighting = true, s.vsync = s.trail = s.heat = false, s.widest = s.sharpness = 5, s.buttons = jlh::app::ButtonStyle::xbox, s.padSecond = true, s.language = 3, s.disc = s.controls = s.saves = s.packs = "x";
    const std::string wrong = jlh::app::parseSettings(text, s);
    std::printf("%d %d %d %d %d %.3f %.2f %d %d %d [%s] [%s] [%s] [%s]|%d%d%d%d %d", s.fullScreen, s.width, s.height, s.scale, s.rate, s.widest, s.sharpness, static_cast<int>(s.buttons), s.padSecond, s.language, s.disc.c_str(), s.controls.c_str(), s.saves.c_str(), s.packs.c_str(),
                s.vsync, s.trail, s.heat, s.lighting, s.voice);
    if (s.placed) std::printf(" %d,%d", s.left, s.top);
    if (s.maximized) std::printf(" maximized");
    std::printf("\n%s", wrong.c_str());
}
"""
DEFAULT = "1 1280 720 0 0 0.000 0.30 0 0 0 [] [] [] []|1110 100"


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class SettingsTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        main = Path(cls.folder.name) / "main.cpp"
        main.write_text(MAIN, encoding="utf-8")
        cls.program = main.with_suffix(".exe")
        subprocess.run([build_port.compiler(), "c++", "-target", "x86-windows-gnu", "-std=c++20", "-O1", "-I", str(ROOT / "port/app"), str(main), "-o", str(cls.program)], check=True)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def read(self, text=None):
        arguments = [str(self.program)]
        if text is not None:
            path = Path(self.folder.name) / "c.txt"
            path.write_bytes(text.encode("utf-8"))
            arguments.append(str(path))
        lines = subprocess.run(arguments, capture_output=True, check=True).stdout.decode("utf-8").replace("\r", "").split("\n", 1)
        return lines[0], lines[1]

    def test_the_file_the_game_writes_is_the_default(self):
        self.assertEqual(self.read(), (DEFAULT, ""))
        self.assertEqual(self.read(""), (DEFAULT, ""))

    def test_values(self):
        text = "\ufefffullscreen = no\r\n\r\n  window=900x700 \r\n# scale = 8\r\nscale = 4\r\naspect = 16:9\r\nsharpness = 0,75\r\nframerate = 60\r\nvsync = no\r\nmotion_trail = no\r\nheat_haze=no\r\nlighting = yes\r\nvoice_volume = 40\r\nposition = -1200,30\r\nbutton_icons = xbox\r\none_controller = player2\r\nlanguage = italian\r\ngame = ..\\Jogos\\Liga da Justiça = 2\r\ncontrols = c.cfg\r\ntexture_packs = Um | *Dois = 2\r\nsaves = s"
        self.assertEqual(self.read(text), ("0 900 700 4 60 1.778 0.75 3 1 4 [..\\Jogos\\Liga da Justiça = 2] [c.cfg] [s] [Um | *Dois = 2]|0001 40 -1200,30", ""))
        self.assertEqual(self.read("fullscreen = no\nfullscreen = yes\nscale = 2\nscale = auto\naspect = 4:3\naspect = auto\nsharpness = 0\nframerate = 60\nframerate = auto\nposition = 5,5\nposition =")[0], DEFAULT.replace("0.30", "0.00"))

    def test_the_names_of_before(self):
        """The file had them in Portuguese; they go on working. A value is only changed where it means that: a folder may be called `sim`."""
        text = "\ufefftela_cheia = não\r\n\r\n  janela=900x700 \r\n# escala = 8\r\nescala = 4\r\nproporcao = 16:9\r\nnitidez = 0,75\r\nquadros = 60\r\nvsync = não\r\nrastro = nao\r\ncalor=nao\r\niluminação = sim\r\nfalas = 40\r\nposição = -1200,30\r\nbotoes = xbox\r\ncontrole_unico = jogador2\r\nidioma = italiano\r\njogo = sim\r\ncontroles = nao\r\ntexturas = livre\r\nsaves = teclado"
        self.assertEqual(self.read(text), ("0 900 700 4 60 1.778 0.75 3 1 4 [sim] [nao] [teclado] [livre]|0001 40 -1200,30", ""))
        for number, name in enumerate(("ingles", "espanhol", "alemao", "frances", "italiano")):
            self.assertEqual(self.read(f"idioma = {name}"), (DEFAULT.replace("0.30 0 0 0", f"0.30 0 0 {number}"), ""))
        self.assertEqual(self.read("janela = 900x700 maximizada"), (DEFAULT.replace("1280 720", "900 700") + " maximized", ""))
        self.assertEqual(self.read("quadros = livre\nbotões = teclado\nproporção = 32:9\niluminacao = nao\nposicao = 1,2"), (DEFAULT.replace("720 0 0", "720 0 -1").replace("0.000", "3.556").replace("0.30 0", "0.30 2") + " 1,2", ""))
        self.assertEqual(self.read("escala = 3")[1], 'line 1: this is not clear: "escala = 3"')

    def test_frame_rates(self):
        for name, rate in (("auto", 0), ("60", 60), ("120", 120), ("144", 144), ("240", 240), ("unlimited", -1)):
            self.assertEqual(self.read(f"framerate = {name}"), (DEFAULT.replace("720 0 0", f"720 0 {rate}"), ""))
        self.assertEqual(self.read("aspect = 32:9"), (DEFAULT.replace("0.000", "3.556"), ""))

    def test_a_maximized_window(self):
        self.assertEqual(self.read("window = 900x700 maximized"), (DEFAULT.replace("1280 720", "900 700") + " maximized", ""))
        self.assertEqual(self.read("window = 900x700 maximized\nwindow = 800x600")[0], DEFAULT.replace("1280 720", "800 600"))
        for value in ("maximized", " maximized", "900x700maximized", "900x700 large", "900x700x maximized", "100x100 maximized", "maximizada"):
            self.assertIn("line 1", self.read("window = " + value)[1], value)

    def test_button_styles(self):
        for number, name in enumerate(("auto", "ps2", "keyboard", "xbox", "playstation")):
            self.assertEqual(self.read(f"button_icons = {name}"), (DEFAULT.replace("0.30 0 0 0", f"0.30 {number} 0 0"), ""))

    def test_errors_name_the_line(self):
        for line in ("fullscreen = maybe", "window = 900", "window = 900x700p", "window = 10x10", "scale = 3", "scale = 16", "aspect = 16", "aspect = 0:9", "sharpness = 1.5", "sharpness = -1",
                     "sharpness = nan", "sharpness = 0.5x", "sharpness =", "framerate = 90", "framerate = 144x", "framerate =", "vsync = 1", "vsync =", "motion_trail = x", "heat_haze = x", "lighting = 1", "voice_volume = 101", "voice_volume = -1", "voice_volume = 5%", "voice_volume =", "position = 5", "position = 1,2,3", "button_icons = sega", "button_icons =", "one_controller = 2", "language = latin", "language =", "volume = 3", "fullscreen"):
            self.assertEqual(self.read(f"# a\n\n{line}\nscale = 2")[1], f'line 3: this is not clear: "{line}"')


if __name__ == "__main__":
    unittest.main()
