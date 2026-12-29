"""Two players on the same PC, in the whole game and without a window: the second one joins with Start and moves the other hero, opens the menus with their own
controller, and the game stops when it goes away; and with one player nothing changes, with or without a second controller."""
import os
import struct
import subprocess
import sys
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "game_image"))
import build  # noqa: E402

DATA = build.MAIN / "local-data"  # a copy of the repository uses the data of the main one
GAME = Path(os.environ.get("JLH_GAME", ROOT / "local-data/build/game-app/game.exe"))
STATE, DISC = DATA / "build/game-app/frames/0/state.bin", DATA / "extracted-run1"
HUMANS, PORTS, MENU_OF, MISSED, PAUSED, PADS, PLAYERS, MOTORS = 0x3FABF0, 0x3FB1C8, 0x3FA174, 0x3F798C, 0x3F786C, 0x5ECA50, 0x6C2D60, 0x6D1140
JOIN = "20:START 26: "


class Run:
    def __init__(self, ram, pictures, settings):
        self.ram, self.pictures, self.settings = ram, pictures, settings

    def get(self, address, form="<i"):
        return struct.unpack_from(form, self.ram, address - 0x100000)[0]

    @property
    def humans(self):
        return self.get(HUMANS)

    def of(self, port):
        """The player of a controller."""
        return next(i for i in range(2) if self.get(PORTS + i, "b") == port)

    def place(self, player):
        actor = self.get(PLAYERS + 0xB8 * player + 0x6C)
        return [self.get(actor + 0x38 + 4 * i, "<f") for i in range(3)]


@lru_cache(None)
def play(frames, pad="", pad2="", every=0, more=()):
    with tempfile.TemporaryDirectory() as folder:
        command = [str(GAME), str(STATE), "--frames", str(frames), "--steps", "1", "--saves", f"{folder}/saves", "--options", f"{folder}/o", "--disc", str(DISC), "--dump", f"{folder}/ram.bin",
                   "--controls", str(ROOT / "port/input/controls_default.cfg"), *more]
        for name, value in (("--pad", pad), ("--pad2", pad2)):
            command += [name, value] if value else []
        command += ["--every", str(every), "--picture", f"{folder}/"] if every else []
        done = subprocess.run(command, cwd=ROOT, capture_output=True, text=True, errors="replace", timeout=110)
        if done.returncode:
            raise AssertionError(done.stderr[-500:])
        here = Path(folder)
        pictures = {int(p.stem): p.read_bytes() for p in here.glob("*.ppm") if p.stem.isdigit()}
        settings = here / "oconfiguracao.txt"
        return Run((here / "ram.bin").read_bytes(), pictures, settings.read_text(encoding="utf-8") if settings.exists() else "")


def together(*runs):
    with ThreadPoolExecutor(2) as pool:
        return list(pool.map(lambda run: play(*run[:-1], **run[-1]) if isinstance(run[-1], dict) else play(*run), runs))


def distance(a, b):
    return sum((x - y) ** 2 for x, y in zip(a, b)) ** 0.5


