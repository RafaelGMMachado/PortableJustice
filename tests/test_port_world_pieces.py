"""port/app/world_decode.cpp: the decoded textures of the scenery, first in the 5 MB of the game and then in the larger area of the port."""
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

MAIN = r"""
#include <cstdarg>
#include <cstdio>
#include <vector>
#include <windows.h>
#include "console.hpp"
#include "world_pieces.hpp"
using namespace jlh::app;
uint8_t* test_base;
[[noreturn]] void jlh::app::fail(const char* format, ...) { std::printf("%s\n", format), std::exit(1); }
extern "C" void FUN_001b34b0(uint32_t, int32_t);
extern "C" void FUN_001b3560(uint32_t);
namespace jlh::app { std::vector<uint8_t> decodeWorldTexture(uint32_t texture); }
constexpr uint32_t kTextures = 0x00800000, kData = 0x00900000, kStep = 0x2000, kPool = 0x01200000;
constexpr int kCount = 300;
uint32_t textureOf(int i) { return kTextures + 0x40 * static_cast<uint32_t>(i); }
// One 64x64 rectangle of blocks, all of one value: the only code is one zero bit.
void make(int i) {
    const uint32_t tables = kData + kStep * static_cast<uint32_t>(i), source = tables + 0x1000, bits = tables + 0x1800;
    for (int k = 0; k < 0x400; ++k) at<uint8_t>(tables + k) = static_cast<uint8_t>(i * 7 + k);
    word(tables + 0xC00) = 1, at<uint16_t>(tables + 0xC04) = static_cast<uint16_t>(i % 251 + 1);
    at<int16_t>(textureOf(i)) = 256;
    at<uint32_t>(textureOf(i) + 0x10) = source;
    word(source) = static_cast<int32_t>(tables), word(source + 4) = 7 << 16 | 7 << 24;
    for (int k = 0; k < 64; ++k) word(source + 8 + 4 * k) = static_cast<int32_t>(bits);
    word(source + 8 + 4 * 64) = -1;
}
int check(int i, int& extra) {  // follows the list as the DMA does
    const std::vector<uint8_t> want = decodeWorldTexture(textureOf(i));
    size_t done = 0;
    for (uint32_t data = at<uint32_t>(textureOf(i) + 0x14);; data = at<uint32_t>(data + 4)) {
        extra += isExtra(data);
        if (!isExtra(data) && data + 0x1000 > kPool + 0x500100) return 1;  // past what the game reserves
        const uint32_t size = 16 * (at<uint32_t>(data) & 0xFFFF), kind = at<uint32_t>(data) >> 28;
        if (pieceData(pieceOf(data)) != data || pieceAt(pieceOf(data)).texture != textureOf(i)) return 1;
        if (!size || done + size > want.size() || std::memcmp(&at<uint8_t>(data + 0x10), &want[done], size)) return 1;
        done += size;
        if (kind == 6) return done != want.size() || want.size() < 0x4000;
        if (kind != 2) return 1;
    }
}
int fail(const char* what, int number) { return std::printf("%s %d\n", what, number), 1; }
int main() {
    test_base = static_cast<uint8_t*>(VirtualAlloc(nullptr, kExtra + kExtraSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    if (!test_base) return fail("sem memória", 0);
    if (reinterpret_cast<uintptr_t>(physical(kExtra + 0x123450)) != kExtra + 0x123450) return fail("o DMA não alcança a área a mais", 0);
    if (reinterpret_cast<uintptr_t>(physical(0x20345670)) != 0x00345670) return fail("espelho da memória", 0);
    word(0x003F8454) = 1, word(0x003FB11C) = kPool + 0x70, word(0x003F7370) = 1000;
    for (int i = 0; i < kCount; ++i) make(i), FUN_001b34b0(textureOf(i), 0);
    int extra = 0;
    for (int i = 0; i < kCount; ++i)
        if (!at<uint32_t>(textureOf(i) + 0x14) || check(i, extra)) return fail("textura errada", i);
    if (extra < 100) return fail("a área a mais não foi usada", extra);
    // One leaves, one that is in the larger area too: only its own pieces become free.
    for (int gone : {3, kCount - 1}) {
        FUN_001b3560(textureOf(gone));
        for (int k = 0; k < kPieces; ++k)
            if (pieceAt(k).texture == textureOf(gone)) return fail("pedaço preso", k);
        if (word(textureOf(gone) + 0x14)) return fail("continua pronta", gone);
    }
    for (int i = 0; i < kCount - 1; ++i)
        if (i != 3 && check(i, extra)) return fail("textura estragada", i);
    forgetPieces();
    for (int i = 0; i < kCount; ++i)
        if (word(textureOf(i) + 0x14)) return fail("não esqueceu", i);
    for (int k = 0; k < kPieces; ++k)
        if (pieceAt(k).texture) return fail("pedaço com dono", k);
    return 0;
}
"""


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class WorldPiecesTest(unittest.TestCase):
    def test_pieces(self):
        zig = build_port.compiler()
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            for name in ("world_decode.cpp", "world_pieces.hpp"):
                (tmp / name).write_bytes((ROOT / "port/app" / name).read_bytes())
            # The memory of the console goes anywhere, because its place may be taken in this program.
            console = (ROOT / "port/app/console.hpp").read_text(encoding="utf-8")
            console, count = re.subn(r"\*reinterpret_cast<T\*>\(address\)", "*reinterpret_cast<T*>(test_base + address)", console)
            self.assertEqual(count, 1)
            console = console.replace("namespace jlh::app {", "extern uint8_t* test_base;\nnamespace jlh::app {", 1)
            (tmp / "console.hpp").write_text(console, encoding="utf-8")
            (tmp / "main.cpp").write_text(MAIN, encoding="utf-8")
            subprocess.run([zig, "c++", "-target", "x86-windows-gnu", "-O1", "-w", "-std=c++20", "-I", str(ROOT / "port/app"), "main.cpp", "world_decode.cpp", "-o", "t.exe"], cwd=tmp, check=True)
            result = subprocess.run([str(tmp / "t.exe")], capture_output=True, text=True, encoding="utf-8")
        self.assertEqual((result.returncode, result.stdout), (0, ""))


if __name__ == "__main__":
    unittest.main()
