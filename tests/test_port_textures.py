"""Texture packs (port/textures): the names, the pictures that take the place of the textures, and files that nobody should trust."""
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
import unittest
import zlib
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

FRAMES = ROOT / "local-data/build/game-app/frames"
FRAME = 300  # the pictures come while the game runs: without a window that is less than three seconds
GAME = Path(os.environ.get("JLH_GAME", ROOT / "local-data/build/game-app/game.exe"))

# A screen of 640 x 224 with four textures of 256 colors: "plain", sent as it is; "blocks", sent in 32-bit blocks and with the alpha the other way around, as the
# scenery; "lines", with the lines of the two fields apart, as the images of the HUD; and "letters", like it but without a limit, as the texts.
MAIN = r"""
#include "../textures/packs.hpp"
#include "d3d11_backend.hpp"
#include "gs_core.hpp"
#include "queued_backend.hpp"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <windows.h>
using namespace jlh;
using namespace jlh::gs;

struct Texture { uint32_t at; int width, height; std::vector<uint8_t> texels; std::vector<uint32_t> colors; };

void send(Gs& gs, uint32_t bp, uint32_t bw, uint32_t psm, int width, int height, const void* data, size_t size) {
    gs.write(kBITBLTBUF, uint64_t{bp} << 32 | uint64_t{bw} << 48 | uint64_t{psm} << 56);
    gs.write(kTRXPOS, 0), gs.write(kTRXREG, uint64_t(width) | uint64_t(height) << 32), gs.write(kTRXDIR, 0);
    for (size_t i = 0; i < size; i += 8) {
        uint64_t word;
        std::memcpy(&word, static_cast<const uint8_t*>(data) + i, 8);
        gs.write(kHWREG, word);
    }
}

bool g_sent = false;  // the textures are in the memory already

void use(Gs& gs, const Texture& t, bool inBlocks) {
    if (g_sent) {
    } else if (inBlocks) {  // what the game has on the disc is this
        static Memory memory;
        static Report report;
        static std::unique_ptr<Backend> backend = createD3D11Backend(true, 1);
        static Gs other(memory, *backend, report);
        send(other, t.at, 2, 0x13, t.width, t.height, t.texels.data(), t.texels.size());
        other.sync();
        std::vector<uint32_t> blocks(t.width * t.height / 4);
        for (int y = 0; y < t.height / 2; ++y) memory.readRow(0, t.at, 1, 0, y, t.width / 2, &blocks[y * t.width / 2]);
        send(gs, t.at, 1, 0, t.width / 2, t.height / 2, blocks.data(), 4 * blocks.size());
    } else send(gs, t.at, 1, 0x13, t.width, t.height, t.texels.data(), t.texels.size());
    std::vector<uint32_t> colors(256);
    for (int i = 0; i < 256; ++i) colors[(i & ~0x18) | (i & 8) << 1 | (i & 16) >> 1] = t.colors[i];
    send(gs, 9000, 1, 0, 16, 16, colors.data(), 1024);
    gs.write(kTEXFLUSH, 0);
    gs.write(kTEX0_1, t.at | (inBlocks ? 2ull : 1ull) << 14 | 0x13ull << 20 | 6ull << 26 | 6ull << 30 | 1ull << 34 | 1ull << 35 | 9000ull << 37 | 1ull << 61);
}

void sprite(Gs& gs, int x, int y, int across, int down, int u0, int v0, int u1, int v1) {  // the texels in sixteenths
    gs.write(kUV, u0 | v0 << 16), gs.write(kXYZ2, x * 16 | y * 16 << 16 | 1ull << 32);
    gs.write(kUV, u1 | v1 << 16), gs.write(kXYZ2, (x + across) * 16 | (y + down) * 16 << 16 | 1ull << 32);
}

// Pieces of 8 texels, 5 pixels wide and 3 tall and lying on their side, as the ones of the map of the level.
void mosaic(Gs& gs) {
    for (int i = 0; i < 64; ++i) {
        gs.write(kPRIM, 4 | 1 << 4 | 1 << 6 | 1 << 8);  // another strip
        for (int corner = 0; corner < 4; ++corner) {
            const int right = corner & 1, down = corner >> 1, u = 128 * (i % 8) + 126 * down, v = 128 * (i / 8) + 126 * right;
            gs.write(kUV, u | v << 16), gs.write(kXYZ2, (i % 8 * 5 + right * 5) * 16 | (150 + i / 8 * 3 + down * 3) * 16 << 16 | 1ull << 32);
        }
    }
}

void scene(Gs& gs, const std::vector<Texture>& all) {
    gs.write(kPRMODECONT, 1), gs.write(kFRAME_1, 10ull << 16), gs.write(kZBUF_1, 140ull | 1ull << 32), gs.write(kSCISSOR_1, 639ull << 16 | 223ull << 48);
    gs.write(kXYOFFSET_1, 0), gs.write(kTEST_1, 1ull << 16 | 1ull << 17), gs.write(kTEX1_1, 0), gs.write(kCOLCLAMP, 1), gs.write(kSCANMSK, 0), gs.write(kCLAMP_1, 5);
    gs.write(kPRIM, 6), gs.write(kRGBAQ, 0x80C86432), sprite(gs, 0, 0, 640, 224, 0, 0, 0, 0);  // the background: 50, 100, 200
    gs.write(kRGBAQ, 0x80808080);
    for (size_t i = 0; i < all.size(); ++i) {
        const Texture& t = all[i];
        const int x = 160 * static_cast<int>(i);
        use(gs, t, i == 1);
        if (i == 4) { gs.write(kALPHA_1, 0 | 1 << 2 | 0 << 4 | 1 << 6), mosaic(gs); continue; }
        gs.write(kPRIM, 6 | 1 << 4 | 1 << 6 | 1 << 8);
        gs.write(kALPHA_1, i == 1 ? 1 | 0 << 2 | 0 << 4 | 0 << 6 : 0 | 1 << 2 | 0 << 4 | 1 << 6);  // (Cd - Cs) * As + Cs, or the usual
        if (i < 2) { sprite(gs, x, 0, 2 * t.width, 2 * t.height, 8, 8, t.width * 16 + 8, t.height * 16 + 8); continue; }
        const int height = t.height - 2, half = height / 2;  // two lines are left over
        for (int odd = 0; odd < 2; ++odd) {
            gs.write(kSCANMSK, odd ? 2 : 3);
            const uint64_t first = odd ? half : 0;
            gs.write(kCLAMP_1, i == 2 ? 10 | uint64_t(t.width - 1) << 14 | first << 24 | (first + half - 1) << 34 : 5 | uint64_t(half) << 24 | uint64_t(height) << 34);
            const int v = odd ? half * 16 : 4;
            sprite(gs, x, 0, 4 * t.width, height, 4, v, t.width * 16 + 4, v + height * 8);
        }
        gs.write(kSCANMSK, 0), gs.write(kCLAMP_1, 5);
    }
    gs.flush();
}

struct Any final : textures::Room { bool take(size_t) override { return true; } };

int main(int argc, char** argv) {
    const std::string what = argv[1];
    if (what == "names") {
        for (int i = 2; i < argc; ++i) {
            textures::FileName name;
            const std::string text = argv[i];
            const bool good = textures::parseName(std::wstring(text.begin(), text.end()), name);
            std::printf("%d %08x%08x %08x %d %d\n", good, unsigned(name.pixels >> 32), unsigned(name.pixels), name.colors, name.anyColors, name.dds);
        }
        return 0;
    }
    if (what == "arrange") {  // the setting, then "name:order" of each
        std::vector<textures::Pack> packs(argc - 3);
        for (int i = 3; i < argc; ++i) {
            const std::string text = argv[i];
            packs[i - 3].folder = text.substr(0, text.find(':')), packs[i - 3].order = std::atoi(&text[text.find(':') + 1]);
        }
        std::printf("%s", textures::Packs::chosenText(textures::Packs::arrange(packs, argv[2])).c_str());
        return 0;
    }
    if (what == "read") {
        CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        for (int i = 2; i < argc; ++i) {
            Any room;
            PictureData data;
            const std::string path = argv[i], wrong = textures::readPicture(path, path.ends_with("dds"), room, data);
            if (!wrong.empty()) std::printf("%s\n", wrong.c_str());
            else std::printf("%d x %d, %d, %d\n", data.width, data.height, data.levels, data.format == PictureData::rgba8 ? data.bytes[data.bytes.size() - 4] : -1);
        }
        return 0;
    }
    // draw TEXTURES PACKS LIMIT EXTRACT OUT CHOSEN...: the scene until nothing else comes, with each choice in turn. "CHOICE!FILE" spoils that file first, and "=CHOICE" sends only the colors again.
    std::ifstream in(argv[2], std::ios::binary);
    const std::vector<char> data{std::istreambuf_iterator<char>(in), {}};
    std::vector<Texture> all;
    for (size_t at = 0; at < data.size();) {
        int32_t head[2];
        std::memcpy(head, &data[at], 8), at += 8;
        Texture t{8192 + 128 * uint32_t(all.size()), head[0], head[1], std::vector<uint8_t>(head[0] * head[1]), std::vector<uint32_t>(256)};
        std::memcpy(t.texels.data(), &data[at], t.texels.size()), at += t.texels.size();
        std::memcpy(t.colors.data(), &data[at], 1024), at += 1024;
        all.push_back(std::move(t));
    }
    Memory memory;
    Report report;
    const std::unique_ptr<Backend> backend = queued(createD3D11Backend(true, 1));
    Gs gs{memory, *backend, report};
    textures::Packs packs(*backend, static_cast<size_t>(std::atoi(argv[4])) << 10);
    if (std::strcmp(argv[3], "-")) packs.open(argv[3], argv[7]);
    if (std::strcmp(argv[5], "-")) packs.extractTo(argv[5]);
    if (std::strcmp(argv[3], "-") || std::strcmp(argv[5], "-")) gs.setPictures(&packs);
    for (int i = 7; i < argc; ++i) {
        std::string chosen = argv[i];
        if (const size_t mark = chosen.find('!'); mark != std::string::npos) std::ofstream(chosen.substr(mark + 1)) << "spoiled", chosen.resize(mark);
        if ((g_sent = chosen[0] == '=')) chosen.erase(0, 1);
        packs.choose(chosen);
        for (int turn = 0; turn < 60; ++turn) scene(gs, all), backend->picture(0, 1, 1), Sleep(10);
        const std::vector<uint32_t> picture = gs.picture({0, 0, 10, 0, 0, 640, 224});
        std::ofstream(argv[6] + std::to_string(i - 7), std::ios::binary).write(reinterpret_cast<const char*>(picture.data()), 4 * picture.size());
    }
    packs.finish();
    const auto& s = packs.stats();
    std::printf("%d opened, %d wrong, %d closed, %d written, %d KB\n", int(s.loaded), int(s.bad), int(s.closed), int(s.written), int(s.most >> 10));
    std::fflush(nullptr);
    return 0;
}
"""


