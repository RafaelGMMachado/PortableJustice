"""port/app/pace.hpp: the game keeps its speed however many pictures are drawn. And the whole game: the same steps in fewer pictures lead to the same
place."""
import os
import re
import struct
import subprocess
import sys
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

GAME = Path(os.environ.get("JLH_GAME", ROOT / "local-data/build/game-app/game.exe"))
STATES = ROOT / "local-data/build/game-app/frames"
RAM = 0x100000

MAIN = r"""
#include <cstdio>
#include <cstdlib>
#include "pace.hpp"
// Each picture takes `cost` microseconds of a clock of 10 MHz, for ten seconds: steps, pictures, the most steps of one picture.
int main(int argc, char** argv) {
    const long long cost = std::atoll(argv[1]) * 10, stall = std::atoll(argv[2]) * 10;
    long long now = 123456789, steps = 0, pictures = 0, most = 0, first = now;
    jlh::app::Pace pace(10000000, now);
    for (int step = 1; now - first < 100000000; ++pictures) {
        now += cost + (pictures == 20 ? stall : 0);
        steps += step;
        step = pace.next(now);
        if (step > most) most = step;
        if (now < pace.due()) now = pace.due();
    }
    std::printf("%lld %lld %lld\n", steps, pictures, most);
}
"""


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class PaceTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        source = Path(cls.folder.name) / "main.cpp"
        source.write_text(MAIN, encoding="utf-8")
        cls.program = source.with_suffix(".exe")
        subprocess.run([build_port.compiler(), "c++", "-std=c++20", "-O1", "-I", str(ROOT / "port/app"), str(source), "-o", str(cls.program)], check=True)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def run_for_ten_seconds(self, cost, stall=0):
        return tuple(map(int, subprocess.run([str(self.program), str(cost), str(stall)], capture_output=True, text=True, check=True).stdout.split()))

    def test_fast_enough(self):
        for cost in (100, 9000, 16600):
            steps, pictures, most = self.run_for_ten_seconds(cost)
            self.assertAlmostEqual(steps, 599.4, delta=2)
            self.assertEqual((pictures, most), (steps, 1))  # no picture is ever left out

    def test_slow_computer_keeps_the_speed(self):
        for cost in (17000, 25000, 33000, 50000, 65000):
            steps, pictures, most = self.run_for_ten_seconds(cost)
            self.assertAlmostEqual(steps, 599.4, delta=5, msg=cost)
            self.assertAlmostEqual(pictures, 10_000_000 / cost, delta=2)
            self.assertLessEqual(most, 4)

    def test_too_slow(self):
        steps, pictures, most = self.run_for_ten_seconds(100000)
        self.assertEqual(most, 4)
        self.assertAlmostEqual(steps, 4 * pictures, delta=6)

    def test_a_stall_is_not_made_up_for(self):
        steps, _, most = self.run_for_ten_seconds(10000, 2_000_000)
        self.assertAlmostEqual(steps, 599.4 * 8 / 10, delta=3)
        self.assertEqual(most, 1)


@unittest.skipUnless(GAME.exists() and (STATES / "9/state.bin").exists(), "sem o jogo construído ou sem os estados")
class StepsTest(unittest.TestCase):
    def test_same_place_with_fewer_pictures(self):
        def play(case):
            state, steps = case
            with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as folder:
                dump = Path(folder) / "ram"
                result = subprocess.run([str(GAME), str(STATES / f"{state}/state.bin"), "--frames", str(120 // steps), "--steps", str(steps), "--pad", "0:LSTICK_RIGHT",
                                         "--dump", str(dump)], capture_output=True, text=True, errors="replace", timeout=60)
                self.assertEqual(result.returncode, 0, result.stderr[-500:])
                memory = dump.read_bytes()
            taken = int(re.search(r"(\d+) passos", result.stdout)[1])
            clock, camera = memory[0x3F736C - RAM:][:4], struct.unpack_from("<3f", memory, 0x6BC900 - RAM)
            return taken, clock, camera

        cases = [(state, steps) for state in (1, 5, 9) for steps in (1, 2, 4)]
        with ThreadPoolExecutor(3) as pool:
            results = dict(zip(cases, pool.map(play, cases)))
        for state in (1, 5, 9):
            self.assertEqual(results[state, 1][0], 120)
            self.assertEqual(results[state, 2], results[state, 1])
            self.assertEqual(results[state, 4], results[state, 1])


if __name__ == "__main__":
    unittest.main()
