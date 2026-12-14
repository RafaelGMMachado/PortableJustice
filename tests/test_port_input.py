"""port/input: buffer do scePad, mapeamento teclado/XInput -> pad e o arquivo de configuração."""
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

DEFAULT_CFG = ROOT / "port" / "input" / "pad_default.cfg"
# posição do botão na palavra data[3]<<8 | data[2] (0 = apertado no buffer)
BIT = {"SELECT": 0, "L3": 1, "R3": 2, "START": 3, "UP": 4, "RIGHT": 5, "DOWN": 6, "LEFT": 7, "L2": 8, "R2": 9, "L1": 10,
       "R1": 11, "TRIANGLE": 12, "CIRCLE": 13, "CROSS": 14, "SQUARE": 15}
PRESSURE = ["RIGHT", "LEFT", "UP", "DOWN", "TRIANGLE", "CIRCLE", "CROSS", "SQUARE", "L1", "R1", "L2", "R2"]


class Pad:
    def __init__(self, text):
        match = re.fullmatch(r"buffer=([0-9a-f]{64})", text)
        assert match, text
        self.raw = bytes.fromhex(match.group(1))

    @property
    def word(self):
        return self.raw[2] | self.raw[3] << 8

    def pressed(self):
        return {name for name, bit in BIT.items() if not self.word >> bit & 1}

    @property
    def sticks(self):  # rx, ry, lx, ly
        return tuple(self.raw[4:8])

    def pressure(self, name):
        return self.raw[8 + PRESSURE.index(name)]


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class PadTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = build_port.build_tool("pad_tool")

    def tool(self, *args):
        result = subprocess.run([str(self.exe), *args], capture_output=True, text=True, encoding="utf-8", timeout=60)
        return result.returncode, result.stdout.strip()

    def encode(self, mode="dualshock2", cfg=DEFAULT_CFG, **kw):
        args = ["encode", str(cfg), mode] + [f"{k}={v}" for k, v in kw.items()]
        code, out = self.tool(*args)
        self.assertEqual(code, 0, out)
        return Pad(out)

    # --- formato do buffer ---
    def test_idle_buffers_of_each_mode(self):
        digital = self.encode("digital").raw
        self.assertEqual(digital[:4], bytes([0x00, 0x41, 0xFF, 0xFF]))
        self.assertEqual(digital[4:], bytes(28))
        analog = self.encode("analog").raw
        self.assertEqual(analog[:8], bytes([0x00, 0x73, 0xFF, 0xFF, 0x80, 0x80, 0x80, 0x80]))
        self.assertEqual(analog[8:], bytes(24))
        ds2 = self.encode("dualshock2").raw
        self.assertEqual(ds2[:8], bytes([0x00, 0x79, 0xFF, 0xFF, 0x80, 0x80, 0x80, 0x80]))
        self.assertEqual(ds2[8:], bytes(24))

    def test_every_button_sets_exactly_its_own_bit_active_low(self):
        keys = {"SELECT": "BACKSPACE", "START": "ENTER", "UP": "UP", "RIGHT": "RIGHT", "DOWN": "DOWN", "LEFT": "LEFT",
                "L1": "Q", "R1": "E", "L2": "LSHIFT", "R2": "SPACE", "TRIANGLE": "I", "CIRCLE": "L", "CROSS": "K",
                "SQUARE": "J", "L3": "F", "R3": "G"}
        self.assertEqual(set(keys), set(BIT))
        for button, key in keys.items():
            pad = self.encode(keys=key)
            self.assertEqual(pad.pressed(), {button}, key)
            self.assertEqual(pad.word, 0xFFFF & ~(1 << BIT[button]), key)

    def test_pressure_only_in_dualshock2_and_only_for_buttons_that_have_it(self):
        self.assertEqual(self.encode(keys="K").pressure("CROSS"), 255)
        self.assertEqual(self.encode("analog", keys="K").raw[8:], bytes(24))
        self.assertEqual(self.encode("digital", keys="K").raw[4:], bytes(28))
        pad = self.encode(keys="F")  # L3 não tem sensor de pressão
        self.assertEqual(pad.raw[8:], bytes(24))

    def test_both_ends_of_the_digital_word_are_independent_bytes(self):
        pad = self.encode(keys="K,ENTER")  # CROSS no byte alto, START no baixo
        self.assertEqual(pad.raw[2], 0xFF & ~(1 << 3))
        self.assertEqual(pad.raw[3], 0xFF & ~(1 << 6))

    # --- sticks ---
    def test_keyboard_sticks_go_to_the_extremes_and_opposites_cancel(self):
        self.assertEqual(self.encode(keys="W").sticks, (128, 128, 128, 0))     # cima = 0
        self.assertEqual(self.encode(keys="S").sticks, (128, 128, 128, 255))
        self.assertEqual(self.encode(keys="A").sticks, (128, 128, 0, 128))
        self.assertEqual(self.encode(keys="D").sticks, (128, 128, 255, 128))
        self.assertEqual(self.encode(keys="A,D").sticks, (128, 128, 128, 128))
        self.assertEqual(self.encode(keys="NUMPAD8,NUMPAD6").sticks, (255, 0, 128, 128))
        self.assertEqual(self.encode(keys="W,D").sticks[2:], (255, 0))

    def test_xinput_stick_deadzone_range_and_inverted_y(self):
        self.assertEqual(self.encode(lx=5000).sticks[2], 128)                  # dentro da zona morta
        self.assertEqual(self.encode(lx=32767).sticks[2], 255)
        self.assertEqual(self.encode(lx=-32768).sticks[2], 0)
        self.assertEqual(self.encode(ly=32767).sticks[3], 0)                   # XInput: cima positivo; PS2: cima = 0
        self.assertEqual(self.encode(ly=-32768).sticks[3], 255)
        self.assertEqual(self.encode(rx=32767, ry=32767).sticks[:2], (255, 0))
        mid = self.encode(lx=20000).sticks[2]
        self.assertTrue(128 < mid < 255, mid)

    def test_controller_stick_wins_over_keyboard_only_when_it_deflects_more(self):
        self.assertEqual(self.encode(keys="D", lx=-32768).sticks[2], 128 + 127)   # teclado (|1|) empata, fica o teclado
        self.assertEqual(self.encode(keys="D", lx=-32768).sticks[2], 255)

    # --- controle XInput ---
    def test_xinput_buttons_and_dpad(self):
        for name, button in (("A", "CROSS"), ("B", "CIRCLE"), ("X", "SQUARE"), ("Y", "TRIANGLE"), ("LB", "L1"), ("RB", "R1"),
                             ("BACK", "SELECT"), ("START", "START"), ("LTHUMB", "L3"), ("RTHUMB", "R3"),
                             ("DPAD_UP", "UP"), ("DPAD_DOWN", "DOWN"), ("DPAD_LEFT", "LEFT"), ("DPAD_RIGHT", "RIGHT")):
            self.assertEqual(self.encode(xbuttons=name).pressed(), {button}, name)
        self.assertEqual(self.encode(xbuttons="A,Y").pressed(), {"CROSS", "TRIANGLE"})

    def test_triggers_are_analog_pressure_with_a_threshold(self):
        pad = self.encode(lt=200)
        self.assertEqual(pad.pressed(), {"L2"})
        self.assertEqual(pad.pressure("L2"), 200)
        self.assertEqual(self.encode(rt=255).pressure("R2"), 255)
        self.assertEqual(self.encode(lt=29).pressed(), set())       # abaixo de trigger_threshold = 30
        self.assertEqual(self.encode(lt=29).pressure("L2"), 0)
        self.assertEqual(self.encode(lt=30).pressed(), {"L2"})

    def test_keyboard_and_controller_merge(self):
        pad = self.encode(keys="K", xbuttons="B", lt=100)
        self.assertEqual(pad.pressed(), {"CROSS", "CIRCLE", "L2"})

    # --- configuração ---
    def test_default_config_is_valid_and_covers_every_ps2_button_from_both_sources(self):
        code, out = self.tool("check-config", str(DEFAULT_CFG))
        self.assertEqual(code, 0, out)
        text = DEFAULT_CFG.read_text(encoding="utf-8")
        targets = {kind: set() for kind in ("key", "xinput")}
        for kind, target in re.findall(r"^(key|xinput)\s+\S+\s*=\s*(\w+)", text, re.M):
            targets[kind].add(target)
        for kind in targets:
            self.assertGreaterEqual(targets[kind], set(BIT), kind)
        self.assertGreaterEqual(targets["key"], {"LSTICK_UP", "LSTICK_DOWN", "LSTICK_LEFT", "LSTICK_RIGHT",
                                                 "RSTICK_UP", "RSTICK_DOWN", "RSTICK_LEFT", "RSTICK_RIGHT"})

    def test_edited_config_changes_the_mapping(self):
        with tempfile.TemporaryDirectory() as tmp:
            cfg = Path(tmp) / "pad.cfg"
            cfg.write_text("# só um botão\nkey Z = CROSS\nkey z = SQUARE\nxinput X = START\n"
                           "deadzone = 0.5\ntrigger_threshold = 100\nxinput RTRIGGER = L1\n", encoding="utf-8")
            self.assertEqual(self.encode(cfg=cfg, keys="Z").pressed(), {"CROSS", "SQUARE"})   # duas regras na mesma tecla
            self.assertEqual(self.encode(cfg=cfg, keys="K").pressed(), set())                 # o padrão não vale
            self.assertEqual(self.encode(cfg=cfg, xbuttons="X").pressed(), {"START"})
            self.assertEqual(self.encode(cfg=cfg, rt=99).pressed(), set())
            pad = self.encode(cfg=cfg, rt=100)
            self.assertEqual((pad.pressed(), pad.pressure("L1")), ({"L1"}, 100))
            self.assertEqual(self.encode(cfg=cfg, lx=15000).sticks[2], 128)                   # deadzone 0.5

    def test_config_errors_are_reported_with_line_numbers(self):
        with tempfile.TemporaryDirectory() as tmp:
            cfg = Path(tmp) / "bad.cfg"
            cfg.write_text("key W = LSTICK_UP\n"
                           "key NOPE = CROSS\n"
                           "key W = BOTAO\n"
                           "sem igual\n"
                           "xinput Q = CROSS\n"
                           "deadzone = 2\n"
                           "xinput LTRIGGER = START\n"
                           "tipo W = CROSS\n", encoding="utf-8")
            code, out = self.tool("check-config", str(cfg))
            self.assertEqual(code, 1)
            lines = out.splitlines()
            self.assertEqual([line.split(":")[0] for line in lines],
                             [f"erro linha {n}" for n in (2, 3, 4, 5, 6, 7, 8)])

    def test_bad_arguments(self):
        self.assertEqual(self.tool("encode", str(DEFAULT_CFG), "turbo")[0], 1)
        self.assertEqual(self.tool("encode", str(DEFAULT_CFG), "digital", "keys=NOPE")[0], 2)
        self.assertEqual(self.tool("encode", str(DEFAULT_CFG), "digital", "xbuttons=NOPE")[0], 2)
        self.assertEqual(self.tool("check-config", "arquivo-que-nao-existe.cfg")[0], 1)
        self.assertEqual(self.tool()[0], 2)

    def test_two_runs_are_identical(self):
        args = ("encode", str(DEFAULT_CFG), "dualshock2", "keys=W,K,Q", "xbuttons=B", "lt=77", "lx=12345", "ry=-30000")
        self.assertEqual(self.tool(*args), self.tool(*args))

    def test_live_polling_smoke(self):
        # O teclado real pode estar com teclas apertadas: só conferimos o formato e o código de saída.
        code, out = self.tool("live", str(DEFAULT_CFG), "digital", "frames=2")
        self.assertEqual(code, 0)
        lines = out.splitlines()
        self.assertEqual(len(lines), 2)
        for line in lines:
            self.assertEqual(Pad(line).raw[:2], bytes([0x00, 0x41]))


if __name__ == "__main__":
    unittest.main()