def digest(data):  # FNV-1a: what port/textures/README.md promises, done apart from the program
    value = 0xCBF29CE484222325
    for byte in data:
        value = (value ^ byte) * 0x100000001B3 % 2**64
    return value


class Texture:
    def __init__(self, texels, colors):
        self.texels, self.colors = texels.astype(np.uint8), colors.astype(np.uint8)  # colors: alpha up to 128

    @property
    def name(self):
        height, width = self.texels.shape
        pixels = digest(struct.pack("<4H", 0, 0, width, height) + self.texels.tobytes())
        colors = digest(b"".join(bytes([i, *self.colors[i]]) for i in np.unique(self.texels)))
        return f"{pixels:016x}-{(colors ^ colors >> 32) % 2**32:08x}"

    def data(self):
        return struct.pack("<2i", *self.texels.shape[::-1]) + self.texels.tobytes() + self.colors.tobytes()


def textures():
    """The four of the scene, and what each is for who looks at it, with the alpha up to 255."""
    random, out, seen = np.random.default_rng(3), [], []
    for i, (width, height) in enumerate(((64, 64), (64, 64), (32, 24), (32, 24))):
        colors = random.integers(0, 256, (256, 4))
        colors[:, 3] = 128  # opaque
        colors[7, 3] = 0
        real = random.integers(0, 40, (height, width))
        real[:8, :8] = 7
        stored = real.copy()
        if i >= 2:  # the lines of each field in its half, and two that nobody uses
            stored[:11], stored[11:22], real = real[:22:2], real[1:22:2], real[:22]
        picture = colors[real]
        picture[..., 3] = np.where(real == 7, 0, 255)
        if i == 1:
            colors[:, 3] = 128 - colors[:, 3]
        out.append(Texture(stored, colors)), seen.append(picture.astype(np.uint8))
    return out, seen


