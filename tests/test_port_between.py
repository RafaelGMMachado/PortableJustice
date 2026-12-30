"""port/app/between.cpp and GsThread::Smooth: more pictures than steps of the game, with everything on its way between two of them."""
import os
import subprocess
import sys
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/game_image")]
import build  # noqa: E402
import build_port  # noqa: E402

FRAMES = ROOT / "local-data/build/game-app/frames"
OUT = os.environ.get("JLH_APP_OUT")

MAIN = r"""
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include "between.hpp"
#include "d3d11_backend.hpp"
#include "gs_thread.hpp"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <mmsystem.h>
using namespace jlh;
using namespace jlh::app;
namespace jlh::app { void fail(const char* format, ...) { va_list a; va_start(a, format); std::vprintf(format, a), std::printf("\n"), std::fflush(stdout), std::exit(9); } }
#define CHECK(what) do { if (!(what)) std::printf("linha %d: %s\n", __LINE__, #what), ++g_wrong; } while (0)
int g_wrong = 0;

// A strip of four vertices at x, y on the screen. `kind`: another geometry; `bend`: moves the vertices, as cloth does; `turn`: -1 is turned the other way.
void mesh(CommandList& list, float x, float y, int kind = 0, int bend = 0, float w = 1, float turn = 1) {
    gs::MeshRun run{};
    run.prim = 4;
    gs::MeshMatrix m{};
    m.column[0][0] = m.column[1][1] = turn, m.column[2][2] = 1, m.column[3][0] = x * w, m.column[3][1] = y * w, m.column[3][3] = w;
    gs::MeshVertex v[4]{};
    for (int i = 0; i < 4; ++i) v[i].u = static_cast<uint16_t>(kind * 100 + i), v[i].place[0] = static_cast<int16_t>(i + bend), v[i].normal[1] = static_cast<int16_t>(10 * bend);
    uint8_t* const at = list.add(GsCommand::kMesh, sizeof run + sizeof m + sizeof v, 4 | 1ull << 32);
    std::memcpy(at, &run, sizeof run), std::memcpy(at + sizeof run, &m, sizeof m), std::memcpy(at + sizeof run + sizeof m, v, sizeof v);
}
void packet(CommandList& list, std::vector<uint64_t> words, uint64_t path = 0) { std::memcpy(list.add(GsCommand::kTransfer, static_cast<uint32_t>(8 * words.size()), path), words.data(), 8 * words.size()); }

struct Seen { std::vector<float> x; std::vector<int> bend; std::vector<std::vector<uint64_t>> packets; };
Seen look(Between& between, const CommandList& now, float share) {
    Seen seen;
    size_t index = 0;
    now.each([&](const GsCommand& c) {
        if (!Between::drawable(c)) return;
        const size_t mine = index++;
        if (c.kind == GsCommand::kMesh) seen.x.push_back(between.matrices(mine, c, share)->column[3][0]), seen.bend.push_back(between.vertices(mine, c, share)->place[0]);
        else {
            const uint64_t* const w = reinterpret_cast<const uint64_t*>(between.packet(mine, c, share));
            seen.packets.emplace_back(w, w + c.size / 8);
        }
    });
    return seen;
}

void meshes() {
    Between between;
    CommandList a, b;
    mesh(a, 10, 0), mesh(a, 100, 0), mesh(a, 50, 0, 1), mesh(a, 0, 0, 2, 4), mesh(a, 0, 0, 3), mesh(a, 5, 0, 6, 0, -1);
    // One went away and the others came in another order; one is cloth; one jumped; one is new; one is behind the camera.
    mesh(b, 104, 0), mesh(b, 60, 0, 1), mesh(b, 8, 0, 2, 8), mesh(b, 300, 0, 3), mesh(b, 7, 0, 4), mesh(b, 9, 0, 6, 0, -1);
    between.match(a, b);
    const Seen half = look(between, b, 0.5f), whole = look(between, b, 1), none = look(between, b, 0);
    CHECK((half.x == std::vector<float>{102, 55, 4, 300, 7, -7}));
    CHECK((none.x == std::vector<float>{100, 50, 0, 300, 7, -5}));
    CHECK((whole.x == std::vector<float>{104, 60, 8, 300, 7, -9}));
    CHECK((half.bend == std::vector<int>{0, 0, 6, 0, 0, 0}));
    CHECK((whole.bend == std::vector<int>{0, 0, 8, 0, 0, 0}));
    CHECK(between.stats.pieces == 6 && between.stats.paired == 4);

    // The camera cut: nearly everything jumped, and what seems to be near did not come from there.
    CommandList c, d;
    for (int i = 0; i < 40; ++i) mesh(c, 0, 0, i), mesh(d, i < 25 ? 10.0f : 400.0f, 0, i);
    between.match(c, d);
    CHECK(between.stats.cuts == 1 && look(between, d, 0.5f).x[0] == 10);

    // Two lamps facing each other, both with the vertex looked at behind the camera: each goes with the one turned its way, and never with the other.
    Between lamps;
    CommandList e, f, g;
    mesh(e, 500, 0, 0, 0, -1, -1), mesh(e, 10, 0, 0, 0, -1), mesh(f, 12, 0, 0, 0, -1), mesh(g, 16, 0, 0, 0, -1, -1);
    lamps.match(e, f);
    CHECK(look(lamps, f, 0.5f).x[0] == -11);
    lamps.match(f, g);
    CHECK(look(lamps, g, 0.5f).x[0] == -16);  // only the other one was there
}

void packets() {
    constexpr uint64_t kEnd = 1 << 15;
    const auto place = [](uint64_t x, uint64_t y, uint64_t z) { return x | y << 16 | z << 32; };
    // PACKED: color, XYZF2 (z in bits 68 to 91) and A+D with XYZ2.
    const auto packed = [&](uint64_t x, uint64_t y, uint64_t z, uint64_t adc = 0) { return std::vector<uint64_t>{1 | kEnd | 3ull << 60, 0xE41, 1, 2, x | y << 32, z << 4 | adc << 47, place(x, y, z), 5}; };
    const auto listed = [&](uint64_t x, uint64_t texel) { return std::vector<uint64_t>{2 | kEnd | 1ull << 58 | 2ull << 60, 0x53, texel, place(x, 32, 7), texel, place(x + 16, 32, 0xFFFFFFF0)}; };
    const std::vector<uint64_t> image{4 | 2ull << 58, 0, 5, 5, 5, 5}, rest{1 | kEnd | 3ull << 60, 0xE41, 9, 9};  // an image of four quadwords, two of them in the next transfer
    CommandList a, b;
    packet(a, packed(1000, 500, 100)), packet(a, listed(100, 1)), packet(a, listed(100, 1), 1), packet(a, listed(100, 1), 1), packet(a, packed(0, 0, 0)), packet(a, image, 1), packet(a, rest, 1), packet(a, packed(10, 10, 11), 1), packet(a, packed(10, 10, 11), 2);
    packet(b, packed(1100, 540, 300)), packet(b, listed(120, 2)), packet(b, listed(120, 1), 1), packet(b, listed(120, 2), 1), packet(b, packed(0, 80 * 16 + 1, 0)), packet(b, image, 1), packet(b, rest, 1), packet(b, packed(20, 10, 11), 1), packet(b, packed(20, 10, 11), 2);
    Between between;
    between.match(a, b);
    const Seen half = look(between, b, 0.5f);
    CHECK(half.packets.size() == 8);  // the path of the textures is not looked at
    CHECK(half.packets[0] == packed(1050, 520, 200));
    CHECK(half.packets[1] == listed(110, 2));  // the texture is the new one
    CHECK(half.packets[2] == listed(110, 1));
    CHECK(half.packets[3] == listed(120, 2));  // another picture of the screen in front
    CHECK(half.packets[4] == packed(0, 80 * 16 + 1, 0));  // too far
    CHECK(half.packets[5] == image && half.packets[6] == rest);
    CHECK(half.packets[7] == packed(15, 10, 11));
    const auto same = [&](const std::vector<uint64_t>& p, const std::vector<uint64_t>& q) { return blendPacket(reinterpret_cast<const uint8_t*>(p.data()), reinterpret_cast<const uint8_t*>(q.data()), 8 * p.size(), 0.5f, false, nullptr); };
    CHECK(same(packed(1, 1, 1), packed(2, 2, 2)) && !same(packed(1, 1, 1), packed(2, 2, 2, 1)));  // it ends no triangle
    CHECK(half.packets[1][5] >> 32 == 0xFFFFFFF0);

    // Equal packets, as the circles of a shadow: the place and the size say which is which, not the order.
    const auto ball = [&](uint64_t x, uint64_t wide) { return std::vector<uint64_t>{2 | kEnd | 1ull << 58 | 2ull << 60, 0x53, 1, place(x, 32, 7), 1, place(x + wide, 32 + wide, 7)}; };
    Between circles;
    CommandList c, d, e;
    packet(c, ball(100, 16)), packet(c, ball(400, 16)), packet(d, ball(410, 16)), packet(e, ball(420, 1600));
    circles.match(c, d);
    CHECK(look(circles, d, 0.5f).packets[0] == ball(405, 16));  // the first one went away
    circles.match(d, e);
    CHECK(look(circles, e, 0.5f).packets[0] == ball(420, 1600));  // another size is another thing

    // Two equal glows, one on each shield: the one born on a shield is not the one that died on the other, although both are within what a piece may move.
    const auto glow = [&](uint64_t x, uint64_t y) { return std::vector<uint64_t>{2 | kEnd | 1ull << 58 | 2ull << 60, 0x53, 1, place(x, y, 7), 1, place(x + 30 * 16, y + 30 * 16, 7)}; };
    Between shields;
    CommandList other, first, second;
    packet(other, glow(1240, 1992)), packet(first, glow(1000, 1000)), packet(second, glow(1000 + 12 * 16, 1000 + 8 * 16));
    shields.match(other, first);
    CHECK(look(shields, first, 0.5f).packets[0] == glow(1000, 1000));  // 62 pixels down: another shield
    shields.match(first, second);
    CHECK(look(shields, second, 0.5f).packets[0] == glow(1000 + 6 * 16, 1000 + 4 * 16));  // what the camera moves is followed

    // A piece that turns or changes shape (a glow, a circle of a shadow): halfway between two shapes it would shrink to a blot.
    const auto turned = [&](uint64_t x, uint64_t y) { return std::vector<uint64_t>{2 | kEnd | 1ull << 58 | 2ull << 60, 0x53, 1, place(x + 30 * 16, y, 7), 1, place(x, y + 30 * 16, 7)}; };
    Between spinning;
    CommandList before, after;
    packet(before, glow(1000, 1000)), packet(after, turned(1000, 1000));
    spinning.match(before, after);
    CHECK(look(spinning, after, 0.5f).packets[0] == turned(1000, 1000));
    // The shadows are put together at the depth of a layer of the HUD (0): the same there.
    const auto flat = [](std::vector<uint64_t> p) { p[3] &= 0xFFFFFFFF, p[5] &= 0xFFFFFFFF; return p; };
    Between shadow;
    CommandList lit, moved;
    packet(lit, flat(glow(1000, 1000))), packet(moved, flat(turned(1000, 1000)));
    shadow.match(lit, moved);
    CHECK(look(shadow, moved, 0.5f).packets[0] == flat(turned(1000, 1000)));

    // The HUD (depth 0, 10 or the last one, by which the wide picture knows it): its depth is never a mix, and it goes by steps of two pixels from the
    // place of the new frame (half of a scroll of 10 pixels would be 5, and the letters would come out jagged).
    Between hud;
    CommandList f, g;
    packet(f, packed(1600, 1000, 0)), packet(f, packed(3200, 1000, 0)), packet(f, packed(4800, 1000, 2000));
    packet(g, packed(1600, 1160, 0)), packet(g, packed(3200, 1320, 10)), packet(g, packed(4800, 1320, 10));
    hud.match(f, g);
    const Seen layers = look(hud, g, 0.5f);
    CHECK(layers.packets[0] == packed(1600, 1064, 0));
    CHECK(layers.packets[1] == packed(3200, 1160, 10));
    CHECK(layers.packets[2] == packed(4800, 1160, 10));

    // The same letters in every row of a list: the one of the row that has just come in is not the one of a row far away.
    const auto letter = [&](uint64_t y) { return std::vector<uint64_t>{2 | kEnd | 1ull << 58 | 2ull << 60, 0x53, 1, place(1000, y, 7), 1, place(1160, y + 224, 7)}; };
    Between rows;
    CommandList h, i, j;
    packet(h, letter(1000)), packet(i, letter(1160)), packet(j, letter(1928));
    rows.match(h, i);
    CHECK(look(rows, i, 0.5f).packets[0] == letter(1080));
    rows.match(i, j);
    CHECK(look(rows, j, 0.5f).packets[0] == letter(1928));

    // The pictures of the menus (path 1): the icons of a list are alike in everything but the texture they show, and the highlight jumps from row to row.
    const auto icon = [&](uint64_t texture, uint64_t y) { return std::vector<uint64_t>{2 | kEnd | 1ull << 58 | 2ull << 60, 0x56, texture, place(1000, y, 0), texture, place(2024, y + 1024, 0)}; };
    Between icons, highlight;
    CommandList k, l, m, n;
    packet(k, icon(1, 1000), 1), packet(k, icon(2, 1800), 1), packet(l, icon(2, 1160), 1);
    icons.match(k, l);
    CHECK(look(icons, l, 0.5f).packets[0] == icon(2, 1480));
    packet(m, icon(3, 1000), 1), packet(n, icon(3, 1896), 1);
    highlight.match(m, n);
    CHECK(look(highlight, n, 0.5f).packets[0] == icon(3, 1896));
}

// Every frame is drawn at least once and in order, actions of a single time run once, and it can be turned on and off, or waited for, at any time.
void thread() {
    auto memory = std::make_unique<gs::Memory>();
    gs::Report report;
    const auto backend = gs::createD3D11Backend(false, 1);
    gs::Gs core(*memory, *backend, report);
    GsThread gs(core);
    std::atomic<int> once{0}, again{0}, shown{0}, last{-1}, disorder{0}, back{0}, elsewhere{0};
    LARGE_INTEGER second, now;
    QueryPerformanceFrequency(&second), QueryPerformanceCounter(&now);
    const auto frame = [&](int i) {
        gs.run([&, i](gs::Gs&) { disorder += once++ != i; });
        gs.run([&, i](gs::Gs&) { again++, back += i < last, last = i; }, true);
    };
    int i = 0;
    for (int round = 0; round < 3; ++round) {
        for (int n = 0; n < 5; ++n) frame(i++);
        gs.startSmooth({300, [&](gs::Gs&, const gs::Region& region, gs::Fit fit) { ++shown, elsewhere += region.bp != 77 || fit.aspect != 1.5; }, {}});
        CHECK(once == i);
        QueryPerformanceCounter(&now);
        for (int n = 1; n <= 30; ++n) {
            frame(i++);
            const int64_t time = now.QuadPart + n * second.QuadPart / 60;
            gs.endFrame({0, 77}, 1.5, time);
            if (n == 10) {
                frame(i++), gs.wait();
                CHECK(once == i);
            }
            for (LARGE_INTEGER t; QueryPerformanceCounter(&t), t.QuadPart < time;) Sleep(1);
        }
        if (round == 1) frame(i++);
        gs.stopSmooth();
        CHECK(once == i && !gs.smooth());
    }
    gs.wait();
    CHECK(once == i && !disorder);
    CHECK(!back);  // never an older frame after a newer one
    CHECK(!elsewhere && again > i);
    std::printf("%d imagens\n", shown.load());
    // A wait in the middle of a frame that already drew: nothing older goes over that half, and the other half is not drawn twice.
    std::vector<int> order;
    const std::vector<uint64_t> nothing{1 << 15, 0};
    gs.startSmooth({300, [](gs::Gs&, const gs::Region&, gs::Fit) {}, {}});
    QueryPerformanceCounter(&now);
    for (int n = 1; n <= 12; ++n) {
        const auto part = [&](int id) { gs.transfer(0, reinterpret_cast<const uint8_t*>(nothing.data()), 16), gs.run([&, id](gs::Gs&) { order.push_back(id); }, true); };
        part(2 * n);
        if (n == 4 || n == 9) gs.wait(), Sleep(n == 4 ? 40 : 0);  // late, and on time
        part(2 * n + 1);
        const int64_t time = now.QuadPart + n * second.QuadPart / 60;
        gs.endFrame({}, 1, time);
        for (LARGE_INTEGER t; QueryPerformanceCounter(&t), t.QuadPart < time;) Sleep(1);
    }
    gs.stopSmooth();
    for (const int id : {8, 9, 18, 19}) CHECK(std::count(order.begin(), order.end(), id) == 1);
    CHECK(std::is_sorted(order.begin(), order.end(), [](int a, int b) { return a / 2 < b / 2; }));
    CHECK(order.size() > 40);

    gs.startSmooth({0, nullptr, {0.5f, 1}});
    const int before = again;
    for (int n = 0; n < 9; ++n) frame(i++), gs.endFrame({}, 1, 0);
    gs.wait();
    CHECK(once == i && again == before + 18);
    frame(i++);  // and the end, with a frame half made
}

// How many pictures per second, when the screen does not hold them: with a limit, evenly spaced, and with none. The steps go on at 60.
void limits() {
    auto memory = std::make_unique<gs::Memory>();
    gs::Report report;
    const auto backend = gs::createD3D11Backend(false, 1);
    gs::Gs core(*memory, *backend, report);
    GsThread gs(core);
    LARGE_INTEGER second, start, now;
    QueryPerformanceFrequency(&second);
    double seen[4], close[4];
    int at = 0, steps = 0;
    std::atomic<int> shown{0}, together{0};
    std::atomic<int64_t> last{0}, least{0};
    const auto show = [&](gs::Gs&, const gs::Region&, gs::Fit) {
        LARGE_INTEGER t;
        QueryPerformanceCounter(&t), ++shown, together += t.QuadPart - last < least, last = t.QuadPart;
    };
    for (const double rate : {120.0, 240.0, 0.0, 90.0}) {
        shown = together = 0, last = 0, least = rate ? static_cast<int64_t>(second.QuadPart / rate / 3) : 0;
        if (at == 3) gs.startSmooth({240, show, {}, false}), gs.setRate(rate, false);  // changed in the middle
        else gs.startSmooth({rate, show, {}, false});
        QueryPerformanceCounter(&start);
        for (int n = 1; n <= 60; ++n) {
            gs.run([&](gs::Gs&) { ++steps; });
            const int64_t time = start.QuadPart + n * second.QuadPart / 60;
            gs.endFrame({}, 1, time);
            while (QueryPerformanceCounter(&now), now.QuadPart < time) Sleep(1);
        }
        const int pictures = shown;
        close[at] = together;
        gs.stopSmooth();
        seen[at++] = pictures;
    }
    CHECK(steps == 240);
    CHECK(seen[0] > 100 && seen[0] < 126);
    CHECK(seen[1] > 200 && seen[1] < 250);
    CHECK(seen[2] > 400);
    CHECK(seen[3] > 75 && seen[3] < 96);
    for (const int i : {0, 1, 3}) CHECK(close[i] < seen[i] / 5);  // not all at once when the step arrives
    if (g_wrong) std::printf("%g %g %g %g por segundo, juntas %g %g %g\n", seen[0], seen[1], seen[2], seen[3], close[0], close[1], close[3]);
}

int main() {
    timeBeginPeriod(1);  // as port/app/window.cpp does
    meshes(), packets(), thread(), limits();
    std::printf(g_wrong ? "ERRADO\n" : "certo\n");
}
"""


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class BetweenTest(unittest.TestCase):
    def test_pieces_and_thread(self):
        with tempfile.TemporaryDirectory() as folder:
            main = Path(folder) / "main.cpp"
            main.write_text(MAIN, encoding="utf-8")
            exe = main.with_suffix(".exe")
            sources = [ROOT / "port/app" / f"{name}.cpp" for name in ("between", "gs_thread")] + [ROOT / "port/graphics" / f"{name}.cpp" for name in ("gs_core", "gs_memory", "gs_mesh", "vu1_interp", "d3d11_backend")]
            subprocess.run([build_port.compiler(), "c++", "-target", "x86-windows-gnu", "-std=c++20", "-O1", "-msse4.1", "-w", "-I", str(ROOT / "port/app"), "-I", str(ROOT / "port/graphics"), str(main), *map(str, sources),
                            "-o", str(exe), *(f"-l{name}" for name in (*build_port.LIBRARIES, "winmm"))], check=True)
            done = subprocess.run([str(exe)], capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=60)
        lines = done.stdout.splitlines()
        self.assertEqual(lines[1:], ["certo"], done.stdout + done.stderr)
        self.assertGreater(int(lines[0].split()[0]), 300)  # a second and a half of steps, on a screen of 300 pictures per second


