"""port/app/hud.cpp against decomp/src/FUN_001af5f0.c: the same packet, plus a limit that keeps each image inside its own texels.
port/app/text.c: a text drawn with the lines of both fields."""
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

MAIN = r"""
#include <cstdint>
#include <cstdio>
#include <cstdlib>
extern "C" {
extern int32_t port_hud_both, port_cut, port_cut_left, port_cut_right;
void port_text(int32_t, int32_t, const uint16_t*, int32_t) {}
void port_text_both(int32_t, int32_t, const uint16_t*, int32_t) {}
int32_t D_003F7334; int8_t D_003F7374; int32_t frame;
int32_t FUN_00147e10() { return frame; }
struct Packet { uint64_t* at; }; struct Image { int16_t width, height; };
void FUN_001af5f0(Packet*, const Image*, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
void original(Packet*, const Image*, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
}
int main() {
    std::srand(7);
    long sprites = 0, beyond = 0, modes[4] = {};
    for (int n = 0; n < 200000; ++n) {
        const int mode = n % 4;
        // 3: without interlacing; in the fast mode, what the slow one draws.
        D_003F7334 = mode == 0, D_003F7374 = mode == 1 || mode == 3, frame = std::rand(), port_hud_both = mode == 3;
        const Image image{int16_t(1 + std::rand() % 256), int16_t(1 + std::rand() % 256)};
        const int x = std::rand() % 640, y = std::rand() % 448, flip = std::rand() & 3;
        const int u0 = flip & 1 ? image.width : 0, v0 = flip & 2 ? image.height : 0, u1 = image.width - u0, v1 = image.height - v0;
        uint64_t a[64], b[64];
        Packet p{a}, q{b};
        FUN_001af5f0(&p, &image, x, y, u0, v0, u1, v1);
        if (mode == 3) D_003F7334 = 1;
        original(&q, &image, x, y, u0, v0, u1, v1);
        const uint64_t* next = b;
        uint64_t limit = 5;
        for (const uint64_t* w = a; w < p.at; w += 2) {
            if (w[1] == 8) { limit = w[0]; continue; }
            if (next >= q.at || w[0] != next[0] || w[1] != next[1]) return std::printf("caso %d: pacote diferente\n", n), 1;
            next += 2;
            if (w[1] != 5) continue;
            const int right = limit >> 14 & 1023, top = limit >> 24 & 1023, bottom = limit >> 34 & 1023;
            if ((limit & 15) != 10 || right != image.width - 1 || bottom >= image.height || top > bottom) return std::printf("caso %d: limite errado\n", n), 1;
            if (mode != 2 && bottom - top + 1 != image.height - image.height / 2) return std::printf("caso %d: mais de um campo\n", n), 1;
            const int v = int(w[-2] >> 16 & 0xFFFF) / 16;  // of the vertex: the first or the last row, a quarter of a texel off
            if (v < top - 1 || v > bottom + 1) return std::printf("caso %d: limite longe da imagem\n", n), 1;
            beyond += v > bottom, ++sprites;
        }
        if (next != q.at || (limit & 15) != 5) return std::printf("caso %d: sobra ou limite ligado\n", n), 1;
        ++modes[mode];
        // Cut on the sides: only the columns between the two, each with the texels it had.
        const int left = std::rand() % 640, right = left + std::rand() % 300, from = left > x ? left : x, to = right < x + image.width ? right : x + image.width;
        uint64_t whole[64], cut[64];
        Packet all{whole}, part{cut};
        FUN_001af5f0(&all, &image, x, y, u0, v0, u1, v1);
        port_cut = 1, port_cut_left = left, port_cut_right = right;
        FUN_001af5f0(&part, &image, x, y, u0, v0, u1, v1);
        port_cut = 0;
        if (from >= to) {
            if (part.at != cut) return std::printf("caso %d: figura fora do corte\n", n), 1;
            continue;
        }
        if (part.at - cut != all.at - whole) return std::printf("caso %d: corte com outro pacote\n", n), 1;
        const int point = mode == 2 ? 16 : 32, step = u1 > u0 ? 16 : -16;
        for (int i = 0, corner = 0; i < all.at - whole; i += 2) {
            uint64_t wanted = whole[i];
            if (whole[i + 1] == 3) wanted += (corner ? to - x - image.width : from - x) * step;
            if (whole[i + 1] == 5) wanted += (corner ? to - x - image.width : from - x) * point, corner ^= 1;
            if (cut[i] != wanted || cut[i + 1] != whole[i + 1]) return std::printf("caso %d: corte errado\n", n), 1;
        }
    }
    return std::printf("%ld %ld %ld %ld %ld %ld\n", sprites, beyond, modes[0], modes[1], modes[2], modes[3]), 0;
}
"""

