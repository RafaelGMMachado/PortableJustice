"""The game from the disc of the Xbox version alone: the data of the program (port/app/xbox_program.cpp and xbox_data.cpp), the files (xbox.cpp) and the game itself, beside the one from the PS2 disc."""
import os
import struct
import subprocess
import sys
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/game_image"), str(ROOT / "tests")]
import build  # noqa: E402
import build_port  # noqa: E402
import xbox_disc  # noqa: E402
from test_port_psp_levels import unpack_level  # noqa: E402

APP = Path(os.environ.get("JLH_APP_SOURCE", ROOT / "port/app"))
GAME = Path(os.environ.get("JLH_GAME", ROOT / "local-data/build/game-app/game.exe"))
DISC = Path(os.environ.get("JLH_DISC", build.MAIN / "local-data/extracted-run1"))  # a copy of the repository uses the data of the main one
PSP = Path(os.environ.get("JLH_PSP", "sem"))
XBOX = xbox_disc.IMAGE
BASE = 0x100000


def press(button, *frames):
    return "".join(f"{at}:{button} {at + 6}: " for at in frames)


NEW = press("CROSS", 200, *range(320, 1661, 60))
LOAD = press("CROSS", 200, 560) + press("DOWN", 660) + press("CROSS", *range(800, 1101, 60))


def program():
    """The data of the program of the PS2."""
    elf = (DISC / "SLUS_213.04;1").read_bytes()
    header = struct.unpack_from("<I", elf, 0x1C)[0]
    offset, address, _, size = struct.unpack_from("<4I", elf, header + 4)
    assert address == BASE
    return elf[offset:offset + size]


def from_xbox(name):
    at, size = xbox_disc.files()[name]
    with open(XBOX, "rb") as disc:
        disc.seek(at)
        return disc.read(size)


def unpack(lump):
    out = {}
    for i in range(struct.unpack_from("<I", lump)[0]):
        name, at, size = struct.unpack_from("<3I", lump, 16 + 12 * i)
        out[lump[name:lump.index(b"\0", name)].decode("latin-1")] = lump[at:at + size]
    return out


