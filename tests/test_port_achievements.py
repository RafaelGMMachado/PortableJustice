"""Achievements in the whole game: the functions of the game that grant them, against the rules over the memory (those of the RetroAchievements set),
which must fire in the same runs; the file that keeps them; and the list the game and the site use."""
import ctypes
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
import threading
import time
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import achievements  # noqa: E402

GAME = Path(os.environ.get("JLH_GAME", ROOT / "local-data/build/game-app/game.exe"))
FRAMES = ROOT / "local-data/build/game-app/frames"
LIST = json.loads(achievements.LIST.read_text(encoding="utf-8"))
READY = unittest.skipUnless(GAME.exists() and (FRAMES / "18/state.bin").exists(), "sem o jogo construído ou sem os estados")
HEROES = ["the-man-of-steel", "the-last-son-of-mars", "the-worlds-greatest-detective", "the-amazon-princess", "the-fastest-man-alive", "the-emerald-guardian", "mistress-of-magic",
          "the-emerald-guardian", "the-emerald-guardian", "the-emerald-archer", "king-of-the-seven-seas", "the-winged-warrior", "the-relentless-huntress"]
SAVE, PLAYER, SHOP, TEXT = 0x3A5CE0, 0x6C2D60, 0x3A63E8, 0x1FFF000


def kept_file(**achievements):
    return json.dumps({"achievements": {name.replace("_", "-"): when for name, when in achievements.items()}})


def play(state, frames, steps="", levels="", pad="", kept="", extra=(), environment=None):
    """(granted by the functions, granted by the rules, the file, everything it said) of a run without a window."""
    with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
        tmp = Path(tmp)
        (tmp / "regras.txt").write_text("".join(f"{a['event']} {a['rule']}\n" for a in LIST if "rule" in a) + "caiu 0xX003fabcc<d0xX003fabcc\nna-mao I:0xX006c2dcc_0xX000007a4=1\n")
        if kept:
            (tmp / "achievements.json").write_text(kept, encoding="utf-8")
        given = [x for name, value in (("--do", steps), ("--levels", levels), ("--pad", pad)) if value for x in (name, value)]
        done = subprocess.run([str(GAME), str(state if isinstance(state, Path) else FRAMES / f"{state}/state.bin"), "--frames", str(frames), "--rules", str(tmp / "regras.txt"), "--achievements", str(tmp / "achievements.json"), *given, *extra],
                              cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=110, env={**os.environ, **(environment or {})})
        said = done.stdout + done.stderr
        if done.returncode:
            raise AssertionError(f"saída {done.returncode}: {said[-600:]}")
        file = tmp / "achievements.json"
        return re.findall(r"^achievement: (\S+)", said, re.M), re.findall(r"^rule: (\S+)", said, re.M), file.read_text(encoding="utf-8") if file.exists() else "", said


def ranks(hero, first):
    """Every power of a hero at 5, but the first."""
    at = SAVE + 0x78 * hero
    return f"20:{at + 4:X}=5 " + " ".join(f"20:{at + 0x14 + 11 * k:X}.b={first if k == 0 else 5}" for k in range(8 if hero >= 10 else 9))