@unittest.skipUnless((FRAMES / "12" / "state.bin").exists(), "sem os quadros gravados")
class GameTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = build.build(ROOT, OUT, 3, True)[0]

    def pictures(self, scene, every, numbers, *more):
        with tempfile.TemporaryDirectory() as folder:
            done = subprocess.run([str(self.exe), str(FRAMES / scene / "state.bin"), "--frames", str(numbers[-1] + 1), "--every", str(every), "--picture", folder + "/", "--wide", "16:9", "--scale", "2",
                                   "--pad", "0:LSTICK_UP", "--saves", folder, *more], cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=100)
            self.assertEqual(done.returncode, 0, done.stderr)
            return [(Path(folder) / f"{n}_grande.ppm").read_bytes()[16:] for n in numbers], done.stdout

    def test_drawing_again_changes_nothing(self):
        for scene in ("5", "12"):
            usual, once, again = ThreadPoolExecutor(3).map(lambda more: self.pictures(scene, 3, range(0, 13, 3), "--steps", "1", *more)[0], ((), ("--between", "1"), ("--between", "0.3,0.7,1")))
            self.assertTrue(usual == once, scene)
            self.assertTrue(usual == again, scene)

    def test_the_picture_in_between_is_the_one_of_the_game(self):
        """With two steps in each picture, the one halfway against the picture that the game draws after the first step."""
        def error(a, b):
            pairs = list(zip(a[::11], b[::11]))
            return sum(abs(x - y) for x, y in pairs) / len(pairs)

        for scene in ("5", "8", "12"):
            (halfway, report), (jump, _), (steps, _) = ThreadPoolExecutor(3).map(lambda job: self.pictures(scene, *job), (
                (4, (8, 12, 16), "--steps", "2", "--between", "0.5"), (4, (8, 12, 16), "--steps", "2"), (2, (14, 22, 30), "--steps", "1")))
            for i in range(3):  # picture n of two steps is picture 2n - 1 of one, and the one before it is halfway
                self.assertLess(error(halfway[i], steps[i]) * 5, error(jump[i], steps[i]), (scene, i))
            self.assertGreater(float(report.split("pieces, ")[1].split("%")[0].replace(",", ".")), 95)


if __name__ == "__main__":
    unittest.main()