TEXT = r"""
#include <cstdint>
#include <cstdio>
extern "C" {
uint16_t* D_003FAB04;
int32_t D_003FAB08, D_003FAB0C, D_003FAB1C, D_003F7318, D_003F7334, D_003F73F8, field;
char *D_003FAA64, *D_003FAA68;
struct { uint64_t* p; int32_t pad; uint64_t* tag; } D_00572860;
void port_text_both(int32_t, int32_t, const uint16_t*, int32_t);
int32_t FUN_00147e10() { return field; }
int32_t FUN_0014f820() { return 0; }
int16_t glyphs[34 * 8];
struct { int32_t pad[2]; int16_t* glyphs; } font{{}, glyphs}, *D_003FAAFC = &font;
}
uint64_t packet[256], *seen;
long rows = -1, origin = -1, calls = 0, sprites = 0;
// The registers written since the last call, except the last tag, which is still open.
void read() {
    while (seen < D_00572860.p - 2) {
        const int loops = seen[0] & 0x7FFF;
        if (seen[1] == 0xE) {
            for (int i = 1; i <= loops; ++i) (seen[2 * i + 1] == 0x22 ? rows : seen[2 * i + 1] == 0x18 ? origin : calls) = static_cast<long>(seen[2 * i + 1] == 0x18 ? seen[2 * i] >> 32 : seen[2 * i]);
            seen += 2 + 2 * loops;
        } else {
            sprites += loops / 2, seen += 2 + 2 * loops;
        }
    }
}
extern "C" void FUN_0014e0b0(int32_t x, int32_t y, const uint16_t*, int32_t length) {
    read();
    std::printf("%d %d %d rows %ld %d origin %lx both %d alpha %d\n", x, y, length, rows, D_003FAB1C, origin, D_003F7334, D_003F73F8);
    D_00572860.p += 4, ++D_003FAB08;
    D_003F73F8 = 0;  // as an icon does
}
int main() {
    for (field = 0; field < 2; ++field) {
        seen = D_00572860.p = packet;
        D_00572860.p[0] = 0x8000, D_00572860.p[1] = 0x53;
        D_003FAB04 = reinterpret_cast<uint16_t*>(packet), D_00572860.p += 2, D_003FAB0C = 1, D_003F73F8 = -1, D_003F7318 = 6000;
        port_text_both(3, 4, nullptr, 5);
        read();
        std::printf("end rows %ld %d origin %lx both %d sprites %ld size %d\n", rows, D_003FAB1C, origin, D_003F7334, sprites, D_003FAB0C - static_cast<int>(D_00572860.p - packet) / 2);
        D_003F7318 = 5999;
        port_text_both(3, 4, nullptr, 5);
    }
}
"""