@READY
class StoryTest(unittest.TestCase):
    # Where from, where to, what it grants. The state is one far from both.
    STAGES = [("e1l7", "e2l1", "first-response"), ("e2l6", "e3l1", "a-hive-of-trouble"), ("e3l5", "e4l1", "signal-intercepted"), ("e4l4", "e5l1", "a-chill-down-the-spine"),
              ("e5l4", "charsel", "war-on-mars"), ("e6l8", "e7l3", "aftershock-averted"), ("e6l7", "e6l8", "monkey-situation"), ("e7l3", "charsel", "clear-skies"),
              ("e8l5", "charsel", "judgment-day"), ("e9l5", "e10l1", "supreme-intellect"), ("e10l5", "charsel", "beyond-reality"), ("e3l4", "e3l5", "who-needs-explosives")]

    def stage(self, case):
        first, second, event = case
        got, rules, _, said = play(18, 3800, "3:3A5450=40", f"10:{first} 1500:{second}")
        self.assertEqual(re.findall(r"Level loaded (\w+)", said), [first, second])
        self.assertEqual([got, [r for r in rules if r != "caiu"]], [[event], [event]], case)

    def stages(self, cases):
        list(ThreadPoolExecutor(2).map(self.stage, cases))

    def test_stages_1(self):
        self.stages(self.STAGES[:6])

    def test_stages_2(self):
        self.stages(self.STAGES[6:])

    def test_loaded(self):  # the same stages, but with the mark of the game for a save that was loaded; the rule cannot tell
        self.assertEqual(play(18, 1900, "3:3A5450=40 1490:3F7EE8=1 1500:3F7EE8=1", "10:e1l7 1500:e2l1")[0], [])

    def last_chapter(self, steps):
        """The heroes are chosen with the buttons, as in the game, and the game itself marks the scene of the rescue."""
        chosen = " ".join(f"{i}:CROSS {i + 6}:" for i in range(500, 2300, 100))
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as saves:
            got, rules, _, said = play(5, 5600, steps, "10:e11l1 3000:e11l3", pad=chosen, extra=("--saves", saves))
        self.assertEqual(re.findall(r"Level loaded (\w+)", said), ["charsel", "e11l1", "e11l3"])
        self.assertEqual(sorted(got), sorted(r for r in rules if r != "caiu"))
        return sorted(got)

    def test_rescue(self):
        self.assertEqual(self.last_chapter(""), ["beyond-reality", "saving-the-last-son"])

    def test_no_rescue(self):  # without the scene it is only a jump
        self.assertEqual(self.last_chapter("2990:3A5458=0"), ["beyond-reality"])


@READY
class ChallengeTest(unittest.TestCase):
    # In the throne room: the scene that opens the fight, skipped, and later the one that follows it.
    FIGHT = f"7:3A5470='cs38 7:{TEXT:X}='cs39 7:{TEXT + 16:X}='cs40 20:119268({TEXT:X},1,0,800) 900:119268({TEXT + 16:X},1,0,800)"
    PAD = "300:START 310: 1200:START 1210:"

    def actor(self, state):
        with open(FRAMES / f"{state}/state.bin", "rb") as file:
            file.seek(8 + PLAYER + 0x6C - 0x100000)
            return struct.unpack("<I", file.read(4))[0]

    def test_final_fight(self):
        both = ["the-end-of-apokolips", "undefeated-league"]
        got, rules, _, _ = play(2, 1400, self.FIGHT, pad=self.PAD)
        self.assertEqual([sorted(got), sorted(rules)], [both, both])
        flag = self.actor(2) + 0x52  # one of them out for five frames
        got, rules, _, _ = play(2, 1400, f"{self.FIGHT} 500:{flag:X}.b=99 505:{flag:X}.b=19", pad=self.PAD)
        self.assertEqual([got, rules], [both[:1], ["caiu", *both[:1]]])
        got, rules, _, _ = play(2, 1400, f"{self.FIGHT} 30:4C0120.b=1", pad=self.PAD)  # with a cheat
        self.assertEqual([got, rules], [[], both[:1]])

    def test_cheats(self):
        """Nothing is granted with one on, nor after, until another stage or this one again; those that the save keeps, until the game closes."""
        on, off, buy = "20:1115D8(4C0120,9)", "40:110C88(4C0120,0)", "{}:1C0070(1,1)"
        cases = {"none": (buy.format(60), "", True), "on": (f"{on} {buy.format(60)}", "", False), "typed": (f"20:4C0120.b=10 {buy.format(60)}", "", False), "off": (f"{on} {off} {buy.format(60)}", "", False),
                 "next": (f"{on} {off} {buy.format(1500)}", "60:e1l3", True), "again": (f"{on} {off} 50:3F736C=0 {buy.format(60)}", "", True), "still on": (f"{on} {buy.format(1500)}", "60:e1l3", False),
                 **{f"kept {which}": (f"20:1115D8(4C0120,{which:X}) 30:4C0120.b=0 {buy.format(1500)}", "60:e1l3", False) for which in (4, 5, 7)}}
        with ThreadPoolExecutor(3) as pool:
            got = dict(zip(cases, pool.map(lambda case: play(18, 1510 if case[1] else 70, *case[:2])[0], cases.values())))
        self.assertEqual({name: "variant-cover" in events for name, events in got.items()}, {name: case[2] for name, case in cases.items()})

    def test_the_notice_covers_the_map(self):
        """The map in the lower part of the screen (mode 1 of the game) and no map (mode 2), with the same notice over it: the notice looks the same."""
        def notice(mode):
            with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
                got = play(18, 281, f"20:1C0070(1,1) 30:3FABA8={mode}", extra=("--picture", f"{tmp}/a", "--every", "280"))[0]
                self.assertEqual(got, ["variant-cover"])
                data = Path(f"{tmp}/a280.ppm").read_bytes()
            header = data.split(b"\n", 3)
            across = int(header[1].split()[0])
            return b"".join(header[3][3 * (y * across + 200):3 * (y * across + 440)] for y in range(356, 412))

        with ThreadPoolExecutor(2) as pool:
            with_map, without = pool.map(notice, (1, 2))
        self.assertLessEqual(max(abs(a - b) for a, b in zip(with_map, without)), 24)  # o mapa só transparece pelo fundo

    def test_scene_elsewhere(self):
        self.assertEqual(play(18, 1400, self.FIGHT, pad=self.PAD)[0], [])

    def test_doors_with_something_in_the_hands(self):
        # A container, taken by the function the game calls when a hero picks something up, and gone from the hands later. The rule forgets it then; the function does not.
        take = "2000:2B8770(11F46DC,11F3F40,7C9780)"
        for more, expected in (("", []), (" 2060:11F46E4=0", ["who-needs-explosives"])):
            got, rules, _, said = play(18, 4800, take + more, "10:e3l4 2300:e3l5")
            self.assertEqual(re.findall(r"Level loaded (\w+)", said), ["e3l4", "e3l5"])
            self.assertIn("na-mao", rules)
            self.assertEqual([got, [r for r in rules if r not in ("caiu", "na-mao")]], [[], expected])

    def test_two_lanterns(self):
        # Completing a stage. To the title, or the same stage again, is not completing: the rule sees only that the stage ended.
        for heroes, to, expected in (((5, 7), "e1l1b", ["in-brightest-day"]), ((5, 6), "e1l1b", []), ((8, 5), "intro", []), ((8, 5), "e1l1a", [])):
            got, _, _, _ = play(18, 60, f"20:{PLAYER:X}={heroes[0]} 20:{PLAYER + 0xB8:X}={heroes[1]}", f"30:{to}")
            self.assertEqual(got, expected)
        for mark in ("3F7EE8", "3F75C8"):  # from a save, or the episode restarted, by the marks of the game
            self.assertEqual(play(18, 60, f"20:{PLAYER:X}=5 20:{PLAYER + 0xB8:X}=7 30:{mark}=1", "30:e1l1b")[0], [], mark)


