"""The levels that only the PSP version has: converted (port/app/psp.cpp), in the middle of the story and, the challenges, in the menu (port/app/challenges.c)."""
import collections
import itertools
import os
import struct
import subprocess
import sys
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tests")]
import build_port  # noqa: E402
from test_port_psp import DISC, GAME, PSP, SOURCE, pack, unpack  # noqa: E402

FOLDER = PSP / "PSP_GAME/USRDIR"
MAIN = """
#include <cstdio>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>
using namespace jlh::app;
static Bytes read(const char* name) { std::ifstream in(name, std::ios::binary); return {std::istreambuf_iterator<char>(in), {}}; }
static void write(const std::string& name, const Bytes& data) { std::ofstream(name, std::ios::binary).write(reinterpret_cast<const char*>(data.data()), data.size()); }
int main(int, char** names) {
    const std::string what = names[1], to = names[2];
    try {
        if (what == "rows") write(to, lumpWithRows(read(names[3]), read(names[4]), [](const std::string& row) { return row.starts_with("new"); }));
        else if (what == "script") write(to, levelWithScript(read(names[3]), read(names[4])));
        else if (what.starts_with("in:")) write(to, lumpInLanguage(read(names[3]), what.substr(3)));
        else if (what == "menu") write(to, menuWithChallenges(read(names[3])));
        else {
            const Level level = levelFromPsp(read(names[3]), read(names[4]), read(names[5]));
            write(to, level.gob), write(to + ".tex", level.textures);
        }
    } catch (const std::runtime_error& error) {
        return std::printf("%s", error.what()), 1;
    }
}
"""


