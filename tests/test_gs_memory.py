"""The fast paths of port/graphics/gs_memory.cpp give the same answer as going pixel by pixel."""
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

MAIN = r"""
#include "gs_memory.hpp"
#include <algorithm>
#include <cstdio>
#include <random>
using namespace jlh::gs;
int main() {
    std::mt19937 random(7);
    const auto below = [&](int n) { return static_cast<int>(random() % n); };
    const uint32_t formats[] = {PSMCT32, PSMCT24, PSMCT16, PSMCT16S, PSMT8, PSMT4, PSMZ32, PSMZ24, PSMZ16, PSMZ16S};
    static Memory memory;
    int answers[2] = {}, outside = 0;
    for (int round = 0; round < 6000; ++round) {
        const uint32_t psm = formats[round % 10], bp = below(16384), bw = 2 * (1 + below(8));
        const unsigned width = psmTransferBits(psm);
        const uint32_t whole = width == 32 ? ~0u : (1u << width) - 1;
        const int x0 = below(200), y0 = below(200), x1 = x0 + 1 + below(90), y1 = y0 + 1 + below(90);
        std::fill_n(memory.data(), kVramSize, uint8_t{0});
        for (int y = y0; y < y1; ++y)
            for (int x = x0; x < x1; ++x) memory.write(psm, bp, bw, x, y, whole);
        // Some pixels miss a single bit, and only some blocks count.
        for (int hole = below(3); hole > 0; --hole)
            memory.write(psm, bp, bw, x0 + below(x1 - x0), y0 + below(y1 - y0), whole ^ 1u << below(width));
        BlockSet among;
        const int share = 1 + below(4);
        for (size_t block = 0; block < among.size(); ++block) among[block] = below(4) < share;
        const uint32_t perBlock = 2048 / (width == 24 ? 32 : width);
        bool expected = true;
        for (int y = y0; y < y1; ++y)
            for (int x = x0; x < x1; ++x) {
                if (memory.read(psm, bp, bw, x, y) == whole) continue;
                if (among[Memory::address(psm, bp, bw, x, y) / perBlock]) expected = false;
                else ++outside;
            }
        ++answers[expected];
        if (memory.full(psm, bp, bw, x0, y0, x1, y1, among) != expected) return std::printf("round %d\n", round), 1;
    }
    return answers[0] > 500 && answers[1] > 500 && outside > 500 ? 0 : 2;
}
"""

BLOCKS = r"""
#include "gs_memory.hpp"
#include <cstdio>
#include <cstring>
#include <random>
using namespace jlh::gs;
int main() {
    std::mt19937 random(11);
    const auto below = [&](int n) { return static_cast<int>(random() % n); };
    const uint32_t formats[] = {PSMCT32, PSMCT24, PSMCT16, PSMCT16S, PSMT8, PSMT4, PSMZ32, PSMZ24, PSMZ16, PSMZ16S};
    static Memory a, b;
    std::vector<uint8_t> in(2048 * 16 * 4);
    for (int round = 0; round < 600; ++round) {
        for (uint8_t& byte : in) byte = static_cast<uint8_t>(random());
        const bool nibbles = round % 3;
        const uint32_t bp = below(16384), bw = 1 + below(16), x = 32 * below(20), y = 16 * below(40), count = 32 * (1 + below(12)), rows = nibbles ? 16 : 8;
        nibbles ? a.writeBlocks4(bp, bw, x, y, count, in.data()) : a.writeBlocks32(bp, bw, x, y, count, in.data());
        // In the order of the blocks: narrow buffers write twice on the same place.
        const uint32_t side = nibbles ? 32 : 8;
        for (uint32_t left = 0; left < count; left += side)
            for (uint32_t j = 0; j < rows; ++j)
                for (uint32_t i = left; i < left + side; ++i) {
                    const uint32_t at = j * count + i;
                    uint32_t value = in[at / 2] >> at % 2 * 4 & 15;
                    if (!nibbles) std::memcpy(&value, &in[at * 4], 4);
                    b.write(nibbles ? PSMT4 : PSMCT32, bp, bw, x + i, y + j, value);
                }
        if (std::memcmp(a.data(), b.data(), kVramSize)) return std::printf("blocks, round %d\n", round), 1;
    }
    int shared[2] = {}, inside[2] = {};
    for (int round = 0; round < 4000; ++round) {
        BlockSet sets[2];
        PageSet pages[2];
        const uint32_t around = below(16384);
        for (int i = 0; i < 2; ++i) {
            const uint32_t psm = formats[below(10)], bp = (around + below(200)) & 16383, bw = 2 * (1 + below(4)), width = psmTransferBits(psm);
            const int x0 = below(200), y0 = below(200), x1 = x0 + 1 + below(i ? 300 : 60), y1 = y0 + 1 + below(i ? 300 : 60);
            sets[i] = Memory::blocks(psm, bp, bw, x0, y0, x1, y1), pages[i] = Memory::pages(psm, bp, bw, x0, y0, x1, y1);
            BlockSet expected;
            for (int y = y0; y < y1; ++y)
                for (int x = x0; x < x1; ++x) expected.set(Memory::address(psm, bp, bw, x, y) / (2048 / (width == 24 ? 32 : width)));
            if (sets[i] != expected) return std::printf("which blocks, round %d\n", round), 1;
        }
        const bool share = (sets[0] & sets[1]).any(), in0 = (sets[0] & ~sets[1]).none();
        ++shared[share], ++inside[in0];
        if (shareBlock(sets[0], sets[1], pages[0] & pages[1]) != share || allInside(sets[0], sets[1], pages[0]) != in0) return std::printf("sets, round %d\n", round), 1;
        if (round % 40) continue;
        std::memset(a.data(), 0, kVramSize);
        a.fillBlocks(sets[1], pages[1]);
        for (uint32_t i = 0; i < kVramSize; ++i)
            if (a.data()[i] != (sets[1][i / 256] ? 0xFF : 0)) return std::printf("fill, round %d\n", round), 1;
    }
    return shared[0] > 200 && shared[1] > 200 && inside[0] > 200 && inside[1] > 20 ? 0 : (std::printf("%d %d %d %d\n", shared[0], shared[1], inside[0], inside[1]), 2);
}
"""