def png(path, width, height, color, **more):
    path.parent.mkdir(parents=True, exist_ok=True)
    Image.new("RGBA", (width, height), color).save(path, "PNG", **more)


def with_size(data, width, height):
    """The same PNG saying it has another size, with the sum that goes with it."""
    head = b"IHDR" + struct.pack(">2I", width, height) + data[24:29]
    return data[:12] + head + struct.pack(">I", zlib.crc32(head)) + data[33:]


def dds(width, height, kind, blocks, levels=1, dimension=3):
    head = struct.pack("<4s7I44x", b"DDS ", 124, 0x1007, height, width, 0, 0, levels) + struct.pack("<2I4s20x", 32, 4, b"DX10") + struct.pack("<5I", 0x1000, 0, 0, 0, 0)
    return head + struct.pack("<5I", kind, dimension, 0, 1, 0) + blocks


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class PacksTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.folder.cleanup)
        tmp = Path(cls.folder.name)
        (tmp / "main.cpp").write_text(MAIN, encoding="utf-8")
        graphics = ROOT / "port/graphics"
        sources = [*(graphics / f"{name}.cpp" for name in ("gs_core", "gs_memory", "gs_mesh", "d3d11_backend", "queued_backend", "vu1_interp")), *(ROOT / f"port/textures/{name}.cpp" for name in ("packs", "images"))]
        zig, target = build_port.compiler(), ("-target", "x86-windows-gnu", "-O1", "-w")
        subprocess.run([zig, "cc", *target, "-c", str(ROOT / "third_party/recomp-achievements/cjson/cJSON.c"), "-o", str(tmp / "json.o")], check=True)
        subprocess.run([zig, "c++", *target, "-msse4.1", "-mfpmath=sse", "-std=c++20", "-I", str(graphics), str(tmp / "main.cpp"), *map(str, sources), str(tmp / "json.o"), "-o", str(tmp / "t.exe"),
                        *(f"-l{name}" for name in (*build_port.LIBRARIES, "ole32", "windowscodecs"))], check=True)
        cls.textures, cls.seen = textures()
        (tmp / "textures").write_bytes(b"".join(t.data() for t in cls.textures))

    def setUp(self):
        self.count, self.packs = 0, Path(self.folder.name) / self.id().split(".")[-1]

    def ask(self, *arguments):
        done = subprocess.run([str(Path(self.folder.name) / "t.exe"), *map(str, arguments)], capture_output=True, timeout=60)
        self.said = done.stderr.decode("utf-8")
        self.assertEqual(done.returncode, 0, self.said)
        return done.stdout.decode("utf-8").replace("\r", "")

    def draw(self, *chosen, packs=True, limit=1 << 16, extract="-", textures="textures"):
        out = Path(self.folder.name) / "out"
        self.stats = self.ask("draw", Path(self.folder.name) / textures, self.packs if packs else "-", limit, extract, out, *(chosen or ("",))).split("\n")[-2]
        pictures = [np.fromfile(f"{out}{i}", np.uint8).reshape(224, 640, 4)[..., :3].astype(int) for i in range(len(chosen) or 1)]
        return pictures if len(chosen) > 1 else pictures[0]

    def place(self, picture, i):
        """Where the texture `i` is in the scene, one pixel per texel."""
        return picture[:128:2, 160 * i:160 * i + 128:2] if i < 2 else picture[:22, 160 * i:160 * i + 128:4]

    def assertColor(self, picture, i, color, name=""):
        found = self.place(picture, i)[12:, 12:]
        self.assertLessEqual(np.abs(found - np.array(color)).max(), 2, f"{name} {i}: {found[4, 4]}")

    def test_the_names_of_the_files(self):
        good = "0123456789abcdef"
        self.assertEqual(self.ask("names", good + ".png", good.upper() + "-0A0b0c0d.PNG", good + "-0a0b0c0d chest.dds", good + "_wall.png").split("\n")[:-1],
                         [f"1 {good} 00000000 1 0", f"1 {good} 0a0b0c0d 0 0", f"1 {good} 0a0b0c0d 0 1", f"1 {good} 00000000 1 0"])
        wrong = ("wall.png", good[1:] + ".png", good + "0.png", good + "-0a0b.png", good + "-0a0b0c0dd.png", good + ".jpg", good, good + "-.png", "g" + good[1:] + ".png", ".png", "")
        self.assertEqual({line[0] for line in self.ask("names", *wrong).split("\n")[:-1]}, {"0"})

    def test_the_order_of_the_packs(self):
        packs = ("a:5", "b:0", "c:5", "d:1")
        for chosen, expected in (("", "b | d | a | c"), ("c | *a", "b | d | c | *a"), ("*gone | d | c | b | *a", "d | c | b | *a"), (" | || * |c|", "b | d | a | c"), ("d|d|*d", "b | a | c | d")):
            self.assertEqual(self.ask("arrange", chosen, *packs), expected, chosen)

    def test_the_textures_are_written_with_the_names_of_the_packs(self):
        out = Path(self.folder.name) / "written"
        self.draw(packs=False, extract=out)
        self.assertEqual(json.loads((out / "pack.json").read_text())["name"], "My Pack")
        written = {path.stem: path for path in out.glob("*/*.png")}
        self.assertEqual({t.name for t in self.textures}, set(written))
        for i, (texture, seen) in enumerate(zip(self.textures, self.seen)):
            path = written[texture.name]
            self.assertEqual(path.parent.name, ("effects", "scenery", "hud", "hud")[i])
            np.testing.assert_array_equal(np.asarray(Image.open(path)), seen, str(i))
        # What is there may already be the work of someone.
        png(written[self.textures[0].name], 3, 3, (1, 2, 3, 255))
        self.draw(packs=False, extract=out)
        self.assertEqual(Image.open(written[self.textures[0].name]).size, (3, 3))
        self.assertIn("0 written", self.stats)

    def test_pictures_of_any_size_in_their_places(self):
        before = self.draw(packs=False)
        for i, seen in enumerate(self.seen):  # what the scene is without packs
            expected = np.where(seen[..., 3:] > 0, seen[..., :3], (50, 100, 200))
            self.assertLessEqual(np.abs(self.place(before, i) - expected).max(), 2, str(i))
        # A clear corner, and each line of the texture a little lighter than the one above, with the red to the right.
        for i, (texture, (across, down)) in enumerate(zip(self.textures, ((256, 256), (192, 512), (320, 176), (128, 220)))):
            height, width = self.seen[i].shape[:2]
            y, x = np.mgrid[:down, :across]
            picture = np.stack([x * 200 // across, y * 220 // down, np.full_like(x, 60), np.where((x * width // across < 8) & (y * height // down < 8), 0, 255)], 2).astype(np.uint8)
            (self.packs / "one/deep/down").mkdir(parents=True, exist_ok=True)
            Image.fromarray(picture, "RGBA").save(self.packs / f"one/deep/down/{texture.name}.png")
        after = self.draw()
        self.assertIn("4 opened, 0 wrong", self.stats)
        for i, seen in enumerate(self.seen):
            height, width = seen.shape[:2]
            found = self.place(after, i)
            y, x = np.mgrid[:height, :width]
            clear = (x < 7) & (y < 7)
            self.assertLessEqual(np.abs(found[clear] - (50, 100, 200)).max(), 2, str(i))
            whole = (x > 8) | (y > 8)
            for channel, expected in ((0, (x + 0.5) * 200 / width), (1, (y + 0.5) * 220 / height), (2, np.full_like(x, 60))):
                self.assertLess(np.abs(found[..., channel] - expected)[whole].max(), 220 / height * 0.8 + 2, f"{i} {channel}")
        self.assertTrue((after[130:] == before[130:]).all())

    def test_the_pieces_of_a_mosaic_do_not_mix(self):
        """Smaller on the screen than in the image: the levels with fewer points mix each piece with the next ones."""
        colors = np.zeros((256, 4), int)
        colors[:64] = np.random.default_rng(8).integers(0, 2, (64, 4)) * 255
        colors[:, 3] = 128
        texels = np.arange(64).reshape(8, 8).repeat(8, 0).repeat(8, 1)
        texture = Texture(texels, colors)
        (Path(self.folder.name) / "mosaic").write_bytes(b"".join(t.data() for t in (*self.textures, texture)))
        before = self.draw(packs=False, textures="mosaic")[150:174, :40]
        np.testing.assert_array_equal(before[1::3, 2::5], colors[:64, :3].reshape(8, 8, 3))
        for times in (1, 4, 16):
            picture = np.dstack([colors[texels][..., :3], np.full((64, 64), 255)]).astype(np.uint8).repeat(times, 0).repeat(times, 1)
            (self.packs / "one").mkdir(parents=True, exist_ok=True)
            Image.fromarray(picture, "RGBA").save(self.packs / f"one/{texture.name}.png")
            after = self.draw(textures="mosaic")[150:174, :40]
            self.assertIn("1 opened, 0 wrong", self.stats)
            self.assertLessEqual(np.abs(after - before).max(), 2, str(times))

    def test_what_the_tool_makes_looks_the_same(self):
        random = np.random.default_rng(5)
        for texture in self.textures:
            small = Image.fromarray(random.integers(0, 256, (9, 9, 4), np.uint8), "RGBA")
            path = self.packs / f"one/{texture.name}.png"
            path.parent.mkdir(parents=True, exist_ok=True)
            small.resize((256, 256), Image.BICUBIC).save(path)
        expected = self.draw()
        subprocess.run([str(build_port.build_tool("pack_tool")), str(self.packs / "one")], check=True, capture_output=True, timeout=60)
        found = self.draw("*one | one-pack")
        self.assertIn("4 opened, 0 wrong", self.stats)
        self.assertLess(np.abs(found - expected).max(), 24)
        self.assertLess(np.abs(found - expected).mean(), 1)
        self.assertGreater(np.abs(found - self.draw(packs=False)).mean(), 5)

    def test_two_packs_and_live_changes(self):
        plain, blocks, lines, letters = (t.name for t in self.textures)
        red, green, blue, white = (255, 0, 0, 255), (0, 255, 0, 255), (0, 0, 255, 255), (255, 255, 255, 255)
        png(self.packs / f"a/{plain[:16]}.png", 64, 64, red), png(self.packs / f"a/{blocks}.png", 16, 16, red), png(self.packs / f"a/{plain[:16]}-00000000.png", 8, 8, white)
        png(self.packs / f"b/{plain[:16]} any.png", 8, 8, white), png(self.packs / f"b/{plain}.png", 32, 128, green), png(self.packs / f"b/{lines}.png", 40, 40, blue)
        top, other, off, none = self.draw("a | b", "b | a", "*b | a", "*b | *a")
        np.testing.assert_array_equal(self.draw("*b | *a", "=a | b")[1], top)  # what came while all of them were off
        before = self.draw(packs=False)
        for name, picture, colors in (("a | b", top, (red, red, blue)), ("b | a", other, (green, red, blue)), ("*b | a", off, (red, red, None))):
            for i, color in enumerate(colors):
                if color:
                    self.assertColor(picture, i, color[:3], name)
                else:
                    np.testing.assert_array_equal(self.place(picture, i), self.place(before, i))
            np.testing.assert_array_equal(self.place(picture, 3), self.place(before, 3))
        np.testing.assert_array_equal(none, before)

    def test_hostile_files(self):
        plain, blocks, lines, letters = (t.name for t in self.textures)
        folder = self.packs / "bad"
        good = Path(self.folder.name) / "good.png"
        png(good, 64, 64, (9, 8, 7, 200))
        data = good.read_bytes()
        block = b"\x20" + bytes(15)
        cases = {
            "good.png": (data, "64 x 64, 7, 9"), "cut.png": (data[:-40], "PNG cut short or damaged"), "changed.png": (data[:60] + bytes([data[60] ^ 1]) + data[61:], "PNG cut short or damaged"), "endless.png": (data[:33] + struct.pack(">I", 2**32 - 8) + data[37:], "PNG cut short or damaged"), "short.png": (data[:20], "the file was cut short"), "empty.png": (b"", "the file was cut short"),
            "text.png": (b"<html>not here</html>" * 9, "it is not a PNG"), "huge.png": (with_size(data, 60000, 60000), "size 60000 x 60000; the largest is 4096 on each side"),
            "negative.png": (with_size(data, 2**32 - 1, 1), "size 4294967295 x 1; the largest is 4096 on each side"), "none.png": (with_size(data, 0, 64), "size 0 x 64; the largest is 4096 on each side"),
            "wide.png": (with_size(data, 4096, 4096)[:-12], "PNG cut short or damaged"), "good.dds": (dds(8, 4, 98, block * 2), "8 x 4, 1, -1"), "levels.dds": (dds(8, 8, 77, block * 6, 3), "8 x 8, 3, -1"),
            "cut.dds": (dds(64, 64, 98, block), "the file was cut short"), "deep.dds": (dds(8, 8, 98, block * 9, 4000000000), "DDS with too many levels"), "size.dds": (dds(2**31, 4, 98, block), f"size {2**31} x 4; the largest is 4096 on each side"),
            "odd.dds": (dds(6, 4, 98, block * 2), "the sides of a DDS are multiples of 4"), "format.dds": (dds(8, 4, 28, block * 2), "DDS in another format; use BC7, BC3 or BC1"),
            "volume.dds": (dds(8, 4, 98, block * 2, dimension=4), "the DDS is not a plain image"), "old.dds": (b"DDS " + bytes(200), "it is not a DDS with the DX10 header")}
        for name, (content, _) in cases.items():
            (Path(self.folder.name) / name).write_bytes(content)
        said = self.ask("read", *(Path(self.folder.name) / name for name in cases)).split("\n")[:-1]
        self.assertEqual(dict(zip(cases, said)), {name: expected for name, (_, expected) in cases.items()})

        # In a pack: the one below takes the place of the wrong one, and without it the texture of the game stays. The rest goes on.
        folder.mkdir(parents=True)
        (folder / f"{plain}.png").write_bytes(data[:-40]), (folder / f"{blocks}.png").write_bytes(cases["huge.png"][0])
        png(folder / f"{lines}.png", 16, 16, (255, 0, 0, 255))
        (folder / f"{letters}.dds").write_bytes(dds(16, 8, 71, struct.pack("<2HI", 0x07E0, 0x07E0, 0) * 8))  # green, in blocks
        (folder / "pack.json").write_text("[" * 60000), (folder / "0123456789abcdef.png").mkdir()
        png(self.packs / f"below/{plain}.png", 16, 16, (0, 255, 0, 255))
        (self.packs / "below/pack.json").write_text(json.dumps({"name": "Text\x1b[2J ação " + "x" * 5000, "author": 3, "version": None, "order": 1e300}))
        big = self.packs / "big/pack.json"
        big.parent.mkdir(), big.write_text(" " * 100000)
        after, before = self.draw("bad | below"), None
        self.assertIn("3 opened, 2 wrong", self.stats)
        for words in (f"{plain}.png ignored: PNG cut short or damaged", f"{blocks}.png ignored: size 60000", "bad/pack.json is not clear", "big/pack.json is too large"):
            self.assertIn(words, self.said)
        self.assertEqual(self.said.count("ignored"), 2)  # once each
        before = self.draw(packs=False)
        self.assertColor(after, 0, (0, 255, 0)), self.assertColor(after, 2, (255, 0, 0)), self.assertColor(after, 3, (0, 255, 0))
        np.testing.assert_array_equal(self.place(after, 1), self.place(before, 1))

    def test_a_link_to_another_folder_is_not_followed(self):
        outside = Path(self.folder.name) / "outside"
        png(outside / f"{self.textures[0].name}.png", 16, 16, (255, 0, 0, 255))
        (self.packs / "real").mkdir(parents=True)
        for link in (self.packs / "real/link", self.packs / "whole"):
            subprocess.run(["cmd", "/c", "mklink", "/J", str(link), str(outside)], check=True, capture_output=True)
        after = self.draw()
        for link in (self.packs / "real/link", self.packs / "whole"):
            link.rmdir()
        self.assertIn("0 opened", self.stats)
        np.testing.assert_array_equal(after, self.draw(packs=False))

    def test_the_limit_of_memory(self):
        plain, blocks, lines, letters = (t.name for t in self.textures)
        png(self.packs / f"a/{plain}.png", 512, 512, (255, 0, 0, 255))  # 1366 KB with the smaller levels
        png(self.packs / f"a/{lines}.png", 1024, 1024, (255, 0, 0, 255))  # 5462 KB
        after = self.draw(limit=2000)
        self.assertColor(after, 0, (255, 0, 0))
        np.testing.assert_array_equal(self.place(after, 2), self.place(self.draw(packs=False), 2))
        after = self.draw(limit=2000)
        self.assertRegex(self.stats, "^1 opened, 0 wrong, 0 closed, 0 written, 136. KB$")
        self.assertEqual(self.said.count("go past the limit of 1 MB"), 1)
        # A pack that is turned off gives its place to the other.
        png(self.packs / f"b/{blocks}.png", 512, 512, (0, 0, 255, 255))
        _, second = self.draw("a | *b", "*a | b", limit=2000)
        self.assertColor(second, 1, (0, 0, 255))
        self.assertRegex(self.stats, "^2 opened, .* 136. KB$")
        # One that is opened, turned off, and no longer good when it is asked for again gives back only what it took.
        png(self.packs / f"c/{lines}.png", 64, 64, (0, 0, 255, 255))
        last = self.draw("a | *b | *c", "*a | *b | *c", f"a | *b | *c!{self.packs / f'a/{plain}.png'}", "*a | *b | c", limit=2000)[-1]
        self.assertColor(last, 2, (0, 0, 255))
        self.assertRegex(self.stats, "^2 opened, 1 wrong, ")


@unittest.skipUnless(GAME.exists() and (FRAMES / "5/state.bin").exists(), "sem o jogo construído ou sem os quadros gravados")
class GameTest(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.folder = Path(temporary.name)

    def play(self, scene, frames, *more):
        done = subprocess.run([str(GAME), str(FRAMES / scene / "state.bin"), "--frames", str(frames + 1), "--every", str(frames), "--scale", "2", "--picture", f"{self.folder}/", "--saves", str(self.folder / "saves"),
                               "--options", f"{self.folder}/", *map(str, more)], cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=100)
        self.assertEqual(done.returncode, 0, done.stderr[-500:])
        self.said = done.stdout + done.stderr
        return np.asarray(Image.open(self.folder / f"{frames}_grande.ppm").convert("RGB")).astype(int)

    def test_from_the_game_to_a_pack_and_back(self):
        written, packs = self.folder / "written", self.folder / "textures"
        before = self.play("5", FRAME)
        np.testing.assert_array_equal(self.play("5", FRAME, "--extract", written), before)  # who only takes changes nothing
        files = {kind: sorted((written / kind).glob("*.png")) for kind in ("hud", "scenery", "characters", "effects")}
        self.assertGreater(len(files["scenery"]), 80)
        for kind in ("hud", "characters"):
            self.assertGreater(len(files[kind]), 5, kind)
        # The same, larger: the game goes on as it was. The scenery in blue and the HUD in yellow: each in its place.
        for kind, color in (("scenery", (0, 0, 255)), ("hud", (255, 255, 0)), ("characters", None)):
            for path in files[kind]:
                with Image.open(path) as image:
                    larger = image.convert("RGBA").resize((image.width * 2, image.height * 2), Image.NEAREST)
                for name, tint in (("same", None), ("colors", color)):
                    if name == "colors" and not tint:
                        continue
                    picture = larger
                    if tint:
                        picture = Image.new("RGBA", larger.size, tint)
                        picture.putalpha(larger.getchannel("A"))
                    (packs / name / kind).mkdir(parents=True, exist_ok=True)
                    picture.save(packs / name / kind / path.name, compress_level=1)
        same = self.play("5", FRAME, "--textures", packs, "--packs", "*colors | same")
        self.assertLess(np.abs(same - before).mean(), 4)
        self.assertGreater(int(re.search(r"textures: (\d+) images opened, 0 ignored", self.said)[1]), 100)
        broken = files["scenery"][0].name
        (packs / "colors/scenery" / broken).write_bytes(b"\x89PNG\r\n\x1a\n broken")
        after = self.play("5", FRAME, "--textures", packs, "--packs", "colors | *same")
        self.assertIn(f"{broken} ignored: the file was cut short", self.said)
        self.assertIn("1 ignored", self.said)
        self.assertGreater(((after[200:, :, 2] > 230) & (after[200:, :, 0] < 60)).mean(), 0.5)  # the ground
        portrait = after[50:86, 125:200]
        self.assertGreater(((portrait[..., 0] > 200) & (portrait[..., 1] > 200)).mean(), 0.9)

    @unittest.skipUnless((FRAMES / "2/state.bin").exists(), "sem os quadros gravados")
    def test_the_letters_with_their_lines_in_order(self):
        """The font is sent with 132 lines and has 130: port/app/text.c says it. Each line of a letter is much like the next one."""
        self.play("2", 20, "--extract", self.folder / "written")
        fonts = [np.asarray(image)[..., 3].astype(int) for image in map(Image.open, (self.folder / "written/hud").glob("*.png")) if image.size == (256, 130)]
        self.assertEqual(len(fonts), 1)
        self.assertLess(np.abs(np.diff(fonts[0], axis=0)).mean(), 0.7 * np.abs(fonts[0][2:] - fonts[0][:-2]).mean())

    @unittest.skipUnless((FRAMES / "0/state.bin").exists(), "sem os quadros gravados")
    def test_the_page_of_the_menu(self):
        packs = self.folder / "textures"
        for name in ("one", "two"):
            (packs / name).mkdir(parents=True)
            (packs / name / "pack.json").write_text(json.dumps({"name": f"The {name}", "author": "Somebody", "version": "2"}))

        def menu(steps, *more):
            time, script = 47, ["3:START", "7:"]
            for step in ("DOWN DOWN DOWN CROSS 40 CROSS UP CROSS " + steps).split():
                if step.isdigit():
                    time += int(step)
                    continue
                script += [f"{time}:{step}", f"{time + 4}:"]
                time += 14
            picture = self.play("0", time, "--textures", packs, "--pad", " ".join(script), *more)
            settings = self.folder / "settings.txt"
            found = re.findall("^texture_packs =(.*)$", settings.read_text(encoding="utf-8"), re.M) if settings.exists() else []
            settings.unlink(missing_ok=True)
            return picture, found

        pages = {steps: menu(steps)[0] for steps in ("14", "RIGHT 14", "DOWN 14", "CROSS 14")}
        self.assertEqual(len({page.tobytes() for page in pages.values()}), 4)
        # On and off at once: the letters and the rest of the screen in red, or as if the pack had never been there.
        plain = menu("114", "--extract", self.folder / "written")[0]
        for path in (self.folder / "written/hud").glob("*.png"):
            with Image.open(path) as image:
                red = Image.new("RGBA", image.size, (255, 0, 0))
                red.putalpha(image.convert("RGBA").getchannel("A"))
            red.save(packs / "one" / path.name)
        red, off, never = menu("114")[0], menu("RIGHT 100")[0], menu("DOWN UP 86", "--packs", "*one | two")[0]
        np.testing.assert_array_equal(off, never)
        self.assertGreater((np.abs(red - plain).max(axis=2) > 60).mean(), 0.01)
        self.assertGreater((np.abs(red - off).max(axis=2) > 60).mean(), 0.01)
        # Turned on with all of them off since the start.
        np.testing.assert_array_equal(menu("RIGHT 100", "--packs", "*one | *two")[0], menu("DOWN UP 86", "--packs", "one | *two")[0])
        self.assertEqual(menu("RIGHT TRIANGLE TRIANGLE TRIANGLE 14")[1], [" *one | two"])
        self.assertEqual(menu("RIGHT DOWN CROSS UP CROSS TRIANGLE TRIANGLE TRIANGLE 14")[1], [" two | *one"])
        self.assertEqual(menu("CROSS UP CROSS LEFT TRIANGLE TRIANGLE TRIANGLE 14", "--packs", "two | one")[1], [" *two | one"])


if __name__ == "__main__":
    unittest.main()
