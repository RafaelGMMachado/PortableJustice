"""What only the PSP version has: its files in the format of the PS2 (port/app/psp.cpp), and the two heroes in the shop, on the choice of heroes and in a level."""
import collections
import os
import struct
import subprocess
import sys
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

GAME = Path(os.environ.get("JLH_GAME", ROOT / "local-data/build/game-app/game.exe"))
SOURCE = Path(os.environ.get("JLH_PSP_SOURCE", ROOT / "port/app/psp.cpp"))
DISC = ROOT / "local-data/extracted-run1"
PSP = Path(os.environ.get("JLH_PSP", "sem"))  # the user's own disc of the PSP version: the image, or the folder that has PSP_GAME
MAIN = """
#include <cstdio>
#include <fstream>
#include <iterator>
#include <stdexcept>
int main(int, char** names) {
    std::ifstream in(names[1], std::ios::binary);
    try {
        const auto out = jlh::app::lumpFromPsp({std::istreambuf_iterator<char>(in), {}});
        std::ofstream(names[2], std::ios::binary).write(reinterpret_cast<const char*>(out.data()), out.size());
    } catch (const std::runtime_error& error) {
        return std::printf("%s", error.what()), 1;
    }
}
"""


def pack(files):
    names, body, table = b"", b"", b""
    start = 16 + 12 * len(files)
    first = -(-(start + sum(len(n) + 1 for n in files)) // 128) * 128
    for name, data in files.items():
        table += struct.pack("<3I", start + len(names), first + len(body), len(data))
        names += name.encode() + b"\0"
        body += data.ljust(-(-len(data) // 128) * 128, b"\0")
    return (struct.pack("<I", len(files)) + table + bytes(12) + names).ljust(first, b"\0") + body


def unpack(lump):
    out = {}
    for i in range(struct.unpack_from("<I", lump)[0]):
        name, at, size = struct.unpack_from("<3I", lump, 4 + 12 * i)
        out[lump[name:lump.index(b"\0", name)].decode()] = lump[at:at + size]
    return out


# --- both formats, read on their own ------------------------------------------------------------

def texture_psp(data):
    w, h, _, _, _, _, colors = struct.unpack_from("<2H4BH", data)
    stride, lines = -(-((w + 1) // 2) // 16) * 16, -(-h // 8) * 8
    blocks = np.frombuffer(data, np.uint8, stride * lines, colors + 64).reshape(lines // 8, stride // 16, 8, 16)
    rows = blocks.transpose(0, 2, 1, 3).reshape(lines, stride)
    palette = np.frombuffer(data, np.uint8, 64, colors).reshape(16, 4)
    return palette[np.stack([rows & 15, rows >> 4], 2).reshape(lines, -1)[:h, :w]]


def texture_ps2(data):
    w, h = struct.unpack_from("<2H", data)
    across, down = struct.unpack_from("<2I", data, 0x140)
    rows = np.frombuffer(data, np.uint8, across * down // 2, 0x170).reshape(down, across // 2)
    palette = np.frombuffer(data, np.uint8, 64, 0xE0).reshape(16, 4).copy()
    palette[:, 3] = 255 - np.minimum(palette[:, 3].astype(int) * 255 // 128, 255)  # there 0 is opaque
    return palette[np.stack([rows & 15, rows >> 4], 2).reshape(down, across)[:h, :w]]


def parts(model):
    count = (model[0x4A] + 1) * max(1, struct.unpack_from("<b", model, 0x64)[0])
    return struct.unpack_from(f"<{count}I", model, 0x68)


def strips_psp(model, size):
    """Lists of (position, texture point, {bone: share}, drawn?)."""
    for at in parts(model)[:-1]:
        vertices, commands, length = struct.unpack_from("<3I", model, at)
        vertex, command, bones, place, kind = at + vertices, at + commands, {}, 0, 0
        while command < at + commands + length:
            word, command = struct.unpack_from("<I", model, command)[0], command + 4
            code, value = word >> 24, word & 0xFFFFFF
            if code in (0, 11):
                break
            if code == 0x12:
                kind = value
            elif code == 0x2A:
                place = value // 12
            elif code == 0x0A:
                bones[place] = (value & 0xFFFF) // 0x38
            elif code == 4:
                n = (kind >> 14 & 7) + 1 if kind & 0x600 else 0
                strip = []
                for _ in range(value & 0xFFFF):
                    after = vertex + (n + 1) // 2 * 2
                    share = collections.Counter()
                    for i in range(n):
                        share[bones[i]] += model[vertex + i]
                    total = sum(share.values())
                    u, v = struct.unpack_from("<2H", model, after)
                    strip.append((struct.unpack_from("<3h", model, after + 8), (u / 32768 * size[0], v / 32768 * size[1]), {b: x / total for b, x in share.items() if x} or {0: 1.0}))
                    vertex = after + 14
                yield [(*x, i > 1) for i, x in enumerate(strip)]


SIZES = {0x69: 6, 0x6A: 3, 0x6E: 4, 0x6D: 8, 0x6C: 16, 0x65: 4}


def strips_ps2(model, check=None):
    first, *_, end = parts(model)
    at, memory, count = first, {}, 0
    while at < end:
        word, at = struct.unpack_from("<I", model, at)[0], at + 4
        code, number, address = word >> 24, word >> 16 & 255, word & 0x3FF
        if code in SIZES:
            memory[address] = (number, model[at:at + number * SIZES[code]])
            at += -(-number * SIZES[code] // 4) * 4
        elif code == 4:
            memory, count = {}, word & 0xFFFF
        elif word == 0x14000042:
            if check:
                check.assertLessEqual(max(k + n for k, (n, _) in memory.items() if k < 0x81), 0x81)
                check.assertLessEqual(memory[0x81][0], 83)
            positions = [struct.unpack_from("<3h", memory[0][1], 6 * i) for i in range(count)]
            rows = [struct.unpack_from("<3H", memory[2 * count][1], 6 * i) for i in range(count + 2)]
            number, data = memory[3 * count + 2]
            if check:
                check.assertEqual(data[-1], 255)  # what ends the list
            bones, i = [], 0
            while len(bones) < count:
                a, x, b, y = data[4 * i:4 * i + 4]
                i += 1
                if b == 255:
                    bones += [{a // 4: 1.0}] * y
                    continue
                share = {a // 4: x / 255, b // 4: y / 255}
                if x + y < 255:
                    a, x, b, y = data[4 * i:4 * i + 4]
                    i += 1
                    share[a // 4] = x / 255
                    if b != 255:
                        share[b // 4] = y / 255
                if check:
                    check.assertAlmostEqual(sum(share.values()), 1)
                bones.append(share)
            slots = {}
            for row, (own, source, copy) in enumerate(rows):
                if row > 2 and source & 0x7FFF != copy & 0x7FFF:  # only of what is already there
                    slots[(copy & 0x7FFF) // 3] = (slots[(source & 0x7FFF) // 3][0], copy >> 15)
                if row >= 2:
                    slots[(own & 0x7FFF) // 3] = (row - 2, own >> 15)
            _, more = memory[3 * count + 2 + number]
            for i in range(struct.unpack_from("<H", more)[0]):
                for source, copy in (struct.unpack_from("<2H", more, 8 + 8 * i), struct.unpack_from("<2H", more, 12 + 8 * i)):
                    slots[(copy & 0x7FFF) // 3] = (slots[(source & 0x7FFF) // 3][0], copy >> 15)
            points = memory[0x81]
            yield [(positions[slots[i][0]], struct.unpack_from("<2h", points[1], 4 * i), bones[slots[i][0]], not slots[i][1]) for i in range(points[0])]


def triangles(strips, scale):
    found, bones = collections.Counter(), collections.defaultdict(list)
    for strip in strips:
        for i in range(2, len(strip)):
            three = strip[i - 2:i + 1]
            if three[2][3] and len({v[0] for v in three}) == 3:
                found[tuple(sorted((v[0], tuple(round(c * scale) for c in v[1])) for v in three))] += 1
                for v in three:
                    if v[2] not in bones[v[0]]:
                        bones[v[0]].append(v[2])
    return found, bones


# --- a model of no game -------------------------------------------------------------------------

def sample_texture(w, h):
    stride, lines = -(-((w + 1) // 2) // 16) * 16, -(-h // 8) * 8
    colors = bytes(c for i in range(16) for c in (i * 16, 255 - i * 9, i * 5, 255 if i % 3 else 0))
    pixels = bytes((i * 37 + i // 251) & 255 for i in range(stride * lines))
    return struct.pack("<2H4BHI", w, h, 0x10, 0x20, w.bit_length(), h.bit_length(), 16, 0).ljust(16, b"\0")[:16] + colors + pixels


def sample_model(spheres=50, strips=10):
    vertices, commands = b"", struct.pack("<I", 0x12000322 | 2 << 14)
    for bone in range(3):
        commands += struct.pack("<2I", 0x2A000000 | bone * 12, 0x0A080000 | (bone + 1) * 0x38)
    for strip in range(strips):
        length = 3 + strip * 9 if strip < 9 else 200
        commands += struct.pack("<I", 0x04040000 | length)
        for i in range(length):
            weights = (128, 0, 0) if i % 5 < 3 else (70, 58, 0) if i % 5 == 3 else (43, 42, 43)  # 86 + 84 + 86 of 255
            place = i if strip < 9 else i % 7 - (i % 41 == 40)  # the last one goes over the same few, and at times stays where it was
            vertices += bytes(weights if strip < 9 else (128, 0, 0)) + b"\0" + struct.pack("<2H3bx3h", i * 311 % 32768, strip * 2999, place % 100, 50, -20, (place // 2) * 30 - (strip % 2) * 7, (place % 2) * 40 + strip * 25, place * place % 91 + strip)
    commands += struct.pack("<I", 0x0B000000)
    vertices += bytes(-len(vertices) % 16)
    part = struct.pack("<4I", 16, 16 + len(vertices), len(commands), 0) + vertices + commands
    head = bytearray(0x80)
    head[8:12] = b"PSP\0"
    head[0x4A], head[0x64] = 1, 1
    struct.pack_into("<H", head, 0x60, 8)
    head += struct.pack("<I", spheres) + b"".join(struct.pack("<5h", i, -i, 2 * i, i % 20, 30 + i) for i in range(spheres))
    head += bytes(-len(head) % 128)
    struct.pack_into("<2I", head, 0x68, len(head), len(head) + len(part))
    return bytes(head) + part


@unittest.skipUnless(build_port.compiler(), "sem o zig")
class ConverterTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = tempfile.TemporaryDirectory(ignore_cleanup_errors=True)
        cls.addClassCleanup(cls.folder.cleanup)
        cls.tool = Path(cls.folder.name) / "psp.exe"
        main = Path(cls.folder.name) / "main.cpp"
        main.write_text(f'#include "{(ROOT / "port/app/psp.hpp").as_posix()}"\n{MAIN}', encoding="utf-8")
        subprocess.run([build_port.compiler(), "c++", "-target", build_port.TARGET, "-std=c++20", "-O2", "-I", str(ROOT / "port/app"), str(main), str(SOURCE), "-o", str(cls.tool)], check=True, capture_output=True, timeout=110)

    def convert(self, lump):
        with tempfile.TemporaryDirectory() as tmp:
            (Path(tmp) / "in").write_bytes(lump)
            done = subprocess.run([str(self.tool), f"{tmp}/in", f"{tmp}/out"], capture_output=True, timeout=30)
            return (done.returncode, done.stdout.decode()) if done.returncode else (0, (Path(tmp) / "out").read_bytes())

    def same(self, name, before, after, size):
        self.assertEqual(after[8:12], b"PS2\0")
        (wanted, wanted_bones), (found, bones) = triangles(strips_psp(before, size), 16), triangles(strips_ps2(after, self), 1)
        self.assertGreater(len(wanted), 50)
        self.assertEqual(sum(wanted.values()), sum(found.values()), name)
        # Half a step in the texture may go to either side.
        near = collections.Counter({tuple(v[0] for v in t): 0 for t in wanted})
        for t, n in wanted.items():
            near[tuple(v[0] for v in t)] += n
        for t, n in found.items():
            near[tuple(v[0] for v in t)] -= n
        self.assertFalse([t for t, n in near.items() if n], name)
        self.assertLess(sum((wanted - found).values()), 0.12 * sum(wanted.values()), name)
        for position, options in bones.items():
            for share in options:
                self.assertTrue(any(all(abs(share.get(b, 0) - other.get(b, 0)) < 0.02 for b in {*share, *other}) for other in wanted_bones[position]), (name, position, share))

    def test_no_game(self):
        files = {"thing.tex": sample_texture(100, 60), "thing.vif": sample_model(), "sound.vag": b"unchanged" * 30}
        code, out = self.convert(pack(files))
        self.assertEqual(code, 0, out)
        out = unpack(out)
        self.assertEqual(list(out), list(files))
        self.assertEqual(out["sound.vag"], files["sound.vag"])
        np.testing.assert_array_equal(texture_ps2(out["thing.tex"]), texture_psp(files["thing.tex"]))
        self.same("thing", files["thing.vif"], out["thing.vif"], (100, 60))
        # The spheres of the shadow: 45 to a pack, in two places by turns.
        quads, count = struct.unpack_from("<2I", out["thing.vif"], 0x80)
        first, second = struct.unpack_from("<I", out["thing.vif"], 0x94)[0], struct.unpack_from("<I", out["thing.vif"], 0x94 + 4 + 46 * 8 + 4)[0]
        self.assertEqual((count, first, second), (50, 0x6D2E0200, 0x6D060300))
        self.assertEqual(struct.unpack_from("<3h2B", out["thing.vif"], 0x94 + 4 + 8 * 4), (3, -3, 6, 3, 33))
        self.assertEqual(struct.unpack_from("<3h2B", out["thing.vif"], 0x94 + 4 + 46 * 8 + 4 + 4 + 8), (45, -45, 90, 5, 75))

    def test_a_cape_is_one_block_to_a_strip(self):
        code, out = self.convert(pack({"cape8.tex": sample_texture(64, 64), "cape8.vif": sample_model(0, 3)}))
        self.assertEqual(code, 0, out)
        blocks = list(strips_ps2(unpack(out)["cape8.vif"]))
        self.assertEqual(len(blocks), 3)
        # The normals of the cloth go the other way.
        normals = []
        for name in ("cape8", "thing"):
            _, out = self.convert(pack({f"{name}.tex": sample_texture(64, 64), f"{name}.vif": sample_model(0, 1)}))
            model = unpack(out)[f"{name}.vif"]
            at = parts(model)[0]
            normals.append(struct.unpack_from("<3b", model, at + 4 + 4 + 20 + 4))  # after the count and the three positions
        self.assertEqual(normals, [(0, -119, 48), (0, 119, -48)])

    def test_what_is_wrong(self):
        whole = pack({"thing.tex": sample_texture(100, 60), "thing.vif": sample_model()})
        for lump, message in ((b"", "ends too soon"), (whole[:3000], "ends too soon"), (pack({"thing.vif": sample_model()}), "without a texture"),
                              (pack({"thing.tex": b"\1\0\1\0\3\3\3\3".ljust(200, b"\0")}), "another format")):
            code, text = self.convert(lump)
            self.assertEqual(code, 1)
            self.assertIn(message, text)

    @unittest.skipUnless((PSP / "PSP_GAME/USRDIR").is_dir(), "sem a pasta do disco de PSP em JLH_PSP")
    def test_the_two_heroes(self):
        for hero in ("BCANARY", "SUPERGRL"):
            lump = (PSP / "PSP_GAME/USRDIR" / f"{hero}.LMP").read_bytes()
            code, out = self.convert(lump)
            self.assertEqual(code, 0, out)
            before, after = unpack(lump), unpack(out)
            for name, data in before.items():
                if name.endswith(".tex"):
                    np.testing.assert_array_equal(texture_ps2(after[name])[..., :3], texture_psp(data)[..., :3])
                elif name.endswith(".vif"):
                    self.same(name, data, after[name], struct.unpack_from("<2H", before[name[:-4] + ".tex"]))
                else:
                    self.assertEqual(after[name], data, name)


NEW = "200:CROSS 206: " + " ".join(f"{i}:CROSS {i + 6}:" for i in range(320, 2300, 60)) + " "
READY = "4260:CROSS 4266: 4400:CROSS 4406: 4560:CROSS 4566: 4720:CROSS 4726: "  # the first two heroes, and into the level
CHOOSE = " ".join(f"{i}:DOWN {i + 6}:" for i in (4760, 4790, 4820, 4850)) + " 4880:RIGHT 4886: 4940:CROSS 4946: 5000:LEFT 5006: 5030:LEFT 5036: 5090:CROSS 5096: 5170:CROSS 5176:"
SHOP = "5410:SELECT 5414: 5490:RIGHT 5494: 5560:RIGHT 5564: 5630:RIGHT 5634: 5700:CROSS 5704: " + " ".join(f"{i}:DOWN {i + 5}:" for i in range(5730, 6011, 14)) \
    + " 6040:CIRCLE 6045: 6100:DOWN 6105: 6130:CIRCLE 6135: 6200:TRIANGLE 6204: 6270:TRIANGLE 6274:"
ALL = " ".join(f"{2350 + i}:1C0070({i:X},1)" for i in range(1, 24))  # the game's own purchase of each thing in the shop


@unittest.skipUnless(GAME.exists() and DISC.is_dir(), "sem o jogo construído ou sem o disco")
class HeroesTest(unittest.TestCase):
    def play(self, frames, pad, steps, *more):
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
            done = subprocess.run([str(GAME), "-", "--disc", str(DISC), "--saves", tmp, "--frames", str(frames), "--levels", "2400:e9l1", "--pad", NEW + pad, "--do", steps, "--dump", f"{tmp}/ram", *more],
                                  cwd=ROOT, capture_output=True, timeout=115)
            ram = Path(tmp, "ram")
            return done.returncode, (done.stdout + done.stderr).decode("utf-8", "replace"), ram.read_bytes() if ram.exists() else b""

    @unittest.skipUnless(PSP.exists(), "sem o disco de PSP em JLH_PSP")
    def test_bought_and_chosen(self):
        extras = ("--extras", str(PSP))
        with ThreadPoolExecutor(2) as pool:
            shop = pool.submit(self.play, 6361, READY + SHOP, "5200:111260(0,C8)", *extras)  # 200 shields
            level = pool.submit(self.play, 5761, CHOOSE, ALL, *extras)
        with self.subTest("shop"):
            code, text, ram = shop.result()
            self.assertEqual(code, 0, text[-800:])
            self.assertEqual(list(ram[0x2A63E8:0x2A63FF]), [0] * 21 + [1, 1])
            self.assertEqual([ram[0x2A5CE0 + 0x78 * hero] for hero in range(15)], [0] * 7 + [1] * 6 + [0, 0])
            self.assertEqual(struct.unpack_from("<2H", ram, 0x475DD0), (0x2A, 200 - 2 * 95))
        with self.subTest("level"):
            code, text, ram = level.result()
            self.assertEqual(code, 0, text[-800:])
            self.assertIn("Level loaded e9l1", text)
            self.assertTrue(all(struct.unpack_from("<15I", ram, 0x3BFF80)[7:]))
            self.assertEqual(struct.unpack_from("<i12xi", ram, 0x3BFEC0), (13, 0))  # Supergirl and Superman

    @unittest.skipUnless(PSP.exists(), "sem o disco de PSP em JLH_PSP")
    def test_what_is_behind_the_scream(self):
        """A hundred copies of the picture are laid there. The background must be neither darkened nor blurred, and must still move."""
        looks = []
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
            pad = NEW + READY + "5540:L1 5545:L1,SQUARE 5555:L1 5560:"
            hero = " ".join(f"{i}:4BFF20=E/4BFF30=0" for i in range(4721, 4736))  # Black Canary and Superman's partner
            done = subprocess.run([str(GAME), "-", "--disc", str(DISC), "--extras", str(PSP), "--saves", tmp, "--frames", "5581", "--levels", "2400:e9l1", "--pad", pad, "--do", hero,
                                   "--scale", "1", "--fine", "1", "--every", "20", "--picture", f"{tmp}/"], cwd=ROOT, capture_output=True, timeout=115)
            self.assertEqual(done.returncode, 0, done.stderr[-500:])
            for frame in (5540, 5580):
                with open(f"{tmp}/{frame}.ppm", "rb") as file:
                    self.assertEqual(file.read(15), b"P6\n640 448\n255\n")
                    looks.append(np.frombuffer(file.read(), np.uint8).reshape(448, 640, 3)[168:212, 333:352].mean(2))
        light = [look.mean() for look in looks]
        detail = [np.abs(np.diff(look, axis=0)).mean() + np.abs(np.diff(look, axis=1)).mean() for look in looks]
        self.assertGreater(light[1], 0.85 * light[0])  # 0.46 with the arithmetic of the console
        self.assertGreater(detail[1], 0.75 * detail[0])  # 0.5 with all the copies
        self.assertGreater(np.abs(looks[1] - looks[0]).mean(), 3)

    def test_without_the_disc(self):
        with ThreadPoolExecutor(2) as pool:
            usual = pool.submit(self.play, 5000, READY, ALL)
            asked = pool.submit(self.play, 5000, READY, " ".join(f"{i}:4BFF20=E" for i in range(4721, 4736)))
        code, text, ram = usual.result()
        self.assertEqual(code, 0, text[-800:])
        code, text, ram = asked.result()
        self.assertNotEqual(code, 0)
        self.assertIn("This save uses Supergirl or Black Canary", text)


if __name__ == "__main__":
    unittest.main()
