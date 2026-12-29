"""port/graphics with 8 bits per color on the 16-bit surface of the game: no dither, as bright as with it, and the whole picture kept for the window."""
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

GRAPHICS = ROOT / "port/graphics"
MAIN = r"""
#include <cstdio>
#include <cstdlib>
#include <memory>
#include "gs_core.hpp"
#include "d3d11_backend.hpp"
#include "gs_memory.hpp"
using namespace jlh::gs;
constexpr uint64_t kScene = 0x3131757531317575, kParticles = 0x1212303012123030;  // the two matrices of the game
constexpr uint64_t kWaves = kParticles | 8;  // what port/app/ripples.c sends: the GS ignores this bit
struct Card {
    std::unique_ptr<Memory> memory = std::make_unique<Memory>();
    Report report;
    std::unique_ptr<Backend> backend;
    std::unique_ptr<Gs> gs;
    Card(int scale, bool fine) : backend(createD3D11Backend(false, scale)), gs(std::make_unique<Gs>(*memory, *backend, report)) {
        gs->setFullColor(fine);
        for (const auto [reg, value] : {std::pair<int, uint64_t>{0x4C, 1 << 16 | 2 << 24}, {0x4E, 1ull << 32}, {0x40, 63ull << 16 | 63ull << 48}, {0x18, 0}, {0x47, 0x30000}, {0x46, 1}, {0x1A, 1}, {0x45, 1}, {0x44, kScene}})
            gs->write(reg, value);
    }
    // `alpha` < 0: opaque; otherwise what is below plus the color times alpha / 128.
    void sprite(int color, int alpha = -1) {
        gs->write(0x42, 0x48);  // (source - 0) * source alpha + destination
        gs->write(0x00, 6 | (alpha < 0 ? 0 : 1 << 6));
        gs->write(0x01, uint64_t(color) * 0x10101 | uint64_t(alpha < 0 ? 128 : alpha) << 24);
        gs->write(0x05, 0), gs->write(0x05, 64 * 16 | 64 * 16 << 16);
    }
    void look(const char* name, uint32_t place = 0x400) { print(name, gs->screenshot(Region{PSMCT32, place, 1, 0, 0, 64, 32}, 64, 64, 1)); }
    void surface(const char* name, int scale) {
        gs->keep(whole, 0x700, {128, 128, 128}, 128);
        print(name, gs->screenshot(Region{PSMCT32, 0x700, 1, 0, 0, 64, 32}, 64 * scale, 64 * scale, 1));
    }
    static void print(const char* name, const std::vector<uint32_t>& pixels) {
        int low = 255, high = 0;
        double sum = 0;
        for (const uint32_t p : pixels) low = std::min<int>(low, p & 255), high = std::max<int>(high, p & 255), sum += p & 255;
        std::printf("%s %d %d %.2f %06x\n", name, low, high, sum / double(pixels.size()), pixels[0] & 0xFFFFFF);
    }
    Region whole{PSMCT16, 0, 1, 0, 0, 64, 64};
};
int main(int, char** argv) {
    const int scale = std::atoi(argv[1]);
    for (const bool fine : {false, true}) {
        std::printf("%s\n", fine ? "fine" : "console");
        for (const int color : {101, 154, 203}) {
            Card card(scale, fine);
            card.sprite(color), card.surface("opaque", scale);
        }
        for (const int light : {0, 2, 4, 6, 20, 21, 22, 23, 24, 25, 26, 27}) {
            Card card(scale, fine);
            card.sprite(100), card.gs->write(0x44, kParticles);
            for (int i = 0; i < 5; ++i) card.sprite(light, 128);
            card.surface(light < 20 ? "layers" : "bright", scale);
        }
        for (const uint64_t matrix : {kParticles, kWaves}) {  // a hundred layers that go, by turns, a little to each side of what is below
            Card card(scale, fine);
            card.sprite(104), card.gs->write(0x44, matrix), card.gs->write(0x42, 0x44);  // (source - destination) * source alpha + destination
            card.gs->write(0x00, 6 | 1 << 6);
            for (int i = 0; i < 100; ++i) {
                card.gs->write(0x01, uint64_t(i & 1 ? 92 : 108) * 0x10101 | 32ull << 24);
                card.gs->write(0x05, 0), card.gs->write(0x05, 64 * 16 | 64 * 16 << 16);
            }
            card.surface(matrix == kWaves ? "waves" : "worn", scale);
        }
        {
            Card card(scale, fine);
            card.sprite(154);
            card.gs->sync(card.whole);  // through local memory
            double sum = 0;
            for (int y = 0; y < 64; ++y)
                for (int x = 0; x < 64; ++x) sum += (card.memory->read(PSMCT16, 0, 1, x, y) & 31) * 8;
            std::printf("memory %.2f\n", sum / 4096);
        }
    }
    std::printf("kept\n");
    Card card(scale, true);
    card.gs->keep(card.whole, 0x400, {128, 128, 128}, 128), card.look("none");  // nothing was drawn: the buffer itself, which is black
    card.sprite(104), card.gs->keep(card.whole, 0x400, {64, 128, 255}, 128), card.look("tone");
    card.sprite(204), card.gs->keep(card.whole, 0x500, {128, 128, 128}, 128), card.look("other"), card.look("second", 0x500);  // the first one stays
    card.sprite(4), card.gs->keep(card.whole, 0x400, {128, 128, 128}, 32), card.look("trail");
    card.sprite(204), card.gs->keep(card.whole, 0x400, {128, 128, 128}, 64), card.look("same");
}
"""


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class FineTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        main = Path(cls.folder.name) / "main.cpp"
        main.write_text(MAIN, encoding="utf-8")
        cls.program = main.with_suffix(".exe")
        sources = [str(GRAPHICS / f"{name}.cpp") for name in ("d3d11_backend", "gs_core", "gs_memory", "gs_mesh", "vu1_interp")]
        subprocess.run([build_port.compiler(), "c++", "-target", "x86-windows-gnu", "-std=c++20", "-O1", "-w", "-I", str(GRAPHICS), str(main), *sources, *(f"-l{l}" for l in build_port.LIBRARIES),
                        "-o", str(cls.program)], check=True)

    @classmethod
    def tearDownClass(cls):
        cls.folder.cleanup()

    def results(self, scale):
        result = subprocess.run([str(self.program), str(scale)], capture_output=True, text=True, timeout=60)
        self.assertEqual(result.returncode, 0, result.stderr)
        parts, part = {}, None
        for line in result.stdout.splitlines():
            name, *values = line.split()
            if values:
                part.append((name, *(int(v) if v.isdigit() and i < 2 else float(v) if "." in v else v for i, v in enumerate(values))))
            else:
                part = parts.setdefault(name, [])
        return parts

    def test_no_dither_and_the_same_brightness(self):
        for scale in (1, 2):
            parts = self.results(scale)
            for console, fine in zip(parts["console"], parts["fine"]):
                if console[0] == "memory":
                    self.assertAlmostEqual(fine[1], console[1], delta=4)
                    continue
                self.assertEqual(fine[1], fine[2], fine)  # flat
                if console[0] not in ("bright", "waves"):
                    self.assertAlmostEqual(fine[3], console[3], delta=3, msg=(console, fine))
            # What the cut takes from five layers depends on the color; the average over the eight colors of a step is the same.
            bright = [sum(p[3] for p in parts[part] if p[0] == "bright") / 8 for part in ("console", "fine")]
            self.assertAlmostEqual(*bright, delta=3)
            self.assertGreater(bright[1], 180)
            self.assertTrue(any(low < high for name, low, high, *_ in (p for p in parts["console"] if p[0] == "opaque")))  # the console does dither

    def test_waves_do_not_darken(self):
        for scale in (1, 2):
            parts = {part: {name: rest for name, *rest in rows} for part, rows in self.results(scale).items() if part != "kept"}
            self.assertEqual(parts["console"]["waves"], parts["console"]["worn"])  # the console does not see the difference
            self.assertAlmostEqual(parts["fine"]["waves"][2], 100, delta=4)
            self.assertLess(parts["fine"]["worn"][2], 97)

    def test_kept_picture(self):
        kept = {name: color for name, *_, color in self.results(2)["kept"]}
        # Blue, green, red. 104 - 4 = 100 of the dither: halved, as it is, doubled; the place it was kept at is the only one that changes.
        self.assertEqual(kept["none"], "000000")
        self.assertEqual(kept["tone"], "c76432")
        self.assertEqual(kept["other"], kept["tone"])
        self.assertEqual(kept["second"], "c8c8c8")
        self.assertEqual(kept["trail"], "969696")  # a quarter of 0 over the 200 that was kept last
        self.assertEqual(kept["same"], "afafaf")  # half of 200 over that


if __name__ == "__main__":
    unittest.main()
