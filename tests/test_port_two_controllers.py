"""port/input: whose is each controller, and how each one is read. No device is needed: SDL makes them up."""
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

# The number of each button in SDL, and the bit of the same place in an Xbox controller.
BUTTONS = {"south": (0, 0x1000), "east": (1, 0x2000), "west": (2, 0x4000), "north": (3, 0x8000), "back": (4, 0x0020), "start": (6, 0x0010), "left stick": (7, 0x0040),
           "right stick": (8, 0x0080), "left shoulder": (9, 0x0100), "right shoulder": (10, 0x0200), "up": (11, 1), "down": (12, 2), "left": (13, 4), "right": (14, 8)}
KINDS = {"xbox": "xbox", "ds4": "playstation", "ds5": "playstation"}


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class ToolTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = build_port.build_tool("pad_tool")

    def tool(self, *args):
        done = subprocess.run([str(self.exe), *args], capture_output=True, text=True, encoding="utf-8", timeout=60)
        self.assertEqual(done.returncode, 0, done.stderr)
        return done.stdout.strip()


class DeviceTest(ToolTest):
    """A controller that SDL makes up, read as the real ones are."""
    def read(self, kind, *parts):
        lines = self.tool("virtual", kind, *parts).splitlines()
        self.assertEqual(lines[1:], ["rumble=5a5a,ffff", "rumble=0000,0000"])  # and it is gone after being taken away
        name, *values = lines[0].split()
        self.assertEqual(name, KINDS[kind])
        values = dict(part.split("=") for part in values)
        return {name: int(value, 16 if name == "buttons" else 10) for name, value in values.items()}

    def test_nothing_pressed(self):
        for kind in KINDS:
            with self.subTest(kind):
                self.assertEqual(set(self.read(kind).values()), {0})

    def test_each_button(self):
        for name, (number, wanted) in BUTTONS.items():
            with self.subTest(name):
                self.assertEqual(self.read("ds5", f"b{number}")["buttons"], wanted)
        self.assertEqual(self.read("xbox", "b0", "b14")["buttons"], 0x1008)

    def test_sticks_and_triggers(self):
        for kind in KINDS:
            with self.subTest(kind):
                got = self.read(kind, "a0=-32768", "a1=-32768", "a2=32767", "a3=32767", "a4=32767", "a5=-32768")
                self.assertEqual((got["lx"], got["ly"], got["rx"], got["ry"]), (-32768, 32767, 32767, -32767))  # up is negative in SDL and positive here
                self.assertEqual((got["lt"], got["rt"]), (255, 0))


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