@READY
class HeroTest(unittest.TestCase):
    def test_powers(self):  # one after the other; the three Green Lanterns, which share one, apart
        for heroes in ([0, 1, 2, 3, 4, 5, 6, 9, 10, 11, 12], [7], [8]):
            steps = " ".join(f"{ranks(hero, 4)} {30 + 5 * i}:{PLAYER:X}={hero:X} {32 + 5 * i}:1AA820({PLAYER:X},0)" for i, hero in enumerate(heroes))
            self.assertEqual(list(play(18, 100, steps)[:2]), [[HEROES[hero] for hero in heroes]] * 2)

    def test_not_yet(self):  # from 3 to 4; and all at 5 without spending a point, as the cheat does
        self.assertEqual(play(18, 60, f"{ranks(0, 3)} 40:1AA820({PLAYER:X},0)")[:2], ([], []))
        self.assertEqual(play(18, 60, "40:1ABE00(0,5)")[:2], ([], []))

    def test_level(self):
        def gain(level):  # more experience than any level needs
            with open(FRAMES / "18/state.bin", "rb") as file:
                file.seek(8 + PLAYER + 0x6C - 0x100000)
                actor = struct.unpack("<I", file.read(4))[0]
            return play(18, 60, f"20:{SAVE + 3:X}.b={level:X} 20:{PLAYER + 4:X}.b={level:X} 20:{PLAYER + 5:X}.b={level:X} 40:1C47E0({actor:X},4B000000)")
        for level, expected in ((19, ["un-limited-potential"]), (18, []), (20, [])):
            self.assertEqual(list(gain(level)[:2]), [expected] * 2, level)

    def test_shop(self):
        hero, costume, all_ = "calling-for-backup", "variant-cover", "full-roster"
        got, rules, file, _ = play(18, 90, "20:3F786C=1 30:1C0070(5,1) 40:1C0070(1,1) 50:1C0070(5,1) 60:1C0070(12,1)")
        self.assertEqual([got, rules], [[hero, costume]] * 2)
        self.assertEqual(list(json.loads(file)["achievements"]), [hero, costume])
        for item in (1, 5):  # the last one
            others = " ".join(f"20:{SHOP + i:X}.b=1" for i in range(21) if i != item - 1)
            got, rules, _, _ = play(18, 60, f"{others} 25:3F786C=1 40:1C0070({item:X},1)")
            self.assertEqual([sorted(got), sorted(rules)], [sorted([costume if item == 1 else hero, all_])] * 2)
        self.assertEqual(play(18, 60, "20:3F786C=1 40:1C0070(5,0)")[:2], ([], []))

    def test_boosts(self):
        pause, room = "20:3F786C=1", TEXT + 0x40
        add = lambda frame, name, times=1: f"{frame}:{TEXT:X}='{name} " + " ".join([f"{frame + 1}:1715B0({TEXT:X})"] * times)  # noqa: E731
        got, rules, _, _ = play(18, 60, f"{pause} {add(22, 'boost_damage1', 3)} 30:{room:X}='11,11,11,12 40:338800(0,3EEA88,{room:X},0)")
        self.assertEqual([got, rules], [["heroic-alchemy"]] * 2)
        boosts = lambda hero, power, skip, quality: " ".join(f"20:{SAVE + 0x78 * hero + 0x15 + 11 * power + 2 * s:X}.b=2 20:{SAVE + 0x78 * hero + 0x16 + 11 * power + 2 * s:X}.b={quality}" for s in range(5) if s != skip)  # noqa: E731
        put = lambda quality: f"{pause} {add(22, f'boost_damage{quality}')} 30:{room:X}={0x100 * quality + 2:X} 40:1ABE48(0,3,2,{room:X})"  # noqa: E731
        for quality, expected in ((7, ["seven-times-stronger"]), (6, [])):
            self.assertEqual(list(play(18, 60, f"{boosts(0, 3, 2, 7)} {put(quality)}")[:2]), [expected] * 2)
        every = " ".join(boosts(0, power, 2 if power == 3 else -1, 1) for power in range(9))
        self.assertEqual(list(play(18, 60, f"{every} {put(1)}")[:2]), [["enhancement-specialist"]] * 2)
        self.assertEqual(list(play(18, 60, f"{every} 21:{SAVE + 0x16:X}.b=0 {put(1)}")[:2]), [[], []])


