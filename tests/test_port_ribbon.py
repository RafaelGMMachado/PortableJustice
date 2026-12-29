"""port/app/ribbon.hpp: in a wider picture a trail keeps its width and stays perpendicular to its path."""
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

MAIN = r"""
#include <cstdio>
#include <vector>
#include "ribbon.hpp"
int fail(const char* what, int n) { return std::printf("%s %d\n", what, n), 1; }
int main() {
    for (const float across : {1.0f, 0.75f, 0.5625f}) {
        const int points = 72;
        // A register loop that is not a trail, then the pairs the VU1 program would send: UV, XYZF2, UV, XYZF2.
        std::vector<uint32_t> words(4 * (1 + 4 + 1 + 4 * points), 0x49008123);
        const uint64_t first[2] = {uint64_t{4} << 60 | 1, 0xEEEE}, second[2] = {uint64_t{4} << 60 | 0x8000 | points, 0x4343};
        std::memcpy(&words[0], first, 16), std::memcpy(&words[20], second, 16);
        for (int i = 0; i < points; ++i) {
            const double angle = i * 5 * 3.14159265358979 / 180, wide = 6 + i % 7, x = across * std::cos(angle), y = std::sin(angle), size = std::hypot(x, y);
            const float middle[2] = {526336.0f + 300 - i, 526336.0f - 90 + i}, open[2] = {float(2 * wide * y / size), float(-wide * x / size)};
            for (int k = 0; k < 2; ++k) {
                const float a = middle[k] + open[k], b = middle[k] - open[k];
                std::memcpy(&words[24 + 16 * i + 4 + k], &a, 4), std::memcpy(&words[24 + 16 * i + 12 + k], &b, 4);
            }
        }
        const std::vector<uint32_t> before = words;
        jlh::app::widenRibbon(reinterpret_cast<uint8_t*>(words.data()), static_cast<int>(words.size() / 4), across);
        for (size_t i = 0; i < words.size(); ++i) {
            const bool corner = i >= 24 && (i - 24) % 8 >= 4 && (i - 24) % 8 < 6;
            const int change = static_cast<int32_t>(words[i] - before[i]);
            if ((!corner && change) || (across == 1 && std::abs(change) > 1)) return fail("changed something else at", static_cast<int>(i));
        }
        for (int i = 0; i < points; ++i) {
            const double angle = i * 5 * 3.14159265358979 / 180, wide = 6 + i % 7;
            float a[2], b[2], c[2], d[2];
            std::memcpy(a, &words[24 + 16 * i + 4], 8), std::memcpy(b, &words[24 + 16 * i + 12], 8);
            std::memcpy(c, &before[24 + 16 * i + 4], 8), std::memcpy(d, &before[24 + 16 * i + 12], 8);
            const double x = (a[0] - b[0]) / 2 / (2 * across), y = (a[1] - b[1]) / 2;  // in square pixels of the screen
            if (std::abs(std::hypot(x, y) - wide) > 0.15) return fail("wrong width at", i);
            if (std::abs(x * std::cos(angle) + y * std::sin(angle)) > 0.15) return fail("not perpendicular at", i);
            if (x * std::sin(angle) - y * std::cos(angle) < 0) return fail("sides swapped at", i);
            if (std::abs(a[0] + b[0] - c[0] - d[0]) > 0.13 || std::abs(a[1] + b[1] - c[1] - d[1]) > 0.13) return fail("moved at", i);
        }
    }
    return 0;
}
"""


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class RibbonTest(unittest.TestCase):
    def test_width_and_direction(self):
        with tempfile.TemporaryDirectory() as tmp:
            main, exe = Path(tmp) / "main.cpp", Path(tmp) / "t.exe"
            main.write_text(MAIN, encoding="utf-8")
            subprocess.run([build_port.compiler(), "c++", "-target", "x86-windows-gnu", "-O1", "-w", "-msse2", "-mfpmath=sse", "-std=c++20",
                            "-I", str(ROOT / "port/app"), str(main), "-o", str(exe)], check=True)
            result = subprocess.run([str(exe)], capture_output=True, text=True, encoding="utf-8")
        self.assertEqual((result.returncode, result.stdout), (0, ""))


if __name__ == "__main__":
    unittest.main()