DECODE = r"""
#include "gs_memory.hpp"
#include <cstdio>
#include <random>
using namespace jlh::gs;
int main() {
    std::mt19937 random(5);
    const auto below = [&](int n) { return static_cast<int>(random() % n); };
    static Memory memory;
    for (uint32_t i = 0; i < kVramSize; ++i) memory.data()[i] = static_cast<uint8_t>(random() >> 9);
    uint32_t palette[256];
    for (uint32_t& color : palette) color = random();
    for (int round = 0; round < 3000; ++round) {
        const uint32_t psm = round % 2 ? PSMT8 : PSMT4, bp = below(16384), bw = 1 + below(16);
        const int x0 = below(200), y0 = below(200), x1 = x0 + 1 + below(150), y1 = y0 + 1 + below(150), width = x1 - x0;
        std::vector<uint8_t> blocks(Memory::blockCount(psm, x0, y0, x1, y1) * 256 + 1, 0xA5);
        memory.copyBlocks(psm, bp, bw, x0, y0, x1, y1, blocks.data());
        if (blocks.back() != 0xA5) return std::printf("round %d: too many blocks\n", round), 1;
        std::vector<uint32_t> colors(width * (y1 - y0) + 1, 77);
        Memory::decodeBlocks(psm, x0, y0, x1, y1, blocks.data(), palette, colors.data());
        if (colors.back() != 77) return std::printf("round %d: outside\n", round), 1;
        for (int y = y0; y < y1; ++y)
            for (int x = x0; x < x1; ++x)
                if (colors[(y - y0) * width + x - x0] != palette[memory.read(psm, bp, bw, x, y)]) return std::printf("round %d: %d, %d\n", round, x, y), 1;
    }
    return 0;
}
"""


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class FullTest(unittest.TestCase):
    def test_same_answer_as_pixel_by_pixel(self):
        self.check(MAIN)

    def test_whole_blocks(self):
        self.check(BLOCKS)

    def test_decoding_by_blocks(self):
        self.check(DECODE)

    def check(self, source):
        with tempfile.TemporaryDirectory() as tmp:
            main, exe = Path(tmp) / "main.cpp", Path(tmp) / "t.exe"
            main.write_text(source, encoding="utf-8")
            graphics = ROOT / "port/graphics"
            subprocess.run([build_port.compiler(), "c++", "-target", "x86-windows-gnu", "-O2", "-w", "-msse2", "-mfpmath=sse", "-std=c++20",
                            "-I", str(graphics), str(main), str(graphics / "gs_memory.cpp"), "-o", str(exe)], check=True)
            result = subprocess.run([str(exe)], capture_output=True, text=True, encoding="utf-8")
        self.assertEqual((result.returncode, result.stdout), (0, ""))


if __name__ == "__main__":
    unittest.main()