@READY
class FileTest(unittest.TestCase):
    BUY = "20:3F786C=1 30:1C0070(5,1) 40:1C0070(1,1)"

    def test_kept(self):
        old = {"calling-for-backup": "2026-01-02 03:04", "de-outra-versao": "2030-01-01 00:00"}
        got, _, file, _ = play(18, 60, self.BUY, kept=json.dumps({"achievements": old, "outra coisa": [1, "é"]}, ensure_ascii=False))
        self.assertEqual(got, ["variant-cover"])
        data = json.loads(file)
        self.assertRegex(data["achievements"].pop("variant-cover"), r"^\d{4}-\d\d-\d\d \d\d:\d\d$")
        self.assertEqual(data, {"achievements": old, "outra coisa": [1, "é"]})

    def test_the_names_of_before(self):
        """The file of a version that wrote the names in Portuguese."""
        old = {"calling-for-backup": "2026-01-02 03:04"}
        got, _, file, _ = play(18, 60, self.BUY, kept=json.dumps({"conquistas": old, "contagens": {"rabbit-season": 6}}))
        self.assertEqual(got, ["variant-cover"])
        data = json.loads(file)
        self.assertIn("variant-cover", data["achievements"])
        self.assertEqual([data["achievements"]["calling-for-backup"], data["counts"], len(data)], [old["calling-for-backup"], {"rabbit-season": 6}, 2])

    def test_broken(self):  # nothing granted: the file stays as it was. Something granted: the broken one is put aside
        for broken in ('{"achievements": {"calling-for-backup": "2026', "[]", '{"achievements": 3}'):
            self.assertEqual(play(18, 30, kept=broken)[2], broken)
            with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
                file = Path(tmp) / "c.json"
                file.write_text(broken, encoding="utf-8")
                self.assertEqual(play(18, 60, self.BUY, extra=("--achievements", str(file)))[0], ["calling-for-backup", "variant-cover"])
                self.assertEqual(list(json.loads(file.read_text(encoding="utf-8"))["achievements"]), ["calling-for-backup", "variant-cover"])
                self.assertEqual((Path(tmp) / "c.json.damaged").read_text(encoding="utf-8"), broken)


