"""The achievements won by fighting, in the whole game: the real powers, with the buttons, on enemies of the stage put around the hero; and those of a single stage."""
import json
import math
import os
import re
import struct
import sys
import tempfile
import unittest
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from functools import lru_cache
from pathlib import Path
from unittest import mock

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/game_image"), str(ROOT / "tests")]
from test_port_achievements import FRAMES, GAME, PLAYER, READY, TEXT, play  # noqa: E402

FIGHTS = ROOT / "local-data/build/fights"  # the stages the other tests do not use, made from the savestates below
SAVESTATES = Path(os.environ.get("JLH_SAVESTATES") or ROOT / "local-data/savestates")  # a folder with the .p2s files, looked for inside it too
STAGES = {"e2l2": "0008_e2l2_s08", "e3l5": "0026_e3l5_s02", "e4l2": "0032_e4l2", "e5l4": "0046_e5l4"}
BASE, DEAD, CHEAT, CLOCK = 0x100000, 0x800000, 0x4C0120, 0x3F736C
COUNTS = {"out-of-this-world-punch": 10, "true-form": 10, "lasso-of-truth": 5, "rabbit-season": 25}


def f32(value):
    return struct.pack("<f", value)[::-1].hex().upper()


class Memory:
    def __init__(self, path, skip=8):
        with open(path, "rb") as file:
            file.seek(skip)
            self.data = file.read(0x1F00000)

    def get(self, address, form="<I"):
        return struct.unpack_from(form, self.data, address - BASE)[0]

    def text(self, address):
        return self.data[address - BASE:address - BASE + 32].split(b"\0")[0].decode("latin1") if BASE <= address < 0x2000000 else ""

    def actors(self, kind="Ai_"):
        """Address and kind of the living."""
        found = []
        for actor in range(0xE00000, 0x1FFE000, 0x40):
            if 0x3B0000 < self.get(actor) < 0x3F0000 and not self.get(actor + 0x50) & DEAD:
                name = self.text(self.get(actor + 0x2C))
                if name.startswith(kind) and self.get(actor + 0x50, "<Q") >> 45 == 0:
                    found.append((actor, name))
        return found

    def enemies(self, kind="Ai_"):
        return [a for a in self.actors(kind) if self.get(a[0] + 0x50, "<Q") >> 36 & 1]

    def hero(self, slot):
        return self.get(PLAYER + 0xB8 * slot + 0x6C)


@lru_cache(None)
def stage(name):
    """A stage by its number among the states of the game, or by its name."""
    if isinstance(name, int):
        return FRAMES / f"{name}/state.bin"
    path = FIGHTS / f"{name}.bin"
    if not path.exists():
        import compare
        import frames
        found = next(SAVESTATES.rglob(f"{STAGES[name]}*.p2s"), None)
        if not found:
            raise unittest.SkipTest(f"sem o savestate {STAGES[name]}")
        FIGHTS.mkdir(parents=True, exist_ok=True)
        with mock.patch.object(compare, "states", lambda: [found]):
            frames.write_state(0, path)
    return path


@lru_cache(None)
def memory(name):
    return Memory(stage(name))


def hit(frame, who, by, amount):
    return f"{frame}:163408({f32(amount)},{f32(amount)},{who:X},{by:X},0,0,0,0,0)"


def together(run, cases):
    with ThreadPoolExecutor(3) as pool:
        return list(pool.map(lambda case: run(**case), cases))


