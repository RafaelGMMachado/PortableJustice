"""port/app/vif_unpack.hpp against the rule written element by element: every format, mode, mask and cycle, with short data too."""
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

MAIN = r"""
#include <algorithm>
#include <cstdio>
#include <random>
#include <vector>
#include "vif_unpack.hpp"
using jlh::app::VifState;

std::vector<uint32_t> words(const std::vector<uint8_t>& data, uint32_t size, uint32_t count, bool isUnsigned, size_t element) {
    std::vector<uint32_t> out(4);
    if (size == 3) {
        const size_t at = 2 * element;
        const uint32_t c = data[at] | data[at + 1] << 8;
        return {(c & 31) << 3, (c >> 5 & 31) << 3, (c >> 10 & 31) << 3, (c >> 15) << 7};
    }
    const size_t bytes = 4 >> size;
    for (size_t i = 0; i < 4; ++i) {
        const size_t at = bytes * (element * count + (count == 1 ? 0 : count == 2 ? i % 2 : i));
        uint32_t value = 0;
        if (at + bytes <= data.size())
            for (size_t b = 0; b < bytes; ++b) value |= static_cast<uint32_t>(data[at + b]) << (8 * b);
        const uint32_t sign = bytes == 4 ? 0 : 1u << (8 * bytes - 1);
        out[i] = !isUnsigned && value & sign ? value - 2 * sign : value;
    }
    return out;
}

void simple(VifState& vif, uint32_t code, uint32_t address, const std::vector<uint8_t>& data, uint32_t* memory) {
    const uint32_t size = code >> 24 & 3, count = (code >> 26 & 3) + 1, amount = (code >> 16 & 255) ? code >> 16 & 255 : 256;
    size_t element = 0;
    for (uint32_t n = 0; n < amount; ++n) {
        const uint32_t cycle = n % vif.wl, place = vif.wl <= vif.cl ? n / vif.wl * vif.cl + cycle : n, line = std::min(cycle, 3u);
        const bool reads = vif.wl <= vif.cl || cycle < vif.cl;
        const std::vector<uint32_t> value = reads ? words(data, size, count, code >> 14 & 1, element++) : std::vector<uint32_t>(4);
        for (uint32_t i = 0; i < 4; ++i) {
            uint32_t& to = memory[4 * ((address + place) % 1024) + i];
            const uint32_t how = code >> 28 & 1 ? vif.mask >> (8 * line + 2 * i) & 3 : 0;
            if (how == 1) to = vif.row[i];
            else if (how == 2) to = vif.col[line];
            else if (how == 0 && reads) {
                to = value[i] + (vif.mode && size != 3 ? vif.row[i] : 0);
                if (vif.mode == 2 && size != 3) vif.row[i] = to;
            }
        }
    }
}

int main() {
    std::mt19937 random(5);
    alignas(16) static uint32_t a[4096], b[4096];
    long usual = 0, added = 0, others = 0;
    for (int n = 0; n < 60000; ++n) {
        const bool common = n % 3;  // what the game sends
        const uint32_t size = random() % 4, count = size == 3 ? 4 : 1 + random() % 4;
        VifState vif;
        vif.wl = common ? 1 : 1 + random() % 5, vif.cl = 1 + random() % 5, vif.mode = common ? random() % 2 : random() % 3, vif.mask = random();
        for (int i = 0; i < 4; ++i) vif.row[i] = random(), vif.col[i] = random();
        const uint32_t number = random() % 256, amount = number ? number : 256, address = random() % 1024;
        const uint32_t code = (0x60 | (common ? 0 : random() % 2 << 4) | (count - 1) << 2 | size) << 24 | number << 16 | random() % 2 << 14;
        const uint32_t reads = vif.wl <= vif.cl ? amount : vif.cl * (amount / vif.wl) + std::min(amount % vif.wl, vif.cl);
        const size_t bytes = ((size == 3 ? 2 : (4 >> size) * count) * reads + 3) / 4 * 4;
        std::vector<uint8_t> data(bytes);
        for (uint8_t& byte : data) byte = random();
        for (int i = 0; i < 4096; ++i) a[i] = b[i] = random();
        VifState same = vif;
        std::vector<uint8_t> guarded(data);
        guarded.resize(bytes + 16, 0xEE);  // what comes after must not be used
        jlh::app::vifUnpack(vif, code, address, guarded.data(), guarded.data() + bytes, a);
        simple(same, code, address, data, b);
        if (std::memcmp(a, b, sizeof a) || std::memcmp(&vif, &same, sizeof vif)) return std::printf("case %d: code %08x cl %u wl %u mode %u\n", n, code, vif.cl, vif.wl, vif.mode), 1;
        const bool fast = !(code >> 28 & 1) && vif.wl <= vif.cl && size != 3 && vif.mode < 2;
        ++(!fast ? others : vif.mode ? added : usual);
    }
    return std::printf("%ld %ld %ld\n", usual, added, others), 0;
}
"""


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class VifUnpackTest(unittest.TestCase):
    def test_the_same_as_the_simple_rule(self):
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            (tmp / "main.cpp").write_text(MAIN, encoding="utf-8")
            subprocess.run([build_port.compiler(), "c++", "-target", "x86-windows-gnu", "-std=c++20", "-O2", "-w", "-I", str(ROOT / "port/app"), str(tmp / "main.cpp"), "-o", str(tmp / "t.exe")], check=True)
            result = subprocess.run([str(tmp / "t.exe")], capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stdout)
        self.assertGreater(min(map(int, result.stdout.split())), 10000)


if __name__ == "__main__":
    unittest.main()