class Launcher(threading.Thread):
    """RecompLauncher as the game sees it: a named pipe with a line of JSON per message. `drop`: an event after which it goes away and comes back."""

    def __init__(self, answer="", drop=""):
        super().__init__(daemon=True)
        self.name_, self.answer, self.drop, self.connections = f"jlh-teste-{os.getpid()}-{id(self)}", answer, drop, []
        self.api = ctypes.WinDLL("kernel32", use_last_error=True)
        self.api.CreateNamedPipeW.restype = ctypes.c_void_p
        self.pipe = self.make()

    def make(self):
        return ctypes.c_void_p(self.api.CreateNamedPipeW(rf"\\.\pipe\{self.name_}", 3, 0, 2, 65536, 65536, 0, None))

    def run(self):
        while True:
            self.api.ConnectNamedPipe(self.pipe, None)
            messages, data, got, room = [], b"", ctypes.c_ulong(), ctypes.create_string_buffer(65536)
            self.connections.append(messages)
            if self.answer:
                self.api.WriteFile(self.pipe, self.answer.encode(), len(self.answer), ctypes.byref(got), None)
            gone = False
            while not gone and self.api.ReadFile(self.pipe, room, len(room), ctypes.byref(got), None) and got.value:
                data += room.raw[:got.value]
                *lines, data = data.split(b"\n")
                messages += map(json.loads, lines)
                gone = self.drop and any(m.get("name") == self.drop for m in messages)
            self.drop = "" if gone else self.drop
            self.api.DisconnectNamedPipe(self.pipe)
            self.api.CloseHandle(self.pipe)
            if gone:
                time.sleep(0.2)
            self.pipe = self.make()


@READY
class LauncherTest(unittest.TestCase):
    def launched(self, steps, kept="", frames=300, **options):
        launcher = Launcher(**options)
        launcher.start()
        result = play(18, frames, f"20:3F786C=1 {steps}", kept=kept, environment={"RL_SESSION": launcher.name_, "RL_RETRY_MS": "50"})
        time.sleep(0.3)
        return [[(m["t"], *([m["name"], bool(m.get("earlier"))] if "name" in m else [])) for m in messages] for messages in launcher.connections if messages], result

    def test_events(self):
        (said,), (got, _, _, _) = self.launched("60:1C0070(1,1) 90:1C0070(2,1) 120:4C0120.b=1", kept=kept_file(calling_for_backup="2026-01-02 03:04"))
        self.assertEqual(got, ["variant-cover"])
        self.assertEqual(said[0][0], "hello")
        self.assertEqual([m for m in said if m[0] == "event"], [("event", "calling-for-backup", True), ("event", "variant-cover", False)])
        self.assertEqual([m[0] for m in said].count("casual"), 1)

    def test_it_goes_away_and_comes_back(self):
        connections, (_, _, file, _) = self.launched("60:1C0070(1,1) 64:1C0070(5,1)", frames=900, drop="variant-cover")
        self.assertEqual(len(connections), 2)
        self.assertEqual([m[1] for messages in connections for m in messages if m[0] == "event"], ["variant-cover", "calling-for-backup"])
        self.assertEqual(connections[1][0][0], "hello")
        self.assertIn("calling-for-backup", json.loads(file)["achievements"])

    @unittest.skipUnless((ROOT / "local-data/extracted-run1").is_dir(), "sem o disco")
    def test_save_loaded(self):  # a new game, which saves by itself; then the same, loaded from the first screen
        start = "200:CROSS 206: 380:CROSS 386: "
        new, load = start + " ".join(f"{i}:CROSS {i + 6}:" for i in range(520, 1900, 60)), start + "460:DOWN 466: " + " ".join(f"{i}:CROSS {i + 6}:" for i in range(520, 900, 120))
        said = []
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
            for pad, frames in ((new, 2100), (load, 1500)):
                launcher = Launcher()
                launcher.start()
                done = subprocess.run([str(GAME), "-", "--saves", tmp, "--frames", str(frames), "--achievements", f"{tmp}/achievements.json", "--pad", pad], cwd=ROOT, capture_output=True, text=True,
                                      errors="replace", timeout=100, env={**os.environ, "RL_SESSION": launcher.name_})
                self.assertEqual(done.returncode, 0, done.stderr[-500:])
                self.assertEqual(re.findall(r"Level loaded (\w+)", done.stdout + done.stderr), ["intro", "e1l1a"])
                time.sleep(0.3)
                said.append([m["t"] for m in launcher.connections[0]])
        self.assertEqual(said, [["hello"], ["hello", "save_loaded"]])

    def test_nobody_there(self):  # as with a launcher that closed: the file keeps it, and the next time it goes as an earlier one
        _, _, file, _ = play(18, 60, "20:3F786C=1 40:1C0070(1,1)", environment={"RL_SESSION": "jlh-teste-ninguem"})
        self.assertIn("variant-cover", json.loads(file)["achievements"])


