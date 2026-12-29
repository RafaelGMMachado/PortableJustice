"""port/input: whose is each controller, and the HID reports of the DualShock 4 and of the DualSense. No device is needed: the reports are made here by
the public description of the format, not captured from one."""
import subprocess
import sys
import unittest
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

# (byte of the three of buttons, bit) and the button of an Xbox controller in the same place
BUTTONS = {"square": (0, 0x10, 0x4000), "cross": (0, 0x20, 0x1000), "circle": (0, 0x40, 0x2000), "triangle": (0, 0x80, 0x8000), "l1": (1, 0x01, 0x0100), "r1": (1, 0x02, 0x0200),
           "share": (1, 0x10, 0x0020), "options": (1, 0x20, 0x0010), "l3": (1, 0x40, 0x0040), "r3": (1, 0x80, 0x0080)}
KINDS = [(model, link, full) for model in ("ds4", "ds5") for link, full in (("usb", True), ("bt", False), ("bt", True))]


def report(model, link, full, sticks=(128, 128, 128, 128), buttons=(8, 0, 0), triggers=(0, 0)):
    """The first bytes of a report, filled as Windows gives them, and `0xEE` where the program has nothing to read."""
    if model == "ds5" and (full or link == "usb"):
        common = bytes([*sticks, *triggers, 0xEE, *buttons, 0xEE])
    else:
        common = bytes([*sticks, *buttons, *triggers, 0xEE])
    head = b"\x01" if link == "usb" or not full else b"\x11\xc0\x00" if model == "ds4" else b"\x31\x10"
    size = 64 if link == "usb" else 78 if full or model == "ds5" else 547
    return (head + common).ljust(size, b"\xee")


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class ToolTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = build_port.build_tool("pad_tool")

    def tool(self, *args):
        done = subprocess.run([str(self.exe), *args], capture_output=True, text=True, encoding="utf-8", timeout=60)
        self.assertEqual(done.returncode, 0, done.stderr)
        return done.stdout.strip()


class ReportTest(ToolTest):
    def read(self, kind, **parts):
        out = self.tool("sony", kind[0], kind[1], report(*kind, **parts).hex())
        values = dict(part.split("=") for part in out.split())
        return {name: int(value, 16 if name == "buttons" else 10) for name, value in values.items()}

    def test_nothing_pressed(self):
        for kind in KINDS:
            with self.subTest(kind):
                self.assertEqual(set(self.read(kind).values()), {0})

    def test_each_button(self):
        for kind in KINDS:
            for name, (byte, bit, wanted) in BUTTONS.items():
                with self.subTest(kind=kind, button=name):
                    buttons = [8, 0, 0]
                    buttons[byte] |= bit
                    self.assertEqual(self.read(kind, buttons=buttons)["buttons"], wanted)

    def test_the_cross_goes_around(self):
        up, down, left, right = 1, 2, 4, 8
        for kind in KINDS:
            got = [self.read(kind, buttons=(i, 0, 0))["buttons"] for i in range(9)]
            self.assertEqual(got, [up, up | right, right, right | down, down, down | left, left, left | up, 0], kind)

    def test_sticks_and_triggers(self):
        for kind in KINDS:
            with self.subTest(kind):
                got = self.read(kind, sticks=(0, 0, 255, 255), triggers=(17, 255))
                self.assertEqual((got["lx"], got["ly"], got["rx"], got["ry"]), (-32768, 32767, 32766, -32766))  # up is 0 there and positive here
                self.assertEqual((got["lt"], got["rt"]), (17, 255))

    def test_other_reports_are_left_alone(self):
        good = report("ds4", "bt", True)
        for model, link, data in (("ds4", "bt", b"\x12" + good[1:]), ("ds4", "usb", good), ("ds4", "bt", good[:10]), ("ds5", "usb", report("ds5", "bt", True)), ("ds4", "usb", b"\x01"), ("ds5", "bt", b"")):
            self.assertIn("outro", self.tool("sony", model, link, data.hex()))

    def test_vibration(self):
        for model, link, size, start, motors in (("ds4", "usb", 32, "0501", 4), ("ds5", "usb", 48, "0203", 3), ("ds4", "bt", 78, "11c00001", 6), ("ds5", "bt", 78, "31301003", 5)):
            with self.subTest(model=model, link=link):
                out = bytes.fromhex(self.tool("rumble", model, link, "1", "90", "3"))
                self.assertEqual(len(out), size)
                self.assertTrue(out.hex().startswith(start), out.hex())
                self.assertEqual(tuple(out[motors:motors + 2]), (255, 90))
                end = size - 4 if link == "bt" else size
                self.assertFalse(any(out[motors + 2:end]))  # the light stays as it is
                if link == "bt":
                    self.assertEqual(int.from_bytes(out[end:], "little"), zlib.crc32(b"\xa2" + out[:end]))