def video(picture):
    """What a .tex leaves in the video memory, in words, by the rules of the GS for an upload of 32 bits: {word: value}."""
    order = ((0, 1, 4, 5, 16, 17, 20, 21), (2, 3, 6, 7, 18, 19, 22, 23), (8, 9, 12, 13, 24, 25, 28, 29), (10, 11, 14, 15, 26, 27, 30, 31))
    at, out, pages, wide, left, top = 128, {}, 1, 0, 0, 0
    image = 0
    while at + 16 <= len(picture):
        low, high = struct.unpack_from("<2Q", picture, at)
        count, kind, at = low & 0x7FFF, low >> 58 & 3, at + 16
        if kind == 0 and high & 15 == 14:
            for _ in range(count):
                value, register = struct.unpack_from("<2Q", picture, at)
                at += 16
                if register == 0x50:
                    assert value >> 56 & 63 == 0, "not an upload of 32 bits"
                    pages, image = value >> 48 & 63, image + 1
                elif register == 0x51:
                    left, top = value >> 32 & 0x7FF, value >> 48 & 0x7FF
                elif register == 0x52:
                    wide = value & 0xFFF
        elif kind == 2:
            for i, word in enumerate(struct.unpack_from(f"<{count * 4}I", picture, at)):
                x, y = left + i % wide, top + i // wide
                block = (y // 32 * pages + x // 64) * 32 + order[y % 32 // 8][x % 64 // 8]
                out[image, block * 64 + (x & 1 | (y & 1) << 1 | (x >> 1 & 3) << 2 | (y >> 1 & 3) << 4)] = word
            at += count * 16
        else:
            break
    return out


MAIN = """
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include "xbox.hpp"
#include "xbox_data.hpp"
extern "C" const uint32_t g_constructors[] = {%s0};
namespace jlh::app { void fail(const char* format, ...) { va_list all; va_start(all, format); std::vprintf(format, all); std::exit(1); } }
using namespace jlh::app;
static Bytes read(const char* name) { std::ifstream in(name, std::ios::binary); return {std::istreambuf_iterator<char>(in), {}}; }
static void write(const std::string& name, const Bytes& data) { std::ofstream(name, std::ios::binary).write(reinterpret_cast<const char*>(data.data()), data.size()); }
int main(int, char** names) {
    const std::string what = names[1], to = names[2];
    try {
        if (what == "program") {
            write(to, xboxImage(read(names[3]))), write(to + ".known", readXboxProgram(read(names[3])).known);
        } else if (what == "level") {
            const XboxLevel level = levelFromXbox(read(names[3]), read(names[4]), read(names[5]));
            write(to, level.gob), write(to + ".tex", level.textures), write(to + ".vat", level.sounds);
        } else write(to, lumpFromXbox(what, read(names[3])));
    } catch (const std::exception& error) {
        return std::printf("%%s", error.what()), 1;
    }
}
"""


def modes(world):
    """Of each piece of the scenery: the test of transparency (TEST_1) and the marks of its triangles, in all its blocks."""
    word = lambda at: struct.unpack_from("<I", world, at)[0]
    sizes, out = {0x69: 6, 0x6A: 3, 0x6D: 8, 0x6C: 16, 0x65: 4}, []
    for i in range(word(0)):
        piece = word(0x24) + 60 * i
        if word(piece + 0x24) & 0xC880 or not word(piece + 4):  # a light, a sound...: no picture
            continue
        at, test, found = word(piece), None, set()
        end = at + 16 * word(piece + 4)
        while at < end:
            code, number, size, at = word(at) >> 24 & 0x7F, word(at) >> 16 & 255, 16 * (word(at) & 0xFFFF), at + 4
            if code in (0x50, 0x51):
                test = next((word(row) for row in range(at, at + size, 16) if word(row + 8) == 0x47), test)
                at += size
            elif code in sizes:
                if code == 0x6C:
                    found.add((test, word(at + 4)))
                at += -(-number * sizes[code] // 4) * 4
        out.append(found)
    return out


@unittest.skipUnless(build_port.compiler() and XBOX.is_file() and DISC.is_dir(), "sem o zig, o disco de Xbox (JLH_XBOX) ou o de PS2")
class ConverterTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        folder = tempfile.TemporaryDirectory(ignore_cleanup_errors=True)
        cls.addClassCleanup(folder.cleanup)
        cls.root = Path(folder.name)
        cls.makers = sorted(int(build.NAME.match(path.stem)[1], 16) for path in (ROOT / "decomp/src").rglob("*.c")
                            if build.NAME.match(path.stem) and build.CONSTRUCTOR.search(path.read_text(encoding="utf-8", errors="replace")))
        (cls.root / "main.cpp").write_text(MAIN % "".join(f"{at}, " for at in cls.makers), encoding="utf-8")
        subprocess.run([build_port.compiler(), "c++", "-target", build_port.TARGET, "-std=c++20", "-O2", "-w", "-I", str(APP), str(cls.root / "main.cpp"),
                        *(str(APP / f"{name}.cpp") for name in ("xbox", "xbox_sound", "xbox_data", "xbox_program", "psp")), "-o", str(cls.root / "tool.exe")], check=True, capture_output=True, timeout=200)
        cls.xbe = from_xbox("default.xbe")

    def run_tool(self, what, *contents):
        """(what it said, the files it wrote)"""
        with tempfile.TemporaryDirectory(dir=self.root) as tmp:
            for i, content in enumerate(contents):
                Path(tmp, str(i)).write_bytes(content)
            done = subprocess.run([str(self.root / "tool.exe"), what, f"{tmp}/out", *(f"{tmp}/{i}" for i in range(len(contents)))], capture_output=True, timeout=60)
            self.assertIn(done.returncode, (0, 1))  # an error it knows, and never a crash
            self.assertEqual(done.returncode, 1 if done.stdout else 0)
            return done.stdout.decode("utf-8", "replace"), {path.name: path.read_bytes() for path in Path(tmp).glob("out*")}

    def test_the_data_of_the_program(self):
        text, made = self.run_tool("program", self.xbe)
        self.assertEqual(text, "")
        ours, known, theirs = made["out"], made["out.known"], program()
        # The global objects that build.py finds in the C, the tables of methods and types, the powers and the heroes.
        self.assertEqual(list(struct.unpack_from(f"<{len(self.makers)}I", ours, 0x3B0F44 - BASE)), self.makers)
        for name, start, end in (("constructors", 0x3B0F44, 0x3B0F44 + 4 * len(self.makers)), ("methods", 0x3B1378, 0x3C7000), ("types", 0x3EF460, 0x3EF500)):
            with self.subTest(name):
                other = [at for at in range(start - BASE, end - BASE, 4) if ours[at:at + 4] != theirs[at:at + 4]]
                self.assertEqual([f"{BASE + at:X}" for at in other if any(ours[at:at + 4])], [])  # what nobody knows, and the port does not use, is zero
                self.assertLess(len(other), 600)
        # What the port looks for by name: the sounds that repeat, the traps in pairs, the messages of the saves.
        for at, value in ((0x3F7FC8, "_lp.vag"), (0x3F99B8, "buddy"), (0x3F9268, "name"), (0x3EE728, "CONT1_MISSING"), (0x3FA6B0, "gs184i"), (0x3FA6D8, "gs185e")):
            self.assertEqual(ours[at - BASE:at - BASE + len(value) + 1], theirs[at - BASE:at - BASE + len(value) + 1], value)
        self.assertGreater(sum(known), 60000)

    def test_another_program_is_refused(self):
        self.assertEqual(self.run_tool("program", b"")[0], "unknown default.xbe")
        self.assertEqual(self.run_tool("program", self.xbe[:0x1000])[0], "unknown default.xbe")
        other = bytearray(self.xbe)
        other[self.xbe.index(b"CHAR_REMOVE")] ^= 1  # one letter of what it copies
        self.assertEqual(self.run_tool("program", bytes(other))[0], "unknown default.xbe")

    def test_pictures(self):
        """The order of the video memory, as in the PS2 disc, and not one point at a time; the colours are the same."""
        ours = unpack(self.run_tool("ENGINE.LMP", from_xbox("res/engine.lmp"))[1]["out"])["floorsprite.tex"]
        source = next(path for path in DISC.rglob("ENGINE.LMP*"))
        theirs = {name.lower(): data for name, data in unpack(source.read_bytes()).items()}["floorsprite.tex"]
        self.assertEqual(ours[:4], theirs[:4])
        mine, wanted = video(ours), video(theirs)
        self.assertGreater(len(wanted), 5000)

        def numbers(words):
            return {place * 4 + i: v for (image, place), value in words.items() if image == 2 for i, v in enumerate(value.to_bytes(4, "little"))}

        # Each disc numbers its colours in its own order: a point of one must always be the same colour of the other.
        a, b = numbers(mine), numbers(wanted)
        pairs = {}
        for place, value in b.items():
            pairs.setdefault(value, set()).add(a[place])
        self.assertGreater(len(pairs), 8)
        self.assertLess(sum(len(found) for found in pairs.values()) / len(pairs), 4)

    def test_the_hud(self):
        """The portrait of the Xbox has one line less, and the two halves of the texture must be of the same size; each power has its place in the wheel."""
        ours = unpack(self.run_tool("HUD_SM.LMP", from_xbox("res/hud_sm.lmp"))[1]["out"])["portrait.tex"]
        theirs = unpack(next(DISC.rglob("HUD_SM.LMP*")).read_bytes())["portrait.tex"]
        self.assertEqual(ours[:4], theirs[:4])
        made = self.run_tool("program", self.xbe)[1]["out"]
        self.assertEqual(struct.unpack_from("<5I", made, 0x3CEA28 - BASE), (102, 55, 9, 55, 9))

    def test_a_level(self):
        parts = [from_xbox(f"res/e4l3.{kind}") for kind in ("gob", "tex")]
        text, made = self.run_tool("level", *parts, b"")
        self.assertEqual(text, "")
        files = unpack_level(made["out"])
        inside = unpack(next(data for name, data in files.items() if name.endswith(".lmp")))
        world = next(data for name, data in inside.items() if name.endswith(".world"))
        words = struct.unpack(f"<{len(world) // 4}I", world[:len(world) // 4 * 4])
        self.assertGreater(words.count(0x14000046), 200)  # the program of a piece of scenery
        self.assertEqual(words.count(0x1400001C), 0)      # the empty one, which only the characters need: it doubled the work
        text, _ = self.run_tool("level", parts[0][:len(parts[0]) // 2], parts[1], b"")
        self.assertNotEqual(text, "")
        text, _ = self.run_tool("level", *parts, b"short" * 9)
        self.assertNotEqual(text, "")


    def scene(self, gob):
        files = unpack_level(gob)
        inside = unpack(next(data for name, data in files.items() if name.lower().endswith(".lmp")))
        return next(data for name, data in inside.items() if name.lower().endswith(".world"))

    def test_holes(self):
        """In the gratings, leaves and fences, what is behind shows through the holes. The PS2 only does it in the triangles that have them; here, in the whole piece."""
        for level in ("e4l1b", "e9l1a"):
            with self.subTest(level):
                text, made = self.run_tool("level", *(from_xbox(f"res/{level}.{kind}") for kind in ("gob", "tex")), b"")
                self.assertEqual(text, "")
                ours = modes(self.scene(made["out"]))
                theirs = modes(self.scene(next(DISC.rglob(f"{level.upper()}.GOB*")).read_bytes()))
                holes = (0x582F5, 0x308E4000)
                self.assertGreater(sum(holes in piece for piece in theirs), 100)
                self.assertGreater(len(theirs), 1000)
                self.assertEqual(ours, [{holes} if holes in piece else piece for piece in theirs])


@unittest.skipUnless(GAME.is_file() and XBOX.is_file() and DISC.is_dir(), "sem o jogo do port (JLH_GAME), o disco de Xbox (JLH_XBOX) ou o de PS2")
class GameTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        (ROOT / "local-data/tmp").mkdir(parents=True, exist_ok=True)
        folder = tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp", ignore_cleanup_errors=True)
        cls.addClassCleanup(folder.cleanup)
        cls.root = Path(folder.name)
        with ThreadPoolExecutor(2) as pool:
            jobs = [pool.submit(cls.play, name, disc, 2301, NEW, levels="1900:e5l1", steps="1750:19A118()") for name, disc in (("ps2", DISC), ("xbox", XBOX))]
            cls.ps2, cls.xbox = (job.result() for job in jobs)

    @classmethod
    def play(cls, name, disc, frames, pad, levels="", steps="", more=()):
        """(the pictures, the memory, what it printed); the saves stay in the folder of that name."""
        out = cls.root / name
        out.mkdir(exist_ok=True)
        done = subprocess.run([str(GAME), "-", "--disc", str(disc), "--saves", str(out), "--options", str(out / "options"), "--frames", str(frames), "--every", "100", "--picture", str(out / "q"),
                               "--dump", str(out / "ram"), "--pad", pad, "--levels", levels, "--do", steps, *more], cwd=ROOT, capture_output=True, timeout=170)
        text = (done.stdout + done.stderr).decode("utf-8", "replace")
        if done.returncode:
            raise AssertionError(f"{name}: {done.returncode}\n{text[-800:]}")
        pictures = {int(path.stem[1:]): path.read_bytes() for path in out.glob("q*.ppm") if path.stem[1:].isdigit()}
        for path in out.glob("q*.ppm"):
            path.unlink()
        ram = (out / "ram").read_bytes()
        (out / "ram").unlink()
        return pictures, ram, text

    def test_beside_the_ps2_one(self):
        """The first screens, a new game and another level, which neither disc skips."""
        for _, ram, _ in (self.ps2, self.xbox):
            self.assertEqual(ram[0x475A21:0x475A2A].split(b"\0")[0], b"e5l1")
        for name in ("ENGINE", "MOUTH", "E1L1A", "E5L1", "SUPERMAN"):
            self.assertIn(f"from the Xbox disc: {name},", self.xbox[2])
        self.assertNotIn("from the Xbox disc", self.ps2[2])
        ours, theirs = self.xbox[0], self.ps2[0]
        self.assertEqual(sorted(ours), sorted(theirs))
        self.assertGreater(len(set(ours.values())), 8)
        for frame in (300, 600, 2200, 2300):  # the menus and the start of a level: a fight goes its own way
            with self.subTest(frame):
                a, b = ours[frame][-640 * 448 * 3::7], theirs[frame][-640 * 448 * 3::7]
                self.assertGreater(max(b) - min(b), 60)
                self.assertLess(sum(abs(x - y) for x, y in zip(a, b)) / len(a), 9)

    def test_in_portuguese_with_xbox_buttons(self):
        """The translation reads files not converted yet and adds letters to the converted font; the buttons of the menus are found in the converted pictures."""
        args = ["--language", "portuguese", "--controls", "port/input/pad_default.cfg"]
        looks = []
        for style in ("ps2", "xbox"):
            pictures, _, text = self.play(f"portuguese-{style}", XBOX, 501, NEW, more=[*args, "--buttons", style])
            self.assertNotIn("error in the translation", text)
            self.assertNotIn("does not have the letter", text)  # the smallest font of the Xbox disc has less room
            looks.append([pictures[frame][-640 * 448 * 3:] for frame in (300, 400, 500)])
        self.assertNotEqual(*looks)  # the buttons under the title and the menus after it

    def test_a_save(self):
        """Kept with one disc and opened with the other."""
        for name, disc in (("xbox", DISC), ("ps2", XBOX)):
            with self.subTest(name):
                _, ram, text = self.play(name, disc, 1501, LOAD)
                self.assertEqual(ram[0x475A21:0x475A2A].split(b"\0")[0], b"e1l1a", text[-300:])

    def test_a_level_that_grows(self):
        """The Xbox keeps E7L2 compressed: converted, it is more than twice as large, and the game read its list of textures from inside it."""
        _, ram, text = self.play("grows", XBOX, 2001, NEW, "1800:e7l2")
        self.assertEqual(ram[0x475A21:0x475A2A].split(b"\0")[0], b"e7l2", text[-300:])
        self.assertIn("Level loaded e7l2", text)

    @unittest.skipUnless(PSP.exists(), "sem o disco de PSP (JLH_PSP)")
    def test_with_the_psp_disc(self):
        _, ram, text = self.play("extras", XBOX, 2151, NEW, "1800:pspe1", more=["--extras", str(PSP)])
        self.assertEqual(ram[0x475A21:0x475A2A].split(b"\0")[0], b"pspe1", text[-300:])


if __name__ == "__main__":
    unittest.main()