@READY
class PowerTest(unittest.TestCase):
    """`weak`: the frame in which the enemies are left with little life, so that the power, and not the other hero, defeats them."""
    PUNCH = dict(state=15, button="CIRCLE", switch=True, weak=101)
    WHIRL = dict(state=9, button="R1", switch=True, hold=90, weak=75)
    GRIND = dict(state=14, button="TRIANGLE", slot=1, near=14, hold=220, weak=70, frames=420, distance=60, angle=60)
    FIRE = dict(state=0, button="CROSS", slot=1)
    RABBITS = dict(state=0, button="CIRCLE", slot=1, near=10, hold=60, weak=100, life=9000, frames=420, repeat=2, step=150)
    LASSO = dict(state=0, button="SQUARE", switch=True, frames=420)
    SHAPE = dict(state=12, button="TRIANGLE", slot=1, switch=True, near=4, weak=130, frames=400, hold=10, more=" ".join(f"{i}:CROSS {i + 5}:" for i in range(125, 380, 14)))
    HEAT = dict(state=15, button="CROSS", switch=True, hold=120, weak=100, angle=90, distance=60)
    ICE = dict(state="e4l2", button="CROSS", slot=1, kind="Ai_Ice", weak=70)

    def fight(self, state, button, near=6, slot=0, switch=False, kind="Ai_", life=1, weak=62, frames=300, distance=45, angle=None, hold=40, repeat=1, more="", step=70, counts=None, cheat=False, later=99, name=""):
        world = memory(state)
        x, y, z = (world.get(world.hero(slot) + 0x38 + 4 * i, "<f") for i in range(3))
        steps = [f"2:1ABE00({hero:X},5)" for hero in range(13)] + [f"{i}:{PLAYER + 0xB8 * k + 0x18:X}={f32(900)}" for i in range(40, 60 + repeat * step, 10) for k in (0, 1)]
        enemies = world.enemies(kind)[:near]
        for i, (enemy, _) in enumerate(enemies):
            turn = 2 * math.pi * i / len(enemies) if angle is None else math.radians(angle)
            steps += [f"{frame}:{enemy + 0x38 + 4 * k:X}={f32(v)}" for frame in (40, 56) for k, v in enumerate((x + distance * math.cos(turn), y + distance * math.sin(turn), z + 2))]
            low = weak + step * (i >= later)  # these only for the second use
            steps += [f"{frame}:{enemy + 0x444:X}={f32(9000)}" for frame in range(38, low, 2)] + [f"{low}:{enemy + 0x444:X}={f32(life)}"]
        if name:  # as if they were of another kind
            steps += [f"57:{TEXT:X}='{name}", *(f"58:{enemy + 0x2C:X}={TEXT:X}" for enemy, _ in enemies)]
        if cheat:
            steps.append(f"30:{CHEAT:X}.b=1")
        pad = ("10:UP 14: " if switch else "") + " ".join(f"{54 + i * step}:L1 {60 + i * step}:L1,{button} {60 + i * step + hold}:" for i in range(repeat)) + " " + more
        got, _, file, said = play(stage(state), frames, " ".join(steps), pad=pad, kept=json.dumps({"conquistas": {}, "contagens": counts or {}}))
        return sorted(got), json.loads(file)["contagens"], Counter(re.findall(r"^derrota: (.*)", said, re.M))

    def test_that_add_up(self):
        """One short of the target grants it; from zero, the file has as many as there were."""
        for case, event, power in ((self.PUNCH, "out-of-this-world-punch", "soco"), (self.RABBITS, "rabbit-season", ""), (self.LASSO, "lasso-of-truth", ""), (self.SHAPE, "true-form", "")):
            with self.subTest(event):
                (first, counts, dead), (last, kept, _) = together(self.fight, [case, {**case, "counts": {event: COUNTS[event] - 1}}])
                self.assertIn(event, last)
                self.assertEqual(kept, {event: COUNTS[event]})
                self.assertNotIn(event, first)
                self.assertEqual(list(counts), [event])
                self.assertGreater(counts[event], 0)
                if power:
                    self.assertEqual(counts[event], sum(n for name, n in dead.items() if name.endswith(power)))

    def test_at_once(self):
        cases = ((self.WHIRL, "human-tornado", "redemoinho", 5), (self.GRIND, "clean-cut", "serras", 5), (self.FIRE, "fire-against-fire", "Ai_BDroidFlame fogo", 1), (self.ICE, "melting-point", "fogo", 1))
        for (got, _, dead), (_, event, power, least) in zip(together(self.fight, [case[0] for case in cases]), cases):
            self.assertEqual(got, [event], dead)
            self.assertGreaterEqual(sum(n for name, n in dead.items() if name.endswith(power)), least)

    def test_heat_vision(self):  # Superman, on Fire Bots
        (got, _, dead), (other, _, _), (ice, _, _) = together(self.fight, [{**self.HEAT, "name": "Ai_BDroidFlame"}, self.HEAT, {**self.HEAT, "name": "Ai_Icebot"}])
        self.assertEqual([got, other, ice, list(dead)], [["fire-against-fire"], [], [], ["Ai_BDroidFlame calor"]])

    def test_too_few(self):  # four at a time
        for got, _, dead in together(self.fight, [{**self.WHIRL, "near": 5}, {**self.GRIND, "near": 7}]):
            self.assertEqual([got, sum(n for name, n in dead.items() if name.endswith(("redemoinho", "serras")))], [[], 4])

    def test_two_whirlwinds(self):  # each lasts some seven seconds; more than five in all, but not in one of them
        (got, _, dead), = together(self.fight, [{**self.WHIRL, "near": 10, "later": 5, "repeat": 2, "step": 560, "frames": 860}])
        self.assertEqual(got, [])
        self.assertGreaterEqual(sum(n for name, n in dead.items() if name.endswith("redemoinho")), 5)

    def test_other_powers(self):  # they defeat enemies, but not in the way asked
        ready = {event: count - 1 for event, count in COUNTS.items()}
        cases = [{**self.PUNCH, "button": "TRIANGLE"}, {**self.WHIRL, "button": "CROSS"}, {**self.LASSO, "button": "R1"}, {**self.FIRE, "button": "SQUARE"}, {**self.ICE, "button": "SQUARE"}]
        results = together(self.fight, [{**case, "counts": ready} for case in cases])
        self.assertTrue(any(dead for _, _, dead in results))
        for got, counts, dead in results:
            self.assertEqual([got, counts], [[], ready], dead)

    def test_cheating(self):
        ready = {event: count - 1 for event, count in COUNTS.items()}
        for got, counts, _ in together(self.fight, [{**case, "counts": ready, "cheat": True} for case in (self.PUNCH, self.WHIRL, self.GRIND, self.FIRE, self.RABBITS, self.LASSO, self.SHAPE, self.ICE)]):
            self.assertEqual([got, counts], [[], ready])

    def test_five_rabbits_in_the_same_stage(self):
        enemies = [a for a, _ in memory(0).enemies()]
        turn = lambda frame, who: " ".join(f"{frame}:1E70D0({a:X},0,200,{f32(1)})" for a in who)  # noqa: E731
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
            play(stage(0), 300, turn(20, enemies[:3]), "40:e4l1", extra=("--dump", f"{tmp}/ram.bin"))
            after = [a for a, _ in Memory(f"{tmp}/ram.bin", 0).enemies()]
        (one, _, first, _), (two, _, second, said) = together(play, [dict(state=stage(0), frames=60, steps=turn(20, enemies[:6])), dict(state=stage(0), frames=320, steps=f"{turn(20, enemies[:3])} {turn(301, after[:3])}", levels="40:e4l1")])
        self.assertEqual([one, json.loads(first)["contagens"]], [["pest-control"], {"rabbit-season": 6}])
        self.assertEqual(re.findall(r"Level loaded (\w+)", said), ["e4l1"])
        self.assertEqual([two, json.loads(second)["contagens"]], [[], {"rabbit-season": 6}])