@READY
class PictureTest(unittest.TestCase):
    GREEN, BLUE = (38, 185, 111), (40, 120, 255)

    def picture(self, frame, near, box, **options):
        """How many points of a color there are in a part of a picture (640 x 448)."""
        import numpy as np
        from PIL import Image
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
            play(18, frame + 1, extra=("--every", str(frame), "--picture", f"{tmp}/", *options.pop("extra", ())), **options)
            image = np.asarray(Image.open(f"{tmp}/{frame}.ppm").convert("RGB")).astype(int)
        image = image.repeat(448 // image.shape[0], axis=0)
        left, top, right, bottom = box
        return int((abs(image[top:bottom, left:right] - near).max(axis=2) < 40).sum())

    def test_notice(self):
        steps, box = "20:3F786C=1 30:1C0070(5,1) 31:3F786C=0", (160, 350, 480, 420)
        self.assertGreater(self.picture(100, self.GREEN, box, steps=steps), 1000)
        self.assertLess(self.picture(100, self.GREEN, box), 50)
        self.assertLess(self.picture(400, self.GREEN, box, steps=steps), 50)  # five seconds later it is gone
        launcher = Launcher(answer='{"t":"quiet"}\n')  # the launcher shows its own
        launcher.start()
        self.assertLess(self.picture(100, self.GREEN, box, steps=steps, environment={"RL_SESSION": launcher.name_}), 50)

    def test_page(self):
        def pad(steps):
            time, out = 47, ["3:START 7:"]
            for step in steps.split():
                if step.isdigit():
                    time += int(step)
                else:
                    out.append(f"{time}:{step} {time + 4}:")
                    time += 14
            return {"frame": time, "pad": " ".join(out)}
        page = "DOWN DOWN DOWN CROSS 40 DOWN DOWN DOWN DOWN CROSS "
        icon = (180, 255, 240, 325)
        first = kept_file(first_response="2026-11-05 20:10")
        blue = {name: self.picture(near=self.BLUE, box=icon, kept=kept, **pad(steps)) for name, steps, kept in (("mine", page + "14", first), ("locked", page + "14", ""), ("next", page + "DOWN 14", first))}
        self.assertGreater(blue["mine"], 1000)
        self.assertEqual([blue["locked"], blue["next"]], [0, 0])
        self.assertEqual(self.picture(near=self.BLUE, box=icon, kept=first, **pad(page + "TRIANGLE 14")), 0)  # back


class ListTest(unittest.TestCase):
    def test_generated(self):
        for path, content in achievements.outputs(LIST).items():
            self.assertEqual(path.read_text(encoding="utf-8"), content, f"{path.name}: rode python tools/achievements.py")

    def test_every_one_is_granted_somewhere(self):
        code = (ROOT / "port/app/achievement_hooks.cpp").read_text(encoding="utf-8")
        events = [a["event"] for a in LIST]
        self.assertEqual(len(events), len(set(events)))
        self.assertEqual(sorted(events), sorted(set(re.findall(r'"([a-z]+(?:-[a-z]+)+)"', code))))

    def test_what_the_site_takes(self):
        for entry in json.loads(achievements.SITE.read_text(encoding="utf-8"))["achievements"]:
            self.assertIn(entry["points"], (5, 10, 25, 50))
            self.assertNotIn("rule", entry)


if __name__ == "__main__":
    unittest.main()