# The letters of the game (FUN_0014e0b0 and FUN_0014df48) under port_text_both: where each half of the texture lands in the picture.
LETTERS = r"""
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
extern "C" {
uint16_t* D_003FAB04;
int32_t D_003FAB08, D_003FAB0C, D_003FAB1C, D_003F7318 = 6000, D_003F7334, D_003F73F8 = -1, D_003F73FC, D_003FAAF8, field;
uint8_t D_003FAAFB;
int8_t D_003F7374 = 1;
char *D_003FAA64, *D_003FAA68;
struct { uint64_t* p; int32_t pad; uint64_t* tag; } D_00572860;
struct Glyph { uint16_t code; int16_t u0, u1, v0, v1, yoff, advance, kern; } glyphs[40];
struct { uint16_t pad, height; } info{0, 64};
struct { int16_t count, pad[3]; Glyph* glyphs; void *kerns, *info; int16_t ascii[256]; } font{40, {}, glyphs, nullptr, &info}, *D_003FAAFC = &font;
int32_t FUN_00147e10() { return field; }
int32_t FUN_0014f820() { return 3; }
int32_t FUN_0031c480() { return 640; }
int32_t FUN_0031c488() { return 448; }
void FUN_0014d788(int32_t, int32_t, int32_t) {}
void port_text_both(int32_t, int32_t, const uint16_t*, int32_t);
}
struct Sprite {
    long rows, top, bottom, v;
    bool operator==(const Sprite&) const = default;
};
uint64_t packet[4096];
std::vector<Sprite> draw(int y) {
    for (uint64_t& word : packet) word = 0;
    D_003FAB04 = reinterpret_cast<uint16_t*>(packet), D_00572860.p = packet + 2, D_003FAB08 = 0;
    const uint16_t text[] = {'a', 'b', 'c', 0};
    port_text_both(100, y, text, 3);
    std::vector<Sprite> out;
    long rows = 0, origin = 0x7200;
    for (const uint64_t* at = packet; at < D_00572860.p;) {
        const int loops = at[0] & 0x7FFF;
        if (at[1] == 0xE) {
            for (int i = 1; i <= loops; ++i) (at[2 * i + 1] == 0x22 ? rows : origin) = long(at[2 * i + 1] == 0x22 ? at[2 * i] : at[2 * i] >> 32);
            at += 2 + 2 * loops;
            continue;
        }
        at += 2;
        for (int i = 0; i < loops / 2; ++i, at += 4) out.push_back({rows, long(at[1] >> 16 & 0xFFFF) - origin, long(at[3] >> 16 & 0xFFFF) - origin, long(at[0] >> 16 & 0xFFFF)});
    }
    if (rows || origin != 0x7200) std::printf("the state is not put back\n"), std::exit(1);
    return out;
}
int main() {
    std::srand(3);
    long letters = 0, odd = 0;
    for (int n = 0; n < 20000; ++n) {
        for (Glyph& g : glyphs) {
            const int u = std::rand() % 200, v = std::rand() % 20;
            g = {0, int16_t(u), int16_t(u + 9), int16_t(v), int16_t(v + 12), int16_t(std::rand() % 9 - 4), 10, -1};
        }
        for (int i = 0; i < 256; ++i) font.ascii[i] = int16_t(1 + i % 30);
        const int y = 20 + std::rand() % 380, base = y - glyphs[33].yoff - 3;
        field = 0;
        const auto first = draw(y);
        field = 1;
        if (draw(y) != first) return std::printf("y %d: the text moves with the field\n", y), 1;
        if (first.size() != 6) return std::printf("%d letters\n", int(first.size())), 1;
        for (int i = 0; i < 6; ++i) {
            const Glyph& g = glyphs[font.ascii['a' + i % 3]];
            const Sprite& s = first[i];
            const int top = base + g.yoff;
            if (s.top != top * 16 || s.bottom != (top + g.v1 - g.v0) * 16) return std::printf("y %d: a letter at %ld, not %d\n", y, s.top, top * 16), 1;
            // Mask 2 leaves the even rows out, and 3 the odd ones. The pass with the row where the letter begins takes the first half of the texture.
            const bool begins = (s.rows == 3) == !(top & 1);
            if (s.v != g.v0 * 8 + (begins ? 4 : 32 * 16)) return std::printf("y %d rows %ld: the wrong half of the texture\n", y, s.rows), 1;
            ++letters, odd += base & 1;
        }
    }
    return std::printf("%ld %ld\n", letters, odd), 0;
}
"""


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class HudImagesTest(unittest.TestCase):
    def test_same_packet_with_a_limit(self):
        zig = build_port.compiler()
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            (tmp / "main.cpp").write_text(MAIN, encoding="utf-8")
            target = ["-target", "x86-windows-gnu", "-O1", "-w"]
            subprocess.run([zig, "cc", *target, "-DFUN_001af5f0=original", "-c", str(ROOT / "decomp/src/FUN_001af5f0.c"), "-o", str(tmp / "original.o")], check=True)
            subprocess.run([zig, "c++", *target, "-std=c++20", str(tmp / "main.cpp"), str(ROOT / "port/app/hud.cpp"), str(tmp / "original.o"), "-o", str(tmp / "t.exe")], check=True)
            result = subprocess.run([str(tmp / "t.exe")], capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stdout)
        sprites, beyond, *modes = map(int, result.stdout.split())
        self.assertGreater(min(modes), 45000)
        self.assertGreater(beyond, 60000)  # the original would read past the image

    def test_text_with_both_fields(self):
        zig = build_port.compiler()
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            (tmp / "main.cpp").write_text(TEXT, encoding="utf-8")
            target = ["-target", "x86-windows-gnu", "-O1", "-w"]
            subprocess.run([zig, "cc", *target, "-c", str(ROOT / "port/app/text.c"), "-o", str(tmp / "text.o")], check=True)
            subprocess.run([zig, "c++", *target, "-std=c++20", str(tmp / "main.cpp"), str(tmp / "text.o"), "-o", str(tmp / "t.exe")], check=True)
            result = subprocess.run([str(tmp / "t.exe")], capture_output=True, text=True)
        passes = [f"3 4 5 rows {rows} {rows} origin 7200 both 1 alpha -1" for rows in (2, 3)]
        self.assertEqual(result.stdout.splitlines(), [*passes, "end rows 0 0 origin 7200 both 0 sprites 2 size 0", *passes, "end rows 0 0 origin 7200 both 0 sprites 4 size 0"])

    def test_letters_do_not_move_with_the_field(self):
        zig = build_port.compiler()
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            (tmp / "main.cpp").write_text(LETTERS, encoding="utf-8")
            target = ["-target", "x86-windows-gnu", "-O1", "-w"]
            objects = []
            for source in ("port/app/text.c", "decomp/src/FUN_0014e0b0.c", "decomp/src/FUN_0014df48.c"):
                objects.append(str(tmp / f"{Path(source).stem}.o"))
                subprocess.run([zig, "cc", *target, "-c", str(ROOT / source), "-o", objects[-1]], check=True)
            subprocess.run([zig, "c++", *target, "-std=c++20", str(tmp / "main.cpp"), *objects, "-o", str(tmp / "t.exe")], check=True)
            result = subprocess.run([str(tmp / "t.exe")], capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stdout)
        letters, odd = map(int, result.stdout.split())
        self.assertEqual(letters, 120000)
        self.assertGreater(odd, 50000)


if __name__ == "__main__":
    unittest.main()