class PlayersTest(ToolTest):
    def play(self, *steps):
        return self.tool("players", *steps).splitlines()

    def test_one_controller_is_of_the_first_player_or_of_the_second(self):
        self.assertEqual(self.play("", "x0"), ["-1/keyboard/on -1/keyboard/off", "0/xbox/on -1/keyboard/off"])
        self.assertEqual(self.play("2", "2,x0")[1], "-1/keyboard/on 0/xbox/on")
        self.assertEqual(self.play("x0=1000", "2,x0", "x0"), ["0/xbox/on -1/keyboard/off", "-1/keyboard/on 0/xbox/on", "0/xbox/on -1/xbox/off"])  # changed in the options

    def test_two_controllers(self):
        for option in ("", "2,"):
            self.assertEqual(self.play(option + "x0,x1")[0], "0/xbox/on 1/xbox/on")
        self.assertEqual(self.play("2,x0", "2,x0,x2")[1], "2/xbox/on 0/xbox/on")  # who already plays stays
        self.assertEqual(self.play("x0,x1,x2")[0], "0/xbox/on 1/xbox/on")

    def test_a_controller_that_goes_away_leaves_the_other_where_it_was(self):
        self.assertEqual(self.play("x0,x1", "x1", "x0,x1"), ["0/xbox/on 1/xbox/on", "-1/keyboard/on 1/xbox/on", "0/xbox/on 1/xbox/on"])
        self.assertEqual(self.play("x0,x1", "x0", "x0,x3"), ["0/xbox/on 1/xbox/on", "0/xbox/on -1/xbox/off", "0/xbox/on 3/xbox/on"])

    def test_the_first_player_is_missed_only_if_the_controller_was_in_use(self):
        self.assertIn("-1/xbox/off", self.play("x0=1000", "x0", "")[2])
        self.assertIn("0/xbox/on", self.play("x0=1000", "", "x0")[2])
        self.assertIn("-1/xbox/on", self.play("x0=1000", "", "o", "")[3])     # any key: plays on the keyboard
        self.assertIn("-1/keyboard/on", self.play("x0=1000", "k,x0", "")[2])  # already did
        self.assertIn("-1/keyboard/on", self.play("x0", "k", "")[2])

    def test_the_icons_follow_what_was_used_last(self):
        used = [line.split("/")[1] for line in self.play("x0", "k,x0", "x0", "x0=1000", "x0", "o,x0", "k,x0", "k,x0=1000")]
        self.assertEqual(used, ["xbox", "keyboard", "keyboard", "xbox", "xbox", "xbox", "keyboard", "xbox"])
        self.assertEqual(self.play("s100", "k,s100", "s100=10"), ["100/playstation/on -1/keyboard/off", "100/keyboard/on -1/keyboard/off", "100/playstation/on -1/keyboard/off"])

    def test_a_playstation_controller_beside_an_xbox_one(self):
        """DS4Windows and others show the same controller twice: it is one player."""
        self.assertIn(" -1/", self.play("x0,s100*20")[-1])
        self.assertIn(" -1/", self.play("x0,s100", "x0,s100=1000", "x0=1000,s100=1000*3", "x0,s100*20")[-1])  # the copy comes a little later
        self.assertIn(" -1/", self.play("x0=1000,s100", "x0=1000,s100=1000*9", "x0,s100*20")[-1])               # or before
        self.assertIn(" 100/playstation/on", self.play("x0,s100", "x0,s100=10*2", "x0,s100*20")[-1])            # another person
        self.assertIn(" 100/playstation/on", self.play("x0=1000,s100=1000*9", "x0,s100*3", "x0=1000,s100=10*9")[-1])  # both pressed at once, and then not
        self.assertEqual(self.play("s100*300", "s100,x0")[1], "100/playstation/on 0/xbox/on")
        self.assertEqual(self.play("s100", "s100*60", "s100,x0", "s100=1000,x0=1000*9", "s100,x0*20")[-1], "0/xbox/on -1/keyboard/off")  # the copy is made after the controller is plugged in


if __name__ == "__main__":
    unittest.main()