@unittest.skipUnless(GAME.exists() and STATE.exists() and DISC.is_dir(), "sem o jogo construído ou sem os estados")
class TwoPlayersTest(unittest.TestCase):
    def test_one_player_is_the_same_with_a_second_controller(self):
        """The partner is still moved by the game, which writes in the same port."""
        walk = "10:LSTICK_UP,LSTICK_LEFT 150:CROSS 160: 170:LSTICK_RIGHT 260:"
        alone, beside = together((300, walk, "", 20), (300, walk, "0:", 20))
        self.assertEqual((alone.humans, beside.humans), (1, 1))
        self.assertEqual((alone.get(PADS + 0x38 + 4), beside.get(PADS + 0x38 + 4)), (0, 15))  # connected
        for player in range(2):
            self.assertEqual(alone.place(player), beside.place(player))
        self.assertEqual(alone.pictures, beside.pictures)
        still = play(5)
        self.assertGreater(distance(alone.place(alone.of(1)), still.place(still.of(1))), 60)  # the partner did follow

    def test_the_second_one_joins_and_moves_only_their_hero(self):
        still, walked, first = together((200, "", JOIN), (200, "", JOIN + "60:LSTICK_LEFT"), (200, "60:LSTICK_LEFT", JOIN))
        self.assertEqual([run.humans for run in (still, walked, first)], [2, 2, 2])
        one, two = still.of(0), still.of(1)
        self.assertEqual({one, two}, {0, 1})
        self.assertEqual([still.get(PLAYERS + 0xB8 * i + 0x70) for i in range(2)], [0, 0])  # the game moves neither
        self.assertGreater(distance(walked.place(two), still.place(two)), 60)
        self.assertLess(distance(walked.place(one), still.place(one)), 5)
        self.assertGreater(distance(first.place(one), still.place(one)), 60)
        self.assertLess(distance(first.place(two), still.place(two)), 5)

    def test_the_buttons_of_the_second_hero_are_the_ones_of_the_characters(self):
        """The two halves of the file of controls, as for the first player: `|X` only reaches the hero."""
        still, hero, menus = together((90, "", JOIN), (90, "", JOIN + "60:|TRIANGLE 66:"), (90, "", JOIN + "60:TRIANGLE| 66:"))
        two = still.of(1)
        self.assertGreater(hero.place(two)[2] - still.place(two)[2], 10)  # a jump
        self.assertAlmostEqual(menus.place(two)[2], still.place(two)[2], delta=1)

    def test_the_menus_are_of_who_opened_them(self):
        opened = JOIN + "60:START 66: "
        still, other, own, powers = together((200, "", opened, 199), (200, "120:DOWN 126:", opened, 199), (200, "", opened + "120:DOWN 126:", 199), (200, "", JOIN + "60:SELECT 66:", 199))
        self.assertEqual([run.get(MENU_OF) for run in (still, other, own)], [1, 1, 1])
        self.assertTrue(all(run.get(PAUSED) for run in (still, own, powers)))
        self.assertEqual(still.pictures[199], other.pictures[199])
        self.assertNotEqual(still.pictures[199], own.pictures[199])
        self.assertNotEqual(still.pictures[199], powers.pictures[199])

    def test_each_one_has_their_half_of_the_powers_screen(self):
        opened = JOIN + "60:SELECT 66: "
        still, second, first = together((200, "", opened, 199), (200, "", opened + "120:RIGHT 126:", 199), (200, "120:RIGHT 126:", opened, 199))
        halves = [self.halves(run.pictures[199]) for run in (still, second, first)]
        changed = [[a != b for a, b in zip(halves[0], other)] for other in halves[1:]]
        self.assertEqual([sum(sides) for sides in changed], [1, 1])
        self.assertNotEqual(*changed)

    @staticmethod
    def halves(picture):
        """The two sides of a P6, without the strip in the middle."""
        magic, size, top, pixels = picture.split(b"\n", 3)
        width, height = map(int, size.split())
        rows = [pixels[y * width * 3:(y + 1) * width * 3] for y in range(height)]
        return [b"".join(row[:width * 45 // 100 * 3] for row in rows), b"".join(row[width * 55 // 100 * 3:] for row in rows)]

    def test_each_controller_has_its_own_vibration(self):
        """What the game sends to the motors, asked for in the memory; the controller itself is not here."""
        runs = together(*((90, "", JOIN, 0, ("--do", f"80:{PADS + 0x38 * port + 0x28:X}=3C")) for port in range(2)))
        self.assertEqual([[bool(run.get(MOTORS + 8 * port + 4)) for port in range(2)] for run in runs], [[True, False], [False, True]])

    def test_both_choose_their_heroes(self):
        """The screen of the choice, with two cursors: the second one leaves theirs a line below and the first one another."""
        level = ("--levels", "60:e9l1")
        one, two = "300:CROSS 306: 560:DOWN 566: 600:CROSS 606: 680:CROSS 686: 760:CROSS 766:", "20:START 26: 480:DOWN 486: 520:CROSS 526:"
        run = play(850, one, two, 0, level)
        self.assertEqual(run.humans, 2)
        self.assertEqual(sorted(run.get(PLAYERS + 0xB8 * i) for i in range(2)), [3, 4])

    def test_the_second_one_reaches_the_page_of_the_port(self):
        """Options (one line below: there is "Remove Human Player 2"), Controls, One Controller."""
        steps, time = JOIN + "60:START 66: ", 110
        for step in "DOWN DOWN DOWN DOWN CROSS 40 DOWN DOWN DOWN CROSS DOWN DOWN RIGHT TRIANGLE TRIANGLE".split():
            if step.isdigit():
                time += int(step)
                continue
            steps += f"{time}:{step} {time + 4}: "
            time += 14
        self.assertIn("\ncontrole_unico = jogador2\n", play(time + 10, "", steps).settings)

    def test_the_game_stops_when_a_controller_goes_away(self):
        gone, back, first, alone = together((200, "", JOIN + "100:-"), (260, "", JOIN + "100:- 200: 220:START 226:"), (200, "100:-", JOIN), (200, "100:-", ""))
        for run in (gone, first, alone):
            self.assertEqual((run.get(MISSED, "b"), bool(run.get(PAUSED)) or run.get(0x3F7874) != 0), (1, True))
        self.assertEqual(back.get(MISSED, "b"), 0)
        self.assertEqual(back.humans, 2)
        self.assertEqual(play(200, "", "20: 100:-").get(MISSED, "b"), 0)  # nobody was playing with it


if __name__ == "__main__":
    unittest.main()