def pack_level(files):
    """A .GOB: 40 bytes to a file, and each one from the start of a sector."""
    table, body = b"", b""
    for name, data in files.items():
        table += struct.pack("<32s2I", name.encode(), 2048 + len(body), len(data))
        body += data.ljust(-(-len(data) // 2048) * 2048, b"\0")
    return table.ljust(2048, b"\0") + body


def unpack_level(gob):
    out, at = {}, 0
    while gob[at]:
        start, size = struct.unpack_from("<2I", gob, at + 32)
        out[gob[at:at + 32].split(b"\0")[0].decode()] = gob[start:start + size]
        at += 40
    return out


def table(name, columns, rows):
    """A .gdt with one table. Cells: None, a number, a text, or, in a "~~U:" one, a text of 16 bits."""
    out = b"bank\0" + struct.pack("<H", 1) + name.encode() + b"\0" + struct.pack("<2I", len(rows), len(columns))
    out += b"".join(text.encode() + b"\0" for text in [*rows, *columns])
    cells = [cell for row in rows.values() for cell in row]
    for i in range(0, len(cells), 4):
        kinds, at = 0, len(out)
        out += b"\0"
        for j, cell in enumerate(cells[i:i + 4]):
            if isinstance(cell, float):
                kinds, out = kinds | 1 << 2 * j, out + struct.pack("<f", cell)
            elif isinstance(cell, str) and name.startswith("~~U:"):
                kinds, out = kinds | 3 << 2 * j, out + b"\xFF" * (len(out) % 2) + cell.encode("utf-16-le") + b"\0\0"
            elif isinstance(cell, str):
                kinds, out = kinds | 2 << 2 * j, out + cell.encode() + b"\0"
        out = out[:at] + bytes([kinds]) + out[at + 1:]
    return out


def script(natives, code):
    names, entries, start = b"", b"", 56
    first = start + 8 * len(natives)
    for name in natives:
        entries += struct.pack("<2I", 0, first + len(names))
        names += name.encode() + b"\0"
    names += bytes(-(first + len(names)) % 4)
    at = first + len(names)
    end = at + 4 * len(code)
    return struct.pack("<I2B3h", end + 8, 224, 241, 1799, 0, 8) + struct.pack("<11i", at, end, end + 8, end + 4096, -1, start, start, start + 8 * len(natives), 0, 0, 0) + entries + names \
        + struct.pack(f"<{len(code)}i", *code) + bytes(8)


@unittest.skipUnless(build_port.compiler(), "sem o zig")
class ConverterTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        folder = tempfile.TemporaryDirectory(ignore_cleanup_errors=True)
        cls.addClassCleanup(folder.cleanup)
        cls.tool, main = Path(folder.name) / "levels.exe", Path(folder.name) / "main.cpp"
        main.write_text(f'#include "{(ROOT / "port/app/psp.hpp").as_posix()}"\n{MAIN}', encoding="utf-8")
        subprocess.run([build_port.compiler(), "c++", "-target", build_port.TARGET, "-std=c++20", "-O2", "-I", str(ROOT / "port/app"), str(main), str(SOURCE), "-o", str(cls.tool)], check=True)

    def convert(self, what, *files):
        with tempfile.TemporaryDirectory() as tmp:
            names = []
            for i, data in enumerate(files):
                names.append(f"{tmp}/{i}")
                Path(names[-1]).write_bytes(data)
            done = subprocess.run([str(self.tool), what, f"{tmp}/out", *names], capture_output=True, timeout=60)
            if done.returncode:
                return done.stdout.decode()
            more = Path(tmp, "out.tex")
            return (Path(tmp, "out").read_bytes(), more.read_bytes()) if more.exists() else Path(tmp, "out").read_bytes()

    def test_rows(self):
        columns = ["title", "speed", "place"]
        for name in ("~~Levels", "~~U:strings"):
            wide = name.startswith("~~U:")
            number = "n" if wide else 1.5
            ours = {"one": ["First", number, None], "two": ["Second", None, "here"], "new_known": ["old", None, None], "three": [None, None, None]}
            theirs = {"one": ["changed", None, None], "new_a": ["A", number, "x"], "new_b": [None, None, "bb"], "two": ["Second", None, "here"], "new_known": ["fixed", number, None], "new_z": ["Z", None, None],
                      "unwanted": ["no", None, None]}
            wanted = {"one": ours["one"], "new_a": theirs["new_a"], "new_b": theirs["new_b"], "two": ours["two"], "new_known": theirs["new_known"], "new_z": theirs["new_z"], "three": ours["three"]}
            other = {"other.bin": b"as it was" * 40}
            out = self.convert("rows", pack({"t.gdt": table(name, columns, ours), **other}), pack({"t.gdt": table(name, columns, theirs), "other.bin": b"no"}))
            self.assertIsInstance(out, bytes, out)
            self.assertEqual(unpack(out), {"t.gdt": table(name, columns, wanted), **other})
        self.assertEqual(self.convert("rows", pack({"t.gdt": table("t", columns, ours)}), pack({"t.gdt": table("t", columns[:2], {"new": [None, None]})})), "table with other columns")

    def test_the_texts_of_another_language(self):
        """What tests/test_port_language.py uses in the game: they take the place of the English ones, but the ones that are missing."""
        columns = ["english", "spanish", "French"]
        ours = {"both": ["One", "Uno", "Un"], "missing": ["Two", None, None], "blank": ["Three", "", "Trois"], "odd": [None, "Cuatro", None]}
        files = {"t.gdt": table("~~U:strings", columns, ours), "n.gdt": table("~~Levels", ["english", "spanish"], {"a": ["x", "y"]}), "o.bin": b"other" * 30}
        for language, wanted in (("spanish", ["Uno", "Two", "Three", "Cuatro"]), ("french", ["Un", "Two", "Trois", None]), ("german", ["One", "Two", "Three", None])):
            with self.subTest(language):
                out = self.convert(f"in:{language}", pack(files))
                self.assertIsInstance(out, bytes, out)
                self.assertEqual(unpack(out), {**files, "t.gdt": table("~~U:strings", columns, {name: [text, *ours[name][1:]] for text, name in zip(wanted, ours)})})

    def test_the_question_of_the_script(self):
        """The PS2 has no "isPlatformPSP": the answer, yes, takes the place of the call."""
        code = [46, 39, 0, 123, 1, 44, 4, 53, 80, 39, 8, 123, 0, 48, 123, 2, 48]
        before = {"level.amx": script(["getv"], [46, 48]), "objects.ob": b"objects" * 9}
        after = {"level.amx": script(["setv", "isPlatformPSP", "simpleNewWorld"], code), "objects.ob": b"of the PSP"}
        out = self.convert("script", pack_level({"e.lmp": pack(before), "env.lmp": b"env"}), pack_level({"e.lmp": pack(after)}))
        self.assertIsInstance(out, bytes, out)
        out = unpack_level(out)
        self.assertEqual(out["env.lmp"], b"env")
        found = unpack(out["e.lmp"])
        self.assertEqual(found["objects.ob"], before["objects.ob"])
        amx, own = found["level.amx"], after["level.amx"]
        at = struct.unpack_from("<I", own, 12)[0]
        code[3:5] = [11, 1]
        self.assertEqual(struct.unpack_from(f"<{len(code)}i", amx, at), tuple(code))
        self.assertNotIn(b"isPlatformPSP", amx)
        self.assertIn(b"simpleNewWorld\0", amx)
        without = pack_level({"e.lmp": pack({"level.amx": script(["setv"], [46, 48])})})
        self.assertEqual(self.convert("script", pack_level({"e.lmp": pack(before)}), without), "unknown script")

    def test_a_menu_of_another_game(self):
        self.assertEqual(self.convert("menu", pack({"x.bin": b"x"})), "missing the first menu")
        self.assertEqual(self.convert("menu", pack({"x.swb": b"FWS\5" + bytes(61)})), "unknown first menu")

    @unittest.skipUnless(FOLDER.is_dir() and DISC.is_dir(), "sem a pasta do disco de PSP em JLH_PSP")
    def test_whole_levels(self):
        def one(name, beside):
            ours = next(DISC.glob(f"GAME/*/{beside}.GOB*")).read_bytes()
            theirs = (FOLDER / f"{name}.GOB").read_bytes()
            return name, unpack_level(theirs), unpack_level(ours), self.convert("level", theirs, (FOLDER / f"{name}.TEX").read_bytes(), ours)

        with ThreadPoolExecutor(3) as pool:
            for name, before, usual, out in pool.map(lambda pair: one(*pair), (("PSPE1", "E1L6"), ("PSPE11", "E11L4"), ("EBONUS3", "E11L1"))):
                with self.subTest(name):
                    self.assertIsInstance(out, tuple, out)
                    level = f"{name.lower()}.lmp"
                    after = unpack_level(out[0])
                    self.assertEqual(list(after), list(before))
                    self.assertEqual(after["env.lmp"], usual["env.lmp"])
                    psp, ps2, sounds = unpack(before[level]), unpack(after[level]), unpack(next(iter(usual.values())))
                    for file, data in psp.items():
                        if file.endswith("_dialog.bin"):
                            self.assertEqual(ps2[file], sounds[file])
                        elif not file.endswith(".world"):
                            self.assertEqual(ps2[file], data, file)
                    world = f"{name.lower()}.world"
                    shiny = self.same_scenery(psp[world], ps2[world])
                    self.assertEqual(shiny > 0, name != "PSPE11", f"{name}: {shiny}")  # the pieces with a reflection
                    self.same_pictures((FOLDER / f"{name}.TEX").read_bytes(), out[1])

    @unittest.skipUnless(FOLDER.is_dir() and DISC.is_dir(), "sem a pasta do disco de PSP em JLH_PSP")
    def test_the_picture_of_the_map(self):
        """The picture inside the scenery, which the map draws with: as in the PS2 levels it only multiplies the colour, and lets the scene show."""
        ours = next(DISC.glob("GAME/*/E1L2.GOB*")).read_bytes()
        theirs = (FOLDER / "E1L2.GOB").read_bytes()
        out = self.convert("level", theirs, (FOLDER / "E1L2.TEX").read_bytes(), ours)
        self.assertIsInstance(out, tuple, out)
        psp, new, ps2 = (unpack(unpack_level(gob)["e1l2.lmp"])["e1l2.world"] for gob in (theirs, out[0], ours))

        def pictures(world):
            """(width, height) -> (the mode of the texture, the transparency of its 16 colors)."""
            found = {}
            for at in range(0, len(world) - 300, 16):
                width, height, _, _, _, zero, mode = struct.unpack_from("<6HI", world, at)
                if not zero and 0 < width <= 512 and height == 160 and mode >> 6 & 63 == 0x14 and mode & 63 == 2 * ((width + 127) // 128):
                    found[width, height] = mode >> 20, world[at + 128 + 96 + 3:at + 128 + 96 + 64:4]
            return found

        converted, usual = pictures(new), pictures(ps2)
        self.assertIn((20, 160), usual)
        self.assertEqual({mode for mode, _ in usual.values()}, {1})
        self.assertEqual({size: mode for size, (mode, _) in converted.items()}, {size: 1 for size in usual})
        at = psp.index(struct.pack("<2H", 20, 160))
        colors = at + struct.unpack_from("<H", psp, at + 8)[0]
        self.assertEqual(converted[20, 160][1], bytes((a * 128 + 127) // 255 for a in psp[colors + 3:colors + 64:4]))

    def test_the_borders(self):
        """The PSP cut the fractions of the corners: without them the background shows between two pieces. E1L2 is in both discs."""
        ours = next(DISC.glob("GAME/*/E1L2.GOB*")).read_bytes()
        theirs = (FOLDER / "E1L2.GOB").read_bytes()
        out = self.convert("level", theirs, (FOLDER / "E1L2.TEX").read_bytes(), ours)
        self.assertIsInstance(out, tuple, out)
        psp, new, ps2 = (unpack(unpack_level(gob)["e1l2.lmp"])["e1l2.world"] for gob in (theirs, out[0], ours))
        before, after = pieces_of(psp, True), pieces_of(new, False)
        self.assertGreater(open_corners(before), 3000)
        self.assertLess(open_corners(after), 150)
        right = moved = 0
        console = collections.defaultdict(list)
        for box, _, points in pieces_of(ps2, False):
            console[box].append(points)
        for (box, _, old), (_, _, points) in zip(before, after):
            if len(console[box]) != 1:
                continue
            for point in old:
                near = [p for p in console[box][0] if max(abs(a - b) for a, b in zip(p, point)) <= 3]
                mine = [p for p in grown(point) if p in points]
                if len(near) == len(mine) == 1:  # no doubt about which one it is
                    for was, now, wanted in zip(point, mine[0], near[0]):
                        moved, right = moved + (was != now), right + (was != now == wanted)
        self.assertGreater(moved, 200)
        self.assertGreater(right / moved, 0.85)

    def same_scenery(self, before, after):
        """Every triangle of every piece."""
        count, first, second = struct.unpack_from("<I", before)[0], struct.unpack_from("<I", before, 36)[0], struct.unpack_from("<I", after, 36)[0]
        seen, triangles, thin, shiny = set(), 0, 0, 0
        for i in range(count):
            old, new = before[first + 60 * i:first + 60 * (i + 1)], after[second + 60 * i:second + 60 * (i + 1)]
            self.assertEqual(old[8:], new[8:])
            (at, size), (to, quads) = struct.unpack_from("<2I", old), struct.unpack_from("<2I", new)
            if not size or struct.unpack_from("<I", old, 0x24)[0] & 0xC880 or at in seen:  # a light, a sound...: no picture
                continue
            seen.add(at)
            wanted = [triangle for strip in scenery_psp(before, at) for triangle in triangles_of(strip)]
            found = collections.Counter(triangle for strip in scenery_ps2(after, to, quads) for triangle in triangles_of(strip))
            corners = {point for triangle in found for point in triangle}
            for triangle in wanted:  # a corner may be one unit farther from zero: test_the_borders
                options = list(itertools.product(*([p for p in grown(point) if p in corners] for point in triangle)))
                same = next((new for new in options if found[tuple(sorted(new))]), None)
                if same:
                    found[tuple(sorted(same))] -= 1
                else:  # one unit wide: two of its corners are now the same
                    self.assertTrue(any(len(set(new)) < 3 for new in options), (i, triangle))
                    thin += 1
            self.assertFalse(+found, i)
            flags = struct.unpack_from("<I", old, 0x24)[0]
            pierced = flags & 0x410 == 0x400  # gratings, leaves and fences: test_port_xbox compares this with the PS2
            shines = bool(struct.unpack_from("<I", old, 0x24)[0] & 0x10)
            self.assertEqual(drawn_with(after, to, quads), {SHINY if shines else HOLES if pierced else PLAIN}, i)
            self.assertEqual(struct.unpack_from("<I", after, to + 16 * (4 if shines else 3))[0], 0x582F5 if pierced else 0x587F4)
            shiny += shines
            triangles += len(wanted)
        self.assertGreater(triangles, 5000)
        self.assertLess(thin, triangles / 100)
        return shiny

    def same_pictures(self, before, after):
        self.assertEqual(len(before), len(after))
        entry = 4
        images = 0
        while struct.unpack_from("<I", before, entry)[0] != 0xFFFFFFFE:
            _, cell, size = struct.unpack_from("<3I", before, entry)
            self.assertEqual(before[entry:entry + 12], after[entry:entry + 12])
            entry += 12
            for i in range(struct.unpack_from("<I", before, cell)[0] if size else 0):
                record = cell + 64 * (i + 1)
                (w, h), listed = struct.unpack_from("<2H", before, record), struct.unpack_from("<I", before, record + 8)[0]
                self.assertEqual(struct.unpack_from("<2H4xH2x4xI", after, record), (w, h, 0x10C, listed))
                palette = cell + struct.unpack_from("<I", before, cell + listed)[0]
                for color in (0, 7, 8, 13, 16, 23, 24, 200, 255):  # the PS2 keeps the second and the third eight of each 32 the other way round
                    place = {1: color + 8, 2: color - 8}.get(color // 8 % 4, color)
                    r, g, b, a = before[palette + 4 * color:palette + 4 * color + 4]
                    self.assertEqual(tuple(after[palette + 4 * place:palette + 4 * place + 4]), (r, g, b, (a * 128 + 127) // 255))
                images += 1
        self.assertGreater(images, 50)


def triangles_of(strip):
    for i in range(2, len(strip)):
        three = strip[i - 2:i + 1]
        if three[2][1] and len({v[0] for v in three}) == 3:
            yield tuple(sorted(v[0] for v in three))


def grown(point):
    return itertools.product(*((v, v + (v > 0) - (v < 0)) if v else (0,) for v in point))


def pieces_of(world, psp):
    """Of each piece with a mesh: its box, where it is, and its corners."""
    out, first = [], struct.unpack_from("<I", world, 36)[0]
    for i in range(struct.unpack_from("<I", world)[0]):
        fields = struct.unpack_from("<2I6f2I3i2H", world, first + 60 * i)
        if fields[1] and not fields[9] & 0xC880:
            strips = scenery_psp(world, fields[0]) if psp else scenery_ps2(world, *fields[:2])
            out.append((tuple(round(v) for v in fields[2:8]), (fields[10:13], fields[14] & 7), {v[0] for strip in strips for v in strip}))
    return out


def open_corners(pieces):
    """Places in the world with a corner of one piece and, at most two units away but not there, one of another."""
    places = collections.defaultdict(set)
    for i, (_, (at, turn), points) in enumerate(pieces):
        for point in points:
            x, y, z = (a + b for a, b in zip(point, at))
            x, y = -x if turn & 1 else x, -y if turn & 2 else y
            places[(y, x, z) if turn & 4 else (x, y, z)].add(i)
    around = [d for d in itertools.product(range(-2, 3), repeat=3) if any(d)]
    return sum(len(own) == 1 and any(places.get((x + a, y + b, z + c), own) != own for a, b, c in around) for (x, y, z), own in places.items())


def scenery_psp(data, at):
    vertices, commands = struct.unpack_from("<2I", data, at)
    vertex, command = at + vertices, at + commands
    while True:
        word = struct.unpack_from("<I", data, command)[0]
        command += 4
        if word >> 24 in (0, 11):
            return
        if word >> 24 == 4:
            count = word & 0xFFFF
            yield [(struct.unpack_from("<3h", data, vertex + 14 * i + 8), True) for i in range(count)]
            vertex += 14 * count


SIZES = {0x69: 6, 0x6A: 3, 0x6D: 8, 0x6C: 16, 0x65: 4}
# the program of the VU1, the step of the points of the texture and what the pieces of the disc of the PS2 have in the marks
PLAIN = (0x46, 3, struct.pack("<3I", 0x30AE4000, 0x413, 0))
HOLES = (0x46, 3, struct.pack("<3I", 0x308E4000, 0x413, 0))
SHINY = (0x48, 4, struct.pack("<3I", 0x40AE4000, 0x41F3, 0) + struct.pack("<3I", 0x41AE4000, 0x413F, 0))


def drawn_with(data, at, quads):
    """In the order of the disc of the PS2: the program starts, and then the points of the texture go to the other half of the memory."""
    end, out, step, marks, program = at + 16 * quads, set(), 0, b"", None
    while at < end:
        word = struct.unpack_from("<I", data, at)[0]
        code, number, at = word >> 24 & 0x7F, word >> 16 & 255, at + 4
        if code in (0x50, 0x51):
            at += 16 * (word & 0xFFFF)
        elif code in SIZES:
            if code == 0x6C:
                marks = b"".join(data[at + 16 * i + 4:at + 16 * i + 16] for i in range(number))
                assert number == 1 or struct.unpack_from("<H", data, at)[0] & 0x7FFF <= 62, "too long for the memory of the VU1"
            if code == 0x65:
                out.add((program, step, marks))
                program = None
            at += -(-number * SIZES[code] // 4) * 4
        elif code == 1 and word & 255 != 1:
            step = word & 255
        elif code == 0x14:
            program = word & 0xFFFF
    return out


def scenery_ps2(data, at, quads):
    sizes = SIZES
    end, unpacks = at + 16 * quads, []
    while at < end:
        word = struct.unpack_from("<I", data, at)[0]
        code, number, at = word >> 24 & 0x7F, word >> 16 & 255, at + 4
        if code in (0x50, 0x51):
            at += 16 * (word & 0xFFFF)
        elif code in sizes:
            unpacks.append((code, number, data[at:at + number * sizes[code]]))
            at += -(-number * sizes[code] // 4) * 4
        if code != 0x65:
            continue
        points, rows = (u for u in unpacks if u[0] == 0x69)
        copies = next(u for u in unpacks if u[0] == 0x6D)
        slots, step = {}, 4 if next(u for u in unpacks if u[0] == 0x6C)[1] == 2 else 3  # two marks: drawn again with the reflection
        for row in range(2, rows[1]):
            own, source, copy = struct.unpack_from("<3H", rows[2], 6 * row)
            slots[(own & 0x7FFF) // step] = (row - 2, own >> 15)
            if (source & 0x7FFF) // step in slots:
                slots[(copy & 0x7FFF) // step] = (slots[(source & 0x7FFF) // step][0], copy >> 15)
        for i in range(struct.unpack_from("<H", copies[2])[0]):
            for source, copy in (struct.unpack_from("<2H", copies[2], 8 + 8 * i), struct.unpack_from("<2H", copies[2], 12 + 8 * i)):
                slots[(copy & 0x7FFF) // step] = (slots[(source & 0x7FFF) // step][0], copy >> 15)
        yield [(struct.unpack_from("<3h", points[2], 6 * slots[i][0]), not slots[i][1]) for i in range(number)]
        unpacks = []


START = "200:CROSS 206: "
EXTRAS = START + " ".join(f"{i}:{key} {i + 6}:" for i, key in ((320, "CROSS"), (700, "UP"), (760, "UP"), (820, "UP"), (900, "CROSS"), (1100, "DOWN"), (1140, "DOWN"), (1180, "DOWN"), (1300, "CROSS"))) + " "
WON = "100:3FB004=1 "  # what a finished save turns on


def crosses(first, last):
    return " ".join(f"{i}:CROSS {i + 6}:" for i in range(first, last, 60)) + " "


@unittest.skipUnless(GAME.exists() and DISC.is_dir(), "sem o jogo construído ou sem o disco")
class GameTest(unittest.TestCase):
    def play(self, frames, pad, steps, levels="", extras=True):
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
            done = subprocess.run([str(GAME), "-", "--disc", str(DISC), "--saves", tmp, "--frames", str(frames), "--pad", pad, "--do", steps, "--levels", levels, "--dump", f"{tmp}/ram",
                                   *(("--extras", str(PSP)) if extras else ())], cwd=ROOT, capture_output=True, timeout=115)
            text = (done.stdout + done.stderr).decode("utf-8", "replace")
            ram = Path(tmp, "ram")
            loaded = [line.split()[2].rstrip(":") for line in text.splitlines() if line.startswith("Level loaded")]
            return done.returncode, loaded, ram.read_bytes() if ram.exists() else b"", text

    def finish(self, level, extras=True):
        """Into a level, and through what its own script does at the end: "lvlend"."""
        steps = "2200:1F0075C=2 2200:1F00760='lvlend 2201:16E720(1F00000)"
        return self.play(3300, START + crosses(320, 1100) + crosses(1240, 3300), steps, f"1140:{level}", extras)[:2]

    @unittest.skipUnless(PSP.exists(), "sem o disco de PSP em JLH_PSP")
    def test_the_story(self):
        """In the middle of the campaign, as in the PSP: each one leads to the next."""
        path = {"e1l6": ["pspe1"], "pspe1": ["e1l7"], "e5l2": ["pspe5"], "pspe5": ["e5l3"], "e11l3": ["charsel", "pspe11"], "pspe11": ["charsel", "e11l4"]}
        with ThreadPoolExecutor(3) as pool:
            for (level, after), (code, loaded) in zip(path.items(), pool.map(self.finish, path)):
                with self.subTest(level):
                    self.assertEqual((code, loaded[loaded.index(level) + 1:]), (0, after))

    def test_the_story_without_the_disc(self):
        with ThreadPoolExecutor(2) as pool:
            usual = pool.submit(self.finish, "e1l6", False)
            asked = pool.submit(self.play, 1800, START + crosses(320, 1100) + crosses(1240, 1700), "", "1140:pspe1", False)
        code, loaded = usual.result()
        self.assertEqual((code, loaded[-2:]), (0, ["e1l6", "e1l7"]))
        code, _, _, text = asked.result()
        self.assertNotEqual(code, 0)
        self.assertIn("This save is in a level that is only in the PSP version", text)

    @unittest.skipUnless(PSP.exists(), "sem o disco de PSP em JLH_PSP")
    def test_a_save_without_the_disc(self):
        """It is not a damaged one: the menu says what is missing, and loading it stops with the notice."""
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
            def play(frames, pad, *more):
                done = subprocess.run([str(GAME), "-", "--disc", str(DISC), "--saves", tmp, "--frames", str(frames), "--pad", pad, *more], cwd=ROOT, capture_output=True, timeout=115)
                return done.returncode, (done.stdout + done.stderr).decode("utf-8", "replace")

            code, text = play(2400, START + crosses(320, 1100) + crosses(1240, 1700), "--extras", str(PSP), "--levels", "1140:pspe1", "--do", "2000:19A118()")
            self.assertEqual(code, 0, text[-500:])
            code, text = play(1500, START + "560:CROSS 566: 660:DOWN 666: " + crosses(760, 1100))
        self.assertNotEqual(code, 0)
        self.assertIn("This save is in a level that is only in the PSP version", text)

    @unittest.skipUnless(PSP.exists(), "sem o disco de PSP em JLH_PSP")
    def test_the_challenges(self):
        with ThreadPoolExecutor(3) as pool:
            locked = pool.submit(self.play, 2000, EXTRAS + crosses(1560, 1900), "")
            second = pool.submit(self.play, 3500, EXTRAS + "1480:DOWN 1486: " + crosses(1560, 2500), WON + "2900:3FB018=5 2901:19A118() 3000:19BA58()")
            banned = pool.submit(self.play, 1900, START + crosses(320, 1100) + crosses(1240, 1700), "", "1140:pspe11")
        with self.subTest("before the end of the story"):
            code, loaded, _, text = locked.result()
            self.assertEqual((code, loaded), (0, ["intro"]), text[-500:])
        with self.subTest("the second one, and again"):
            code, loaded, ram, text = second.result()
            self.assertEqual((code, loaded), (0, ["intro", "charsel", "ebonus2", "charsel"]), text[-500:])
            self.assertEqual([struct.unpack_from("<4B", ram, 0x2A5CE0 + 0x78 * hero)[::3] for hero in range(15)], [(0, 20)] * 15)
            self.assertEqual(ram[0x2FB018], 5)  # nothing of a challenge goes over a save
        with self.subTest("who does not fly"):  # the level asks for eight heroes out; the console has room for four
            code, loaded, ram, text = banned.result()
            self.assertEqual((code, loaded[-1]), (0, "pspe11"), text[-500:])
            self.assertEqual(struct.unpack_from("<i12xi", ram, 0x3BFEC0), (1, 5))  # Martian Manhunter and Green Lantern, not Batman or Flash


if __name__ == "__main__":
    unittest.main()