@READY
class StageTest(unittest.TestCase):
    def panels(self, name):
        """The panels with a code of buttons."""
        world = memory(name)
        return [a for a in range(0x480000, 0x1FFE000, 4) if world.data[a - BASE:a - BASE + 4] == b"\x38\xD2\x3B\x00"]

    def run_all(self, name, cases):
        """Each case: the steps, the change of stage, what it grants."""
        results = together(play, [dict(state=stage(name), frames=900 if levels else 200, steps=steps, levels=levels) for steps, levels, _ in cases])
        self.assertEqual([got for got, _, _, _ in results], [expected for _, _, expected in cases])
        return [said for _, _, _, said in results]

    def test_civilians_of_the_park(self):  # a drone takes control of one with a shot, and a hero frees it with a blow
        world = memory("e2l2")
        (one, two, *_), drone, hero = [a for a, _ in world.actors("Ai_Civ")], world.enemies("Ai_QBDrone")[0][0], world.hero(0)
        freed = f"{hit(60, one, drone, 1)} {hit(120, one, hero, 1)}"
        self.run_all("e2l2", [(freed, "240:e2l3", ["snap-out-of-it"]), ("", "240:e2l3", []), (f"{freed} {hit(62, two, drone, 1)}", "240:e2l3", []), (f"{freed} {hit(62, two, drone, 99999)}", "240:e2l3", []), (freed, "240:e2l1", []),
                              (f"{freed} 230:3F7EE8=1", "240:e2l3", [])])

    def test_the_key(self):
        key, hero, panels = memory("e3l5").enemies("Ai_Boss_Key")[0][0], memory("e3l5").hero(0), self.panels("e3l5")
        self.assertEqual(len(panels), 2)
        beaten = " ".join(hit(60 + 8 * i, key, hero, 9000) for i in range(6))
        self.run_all("e3l5", [(beaten, "", ["key-priority"]), *((f"40:273820({panel:X},1) {beaten}", "", []) for panel in panels), (f"40:273820({panels[0]:X},0) {beaten}", "", ["key-priority"]),
                              (f"40:{CHEAT:X}.b=1 {beaten}", "", [])])

    def test_the_reactor(self):
        leader, hero, panels = memory("e5l4").enemies("Ai_Boss_WMLeader")[0][0], memory("e5l4").hero(0), self.panels("e5l4")
        self.assertEqual(len(panels), 4)
        beaten = " ".join(hit(20 + 4 * i, leader, hero, 90000) for i in range(6))
        self.run_all("e5l4", [*((f"40:273820({panel:X},1)", "", ["fusion-ignition"]) for panel in panels), (f"40:273820({panels[0]:X},0)", "", []), (f"{beaten} 60:273820({panels[0]:X},1)", "", [])])

    def test_another_dimension(self):  # the last enemy down, the stage ends by itself
        world = memory(5)
        beast, hero = world.enemies("Ai_XSpider")[0][0], world.hero(0)
        self.assertEqual({world.get(PLAYER), world.get(PLAYER + 0xB8)}, {5, 1})
        beaten = " ".join(hit(20 + 60 * i, beast, hero, 99999) for i in range(4))
        cases = [(1, "", True), (5400 - 900, "", True), (5400, "", False), (1, f"6:{PLAYER:X}=3", False), (1, f"6:{CHEAT:X}.b=1", False)]
        for (got, _, _, said), (_, more, expected) in zip(together(play, [dict(state=stage(5), frames=1300, steps=f"5:{CLOCK:X}={clock:X} {more} {beaten}") for clock, more, _ in cases]), cases):
            self.assertEqual(re.findall(r"Level loaded (\w+)", said), ["charsel"])
            self.assertEqual(sorted(got), sorted(["beyond-reality"] * (f"{CHEAT:X}" not in more) + ["green-rush"] * expected))

    def test_the_clock_starts_with_the_stage(self):  # the save of this state has the story finished, which would free the pair: not here
        name = f"12:{TEXT:X}='cs34a 12:{TEXT + 16:X}='e11l1"
        got, _, _, said = play(stage(5), 440, f"5:6D05EA.b=0 5:{CLOCK:X}=5000 {name} 400:119268({TEXT:X},1,{TEXT + 16:X},800)", "10:e10l5")
        self.assertEqual([got, re.findall(r"Level loaded (\w+)", said)], [["green-rush"], ["e10l5"]])


if __name__ == "__main__":
    unittest.main()
