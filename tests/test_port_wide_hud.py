"""port/app/hud_wide.c: in 4:3 the game's own calls; in a wider picture, figures past the console's 640 points and clip rectangles that follow the HUD."""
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
#include <cstring>
#include <vector>
// The packets of decomp/src: `port_*` are the game's functions under the port's wrappers, `game_*` the same without them.
struct Image { int16_t w, h; int32_t rest[8]; };
extern "C" {
float port_across = 1;
int32_t port_figure_shift = 0, port_cut = 0, port_cut_left = 0, port_cut_right = 0;
int32_t D_003F7318 = 1 << 20, D_003F7334 = 0, D_003F72BC = 0, D_003F72C0 = 223;
int8_t D_003F7374 = 1;
alignas(16) uint8_t buffer[8192], D_006B78F0[64];
uint8_t *D_003FAA68, *D_003FAA64 = buffer;
int32_t FUN_0031c480() { return 640; }
int32_t FUN_0031c488() { return 448; }
int32_t field = 0, still = 0;
int32_t FUN_00147e10() { return field; }
int32_t port_field() { return still ? 1 : field; }  // as in hud.cpp
int drawn, at, cut[3];
void FUN_001af5f0(void*, void*, int32_t x, int32_t, int32_t, int32_t, int32_t, int32_t) { ++drawn, at = x + port_figure_shift, cut[0] = port_cut, cut[1] = port_cut_left, cut[2] = port_cut_right; }
void FUN_0011a3e0(void*, int32_t, void*, int32_t, int32_t) {}
void FUN_001b01c0(void*, int32_t, int32_t, int32_t, uint32_t);
void FUN_001b0578(void*, int32_t, int32_t, int32_t, uint32_t, int32_t, int32_t, int32_t, int32_t, int8_t, int8_t);
void game_figure(void*, int32_t, int32_t, int32_t, uint32_t);
void game_piece(void*, int32_t, int32_t, int32_t, uint32_t, int32_t, int32_t, int32_t, int32_t, int8_t, int8_t);
}
Image image = {64, 32};
template <class Call> std::vector<uint8_t> packet(Call call) {
    std::memset(buffer, 0, sizeof buffer);
    D_003FAA68 = buffer + 0, drawn = 0;
    call();
    return {buffer, D_003FAA68};
}
int side(const std::vector<uint8_t>& bytes, int which) {  // the first SCISSOR_1
    for (size_t i = 0; i + 16 <= bytes.size(); i += 4) {
        uint64_t words[2];
        std::memcpy(words, &bytes[i], 16);
        if (words[1] == 0x40) return words[0] >> (which ? 16 : 0) & 0x7FF;
    }
    return -1;
}
int fail(const char* what, int n) { return std::printf("%s %d\n", what, n), 1; }
int main() {
    for (int x = -400; x < 1000; x += 7) {
        if (packet([&] { FUN_001b01c0(&image, x, 9, 6, 5); }) != packet([&] { game_figure(&image, x, 9, 6, 5); })) return fail("4:3 changed the figure at", x);
        if (packet([&] { FUN_001b0578(&image, x, 9, 6, 5, x, 3, x + 40, 90, 0, 0); }) != packet([&] { game_piece(&image, x, 9, 6, 5, x, 3, x + 40, 90, 0, 0); }))
            return fail("4:3 changed the piece at", x);
        if (cut[0]) return fail("4:3 cut the piece at", x);
        packet([&] { FUN_001b01c0(&image, x, 9, 6, 5); });
        if (drawn != (x + 64 >= 0 && x <= 640)) return fail("4:3 visibility at", x);
    }
    for (int bottom = 60; bottom < 90; ++bottom) {  // without interlacing the clip is that of the slow mode, in both fields
        const auto piece = [&](int which) { field = which; return packet([&] { FUN_001b0578(&image, 50, 9, 6, 5, 50, 3, 90, bottom, 0, 0); }); };
        const auto first = piece(0), second = piece(1);
        if ((first != second) != (bottom & 1)) return fail("the clip of the console at", bottom);
        still = 1;
        const auto even = piece(0), odd = piece(1);
        still = field = 0, D_003F7334 = 1;
        const auto slow = packet([&] { game_piece(&image, 50, 9, 6, 5, 50, 3, 90, bottom, 0, 0); });
        D_003F7334 = 0;
        if (even != odd || even != slow) return fail("the clip moves with the field at", bottom);
    }
    for (const float across : {0.5625f, 0.375f}) {  // 21:9, where the HUD goes from -249 to 889, and 32:9, from -533 to 1173
    port_across = across;
    for (int x = -700; x < 1300; x += 7) {
        packet([&] { FUN_001b01c0(&image, x, 9, 6, 5); });
        if (drawn != (x + 64 >= 320 - 320 / across && x <= 320 + 320 / across)) return fail("visibility at", x);
        if (drawn && at != x) return fail("moved the figure at", x);
        if (port_figure_shift) return fail("left the shift on at", x);
    }
    for (int x = int(320 - 320 / across) + 9; x < 320 + 320 / across - 49; x += 7) {
        const std::vector<uint8_t> bytes = packet([&] { FUN_001b0578(&image, x, 9, 6, 5, x, 3, x + 40, 90, 0, 0); });
        const double left = 2 * (320 + (x - 320) * across), right = 2 * (320 + (x + 40 - 320) * across) - 1;
        if (side(bytes, 0) > left || side(bytes, 0) < left - 4 && side(bytes, 0) || side(bytes, 1) < right || side(bytes, 1) > right + 4) return fail("clip at", x);
        if (!cut[0] || cut[1] != x || cut[2] != x + 40 || port_cut) return fail("cut at", x);
        if (at != x) return fail("moved the piece at", x);
    }
    }
    return 0;
}
"""


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class WideHudTest(unittest.TestCase):
    def test_figures_and_clips(self):
        zig = build_port.compiler()
        target = ["-target", "x86-windows-gnu", "-O1", "-w", "-msse2", "-mfpmath=sse"]
        sources = [(ROOT / f"port/app/{name}.c", []) for name in ("hud_wide", "hud_figure", "hud_piece")]
        sources += [(ROOT / "decomp/src/FUN_001b01c0.c", ["-DFUN_001b01c0=game_figure"]), (ROOT / "decomp/src/FUN_001b0578.c", ["-DFUN_001b0578=game_piece"])]
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            (tmp / "main.cpp").write_text(MAIN, encoding="utf-8")
            objects = []
            for number, (source, flags) in enumerate(sources):
                objects.append(str(tmp / f"{number}.o"))
                subprocess.run([zig, "cc", *target, *flags, "-c", str(source), "-o", objects[-1]], check=True)
            subprocess.run([zig, "c++", *target, "-std=c++20", str(tmp / "main.cpp"), *objects, "-o", str(tmp / "t.exe")], check=True)
            result = subprocess.run([str(tmp / "t.exe")], capture_output=True, text=True, encoding="utf-8")
        self.assertEqual((result.returncode, result.stdout), (0, ""))


if __name__ == "__main__":
    unittest.main()
