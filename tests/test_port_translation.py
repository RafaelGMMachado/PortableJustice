"""A translation that the disc does not have (port/languages): its file against the tables of the disc, the letters that the fonts lack (port/app/translation.cpp),
the texts of the port itself, and the whole game in it."""
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import unicodedata
import unittest
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools" / "game_image"), str(ROOT / "tests")]
import build  # noqa: E402
import build_port  # noqa: E402
from test_port_psp import unpack  # noqa: E402

DISC = Path(os.environ.get("JLH_DISC", build.MAIN / "local-data/extracted-run1"))  # a copy of the repository uses the data of the main one
GAME = Path(os.environ.get("JLH_GAME", ROOT / "local-data/build/game-app/game.exe"))
SOURCE = Path(os.environ.get("JLH_TRANSLATION_SOURCE", ROOT / "port/app/translation.cpp"))
FILE = Path(os.environ.get("JLH_TRANSLATION", ROOT / "port/languages/portuguese.txt"))
TEMP = os.environ.get("JLH_TMP")
NEW = "ÀÂÃÇÊÍÔÕÚãõ"
MARKS = re.compile(r"\$\w+\([^)]*\)|%[a-z]|<[^>]*>|\n")
MAIN = """
#include <cstdio>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include "translation.hpp"
using namespace jlh::app;
int main(int, char** names) {  // the translation, then pairs of files; a FONT.LMP gets the letters, a STATS.LMP the rank and any other the texts
    const auto read = [](const char* name) { std::ifstream in(name, std::ios::binary); return std::string(std::istreambuf_iterator<char>(in), {}); };
    try {
        const Translation words = readTranslation(read(names[1]));
        std::printf("%zu\\n", words.texts.size());
        for (names += 2; *names; names += 2) {
            const std::string in = read(names[0]);
            const Bytes lump(in.begin(), in.end());
            Bytes out;
            if (std::string(names[0]).find("FONT") != std::string::npos) {
                Fonts fonts = fontsWithLetters(lump, words.letters + u"\\u00F1\\u00E7");  // the list of languages has two of its own
                for (const char16_t letter : fonts.missing) std::printf("missing %X\\n", letter);
                out = fonts.lump;
            } else if (std::string(names[0]).find("STATS") != std::string::npos) out = lumpWithMovieWords(lump, words);
            else out = lumpWithTexts(lump, words.texts);
            std::ofstream(names[1], std::ios::binary).write(reinterpret_cast<const char*>(out.data()), out.size());
        }
    } catch (const std::runtime_error& error) {
        return std::printf("%s", error.what()), 1;
    }
}
"""
# The pages of the port, with any button at any line: what they ask to be translated, and what they show.
PAGES = """
#include <cstdio>
#include <fstream>
#include <map>
#include <random>
#include <set>
#include "achievements.hpp"
#include "options.hpp"
#include "translation.hpp"
static std::map<std::string, std::string> words;
static std::set<std::string> asked, shown;
namespace jlh::app {
std::string ours(const std::string& english) { asked.insert(english); return words.contains(english) ? words[english] : english; }
int textWidth(const std::string&) { return 0; }
int achievementsUnlocked() { return 0; }
AchievementState achievementState(int) { return {}; }
}
std::string jlh::textures::Packs::chosenText(const std::vector<Pack>&) { return "x"; }
using namespace jlh;
using namespace jlh::app;
int main(int, char** names) {
    std::ifstream in(names[1], std::ios::binary);
    for (std::string line; std::getline(in, line);) words[line.substr(0, line.find('\\t'))] = line.substr(line.find('\\t') + 1);
    std::mt19937 any(7);
    input::PadConfig usual;
    for (int i = 0; i < 16; ++i) if (i != 10 && i != 11) usual.xinput_buttons.push_back({static_cast<uint16_t>(1 << i), static_cast<input::Target>(1 + i)});
    for (int round = 0; round < 880; ++round) {
        usual.keys.clear();
        for (int i = 0; i < 24; ++i) usual.keys.push_back({1 + (round * 24 + i) % 254, static_cast<input::Target>(1 + i)});
        Settings settings;
        if (round % 3 == 0) settings.widest = 3;
        Options page(static_cast<Options::Page>(round % 11 == Options::levels ? 0 : round % 11), settings, usual, usual, usual, usual);
        for (int i = 0; i < Options::kNames; ++i) page.names[i] = words.at("gs" + std::to_string(160 + i));
        page.sony = round / 11 & 1, page.extras = round / 11 & 2, page.movies = round / 11 & 4, page.canCheat = round & 8, page.cheated = round & 32, page.cheatsKept = round & 64;
        if (round & 4) page.places = {{"A", "Ep 1"}, {"B", "Ep 2"}};
        if (round & 16) {
            page.packs.resize(2);
            page.packs[0].name = "A", page.packs[0].author = "C", page.packs[0].version = "1", page.packs[1].name = "B", page.packs[1].files = 9999;
        }
        for (int step = 0; step < 400 && !page.closed; ++step) {
            constexpr uint32_t kMenu[] = {kMenuDown, kMenuDown, kMenuDown, kMenuUp, kMenuRight, kMenuLeft, kMenuCross, kMenuCross};
            std::vector<int> keys;
            input::XInputPad pad{true};
            if (page.picking) page.picked(any() % 2 ? "x" : "", any() % 2);
            if (page.waiting() && step % 2) {
                keys = {static_cast<int>(any() % 255 + 1)};
                if (any() % 4) keys = {'A' + static_cast<int>(any() % 24)};
                if (const int button = any() % 18; button < 16) pad.buttons = static_cast<uint16_t>(1 << button); else (button == 16 ? pad.lt : pad.rt) = 255;
            }
            if (page.cheat >= 0) page.cheat = -1, page.cheating = any();
            const std::string title = page.title();
            const uint32_t menu = step % 2 ? 0 : any() % 60 ? kMenu[any() % 8] : kMenuTriangle;
            page.update(keys, pad, menu, 0);
            if (menu == kMenuTriangle && title != page.title())
                shown.insert("back\\t" + (title.starts_with(ours("Achievements")) ? ours("Achievements") : title) + "\\t" + page.rows().at(page.line()).label);
            for (const auto& row : page.rows()) shown.insert("row\\t" + row.label + "\\t" + (row.arrows ? "< " + row.value + " >" : row.value));
            shown.insert("note\\t" + page.note()), shown.insert("title\\t" + page.title());
        }
    }
    for (const auto& text : asked) std::printf("asked\\t%s\\n", text.c_str());
    for (const auto& text : shown) std::printf("%s\\n", text.c_str());
}
"""


def tables(data):
    """{(table, key): {column: text}} of a .gdt, read on its own."""
    at, out = 0, {}

    def text():
        nonlocal at
        start, at = at, data.index(0, at) + 1
        return data[start:at - 1].decode("latin-1")

    text()
    count, at = struct.unpack_from("<H", data, at)[0], at + 2
    for _ in range(count):
        name = text()
        rows, columns = struct.unpack_from("<2I", data, at)
        at += 8
        rows, columns = [text() for _ in range(rows)], [text() for _ in range(columns)]
        for i in range(len(rows) * len(columns)):
            if i % 4 == 0:
                kinds, at = data[at], at + 1
            kind, kinds = kinds & 3, kinds >> 2
            if kind == 2:
                text()
            elif kind == 3 and name.startswith("~~U:"):
                at += at % 2
                end = at
                while data[end:end + 2] != b"\0\0":
                    end += 2
                out.setdefault((name[4:], rows[i // len(columns)]), {})[columns[i % len(columns)].lower()] = data[at:end].decode("utf-16-le")
                at = end + 2
            elif kind:
                at += 4
    return out


def texts(lump):
    return {place: row for name, data in unpack(lump).items() if name.endswith(".gdt") for place, row in tables(data).items()}


def glyphs(font):
    count, at = struct.unpack_from("<h", font)[0], struct.unpack_from("<I", font, 8)[0]
    return [struct.unpack_from("<H7h", font, at + 16 * i) for i in range(count)]


def measure(name):
    """The width of a text in a font of the disc; a letter that it lacks is as wide as the plain one."""
    wide = {chr(g[0]): g[6] for g in glyphs(unpack((DISC / "GAME/DATA/FONT.LMP;1").read_bytes())[f"gamefont{name}.fnt"])}
    return lambda text: sum(wide.get(letter) or wide.get(unicodedata.normalize("NFD", letter)[0], 9) for letter in text)


def translation():
    """The texts of the game, and all the lines."""
    lines = [line.split("\t", 2) for line in FILE.read_text(encoding="utf-8").split("\n") if line and line[0] != "#"]
    return {tuple(line[:2]): line[2].replace("\\n", "\n") for line in lines if line[0] not in ("language", "letters", "port")}, lines


def texts_of_the_port():
    return {line[1]: line[2] for line in translation()[1] if line[0] == "port"}


def compile_(folder, main, *sources):
    (folder / "main.cpp").write_text(main, encoding="utf-8")
    done = subprocess.run([build_port.compiler(), "c++", "-target", build_port.TARGET, "-std=c++20", "-O1", "-I", str(ROOT / "port/app"), str(folder / "main.cpp"), *map(str, sources),
                           "-o", str(folder / "tool.exe")], capture_output=True, timeout=300)
    assert done.returncode == 0, done.stderr.decode(errors="replace")[-3000:]
    return folder / "tool.exe"


@unittest.skipUnless(DISC.is_dir(), "sem o disco")
class FileTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.disc = {}
        for name in ("GAMETEXT", "CHARTEXT"):
            cls.disc |= texts((DISC / f"GAME/DATA/{name}.LMP;1").read_bytes())
        cls.english = {place: row["english"] for place, row in cls.disc.items() if row.get("english")}
        from test_port_pc_texts import MAIN as PC, pc_texts  # it uses this one
        with tempfile.TemporaryDirectory(dir=TEMP, ignore_cleanup_errors=True) as tmp:
            cls.english |= pc_texts(compile_(Path(tmp), PC), "english")
        cls.ours, cls.lines = translation()

    def test_every_key_once(self):
        self.assertEqual(set(self.ours), set(self.english))
        self.assertEqual(len(self.ours) + 2, sum(line[0] != "port" for line in self.lines))

    def test_marks_stay(self):
        for place, text in self.ours.items():
            with self.subTest(place):
                like = self.english[place]
                self.assertEqual(Counter(MARKS.findall(text)), Counter(MARKS.findall(like)))
                self.assertEqual(text.count("$"), like.count("$"))
                if like.strip():
                    self.assertEqual((text[:1] == " ", text[-1:] == " "), (like[:1] == " ", like[-1:] == " "))

    def test_size(self):
        """Against the German of the disc: narrower as a whole, and no text much wider than it, or than the English one where there is no German."""
        width = measure("med")
        whole = Counter()
        for place, text in self.ours.items():
            german = self.disc[place].get("german")
            with self.subTest(place):
                like = max(width(MARKS.sub("", words)) for words in (german or "", self.english[place]))
                self.assertLessEqual(width(MARKS.sub("", text)), like * 1.35 + 80)
            if german:
                whole["ours"] += width(text)
                whole["german"] += width(german)
        self.assertLess(whole["ours"], whole["german"])

    def test_the_narrow_places(self):
        small, medium = measure("small"), measure("med")
        for number in range(300, 351):  # the name of a power has its rank beside it
            if name := self.ours.get(("uistrings", f"gs{number}")):
                self.assertLessEqual(small(name), 154, name)
        for number in (161, 162, 163, 164):  # and these options, a bar
            self.assertLessEqual(medium(self.ours["uistrings", f"gs{number}"]), 124)
        # The buttons under the screen of powers, side by side: with up to four of them, there is little room to grow.
        for key in ("gs15", "gs16", "gs17"):
            self.assertLessEqual(medium(self.ours["uistrings", key]), medium(self.english["uistrings", key]) + 8, self.ours["uistrings", key])

    def test_no_english(self):
        same = {text for place, text in self.ours.items() if text == self.english[place] and len(text.split()) > 3 and "$" not in text}
        self.assertEqual(same, set())


@unittest.skipUnless(build_port.compiler(), "sem o zig")
class LettersTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        folder = tempfile.TemporaryDirectory(dir=TEMP, ignore_cleanup_errors=True)
        cls.addClassCleanup(folder.cleanup)
        cls.folder = Path(folder.name)
        cls.tool = compile_(cls.folder, MAIN, SOURCE, ROOT / "port/app/psp.cpp", ROOT / "port/graphics/gs_memory.cpp")

    def run_tool(self, file, *names):
        pairs = [part for name in names for part in (DISC / f"GAME/DATA/{name}.LMP;1", self.folder / name)]
        done = subprocess.run([self.tool, file, *pairs], capture_output=True, timeout=100, text=True, encoding="utf-8")
        return done.returncode, done.stdout, [(self.folder / name).read_bytes() for name in names if done.returncode == 0]

    @unittest.skipUnless(DISC.is_dir(), "sem o disco")
    def test_texts(self):
        code, said, lumps = self.run_tool(FILE, "GAMETEXT", "CHARTEXT")
        self.assertEqual(code, 0, said)
        ours, _ = translation()
        for name, lump in zip(("GAMETEXT", "CHARTEXT"), lumps):
            before = texts((DISC / f"GAME/DATA/{name}.LMP;1").read_bytes())
            after = texts(lump)
            self.assertEqual(set(before), set(after))
            for place, row in before.items():
                self.assertEqual(after[place], row | ({"english": ours[place]} if place in ours else {}))

    @unittest.skipUnless(DISC.is_dir(), "sem o disco")
    def test_letters(self):
        code, said, [lump] = self.run_tool(FILE, "FONT")
        self.assertEqual((code, said.split("\n")[1:]), (0, [""]))
        names = {letter for row in texts((DISC / "GAME/DATA/CREDITS.LMP;1").read_bytes()).values() for letter in row.get("english", "") if letter > "~"}
        self.assertTrue(names)
        used = {letter for text in translation()[0].values() for letter in text if letter > " "} | set("ñç") | names
        before = unpack((DISC / "GAME/DATA/FONT.LMP;1").read_bytes())
        for name, font in unpack(lump).items():
            with self.subTest(name):
                old = {chr(g[0]): g for g in glyphs(before[name])}
                new = {chr(g[0]): g for g in glyphs(font)}
                self.assertEqual(len(font), len(before[name]))
                self.assertLessEqual(used | set(NEW), set(new))
                self.assertFalse(set(NEW) & set(old))
                table = struct.unpack_from("<256h", font, 20)
                order = [g[0] for g in glyphs(font)]
                for letter in used | set(NEW):
                    if ord(letter) < 256:
                        self.assertEqual(order[table[ord(letter)]], ord(letter))
                    if letter in old:
                        self.assertEqual(old[letter], new[letter])
                boxes = [(letter, g[1:5]) for letter, g in new.items() if letter in NEW]
                for letter, (left, right, top, bottom) in boxes:
                    self.assertEqual(top % 2, 0)
                    for other, g in new.items():
                        if other != letter and ord(other) < 256 and table[ord(other)] >= 0 and g[2] > g[1]:
                            self.assertFalse(left < g[2] and g[1] < right and top < g[4] and g[3] < bottom, (letter, other))
                for letter, base in zip("ÀÂÃÇÊÔÕÚãõ", "AAACEOOUao"):  # as wide as the plain one, on the same line
                    self.assertEqual(new[letter][6], new[base][6])
                    if letter != "Ç":
                        self.assertEqual(new[letter][5] + new[letter][4] - new[letter][3], new[base][5] + new[base][4] - new[base][3])

    @unittest.skipUnless(DISC.is_dir(), "sem o disco")
    def test_rank(self):
        """The two words that are in the movie of the screen, and in no table."""
        code, said, [lump] = self.run_tool(FILE, "STATS")
        before = (DISC / "GAME/DATA/STATS.LMP;1").read_bytes()
        rank = translation()[0]["uistrings", "gs206"].encode("latin-1")
        self.assertEqual((code, len(rank)), (0, 5), said)
        self.assertGreater(before.count(b"\x96\7\0\0rank \0"), 3)
        points = translation()[0]["uistrings", "gs204"].encode("latin-1")
        self.assertEqual(len(points), 6)
        self.assertEqual(before.count(b"\x96\x09\0\0 points\0"), 2)
        words = before.replace(b"\x96\7\0\0rank \0", b"\x96\7\0\0" + rank + b"\0").replace(b"\x96\x09\0\0 points\0", b"\x96\x09\0\0 " + points + b"\0")
        # What else changes is where the buttons under the screen are: "Pronto" is longer than "Done", so it and its button go 10 pixels to the left.
        self.assertEqual(len(lump), len(words))
        old, new = bar_places(words), bar_places(lump)
        self.assertEqual(len(old), len(new))
        moved = [(a, b) for a, b in zip(old, new) if a != b]
        self.assertGreater(len(moved), 20)
        self.assertEqual({round(a[1] - b[1], 3) for a, b in moved}, {10})
        self.assertTrue(all(a[0] == b[0] and a[2] == b[2] for a, b in moved))
        self.assertLess(sum(a != b for a, b in zip(words, lump)), 4 * len(moved))  # nothing but those places

    def test_a_wrong_file_says_where(self):
        for text, line in (("language\tX\nuistrings\tgs3", "line 2"), ("language\tX\nuistrings\tgs3\ta\nuistrings\tgs3\tb", "line 3"), ("uistrings\tgs3\ta", "language")):
            with self.subTest(line):
                wrong = self.folder / "wrong.txt"
                wrong.write_text(text, encoding="utf-8")
                code, said, _ = self.run_tool(wrong)
                self.assertEqual(code, 1)
                self.assertIn(line, said)


@unittest.skipUnless(build_port.compiler(), "sem o zig")
class PortTextsTest(unittest.TestCase):
    """The table "port": the pages in the menus of the game (port/app/options.cpp), the achievements and the notices."""
    @classmethod
    def setUpClass(cls):
        cls.ours = texts_of_the_port()
        with tempfile.TemporaryDirectory(dir=TEMP, ignore_cleanup_errors=True) as tmp:
            folder = Path(tmp)
            tool = compile_(folder, PAGES, *(ROOT / "port" / name for name in ("app/options.cpp", "app/achievements_list.cpp", "input/pad.cpp")))
            (folder / "words").write_bytes("".join(f"{key}\t{text}\n" for key, text in [*cls.ours.items(), *((key, text) for (_, key), text in translation()[0].items() if re.fullmatch("gs16[0-6]", key))]).encode("latin-1"))
            said = subprocess.run([tool, folder / "words"], capture_output=True, timeout=100, check=True).stdout.decode("latin-1").replace("\r", "")
        cls.said = [line.split("\t") for line in said.split("\n") if line]

    def test_every_text_has_its_line(self):
        asked = {line[1] for line in self.said if line[0] == "asked"}
        for name in ("achievements_draw", "disc", "menus"):
            asked |= set(re.findall(r'\bours\("([^"]+)"\)', (ROOT / f"port/app/{name}.cpp").read_text(encoding="utf-8")))
        asked |= set(re.findall(r'^    \{\d+, "[^"]+", "[^"]+", "([^"]+)"', (ROOT / "port/app/achievements_list.cpp").read_text(encoding="utf-8"), re.M))
        same = {"Num", "Share", "Options"}  # printed on the thing itself
        same |= {text for text in asked if len(text) < 3 or re.fullmatch(r"\d+:\d+|[LR][123TB]", text)} | {"PS2", "Xbox", "PlayStation", "Backspace", "Tab", "Enter", "Page Up", "Page Down", "End", "Home", "Insert", "Delete", "Esc", "Start"}
        self.assertEqual(asked - set(self.ours) - same, set())
        self.assertEqual(set(self.ours) - asked, set())

    def test_going_back(self):
        """From a page to the line that opens it."""
        self.assertEqual({tuple(line[1:]) for line in self.said if line[0] == "back"}, {(self.ours[text],) * 2 for text in ("Graphics", "Texture Packs", "Sound", "Gameplay", "Level Select", "Cheats", "Controls", "Change Buttons", "Achievements")})

    @unittest.skipUnless(DISC.is_dir(), "sem o disco")
    def test_it_fits(self):
        """Where port/app/menus.cpp and achievements_draw.cpp write them."""
        width, small = measure("med"), measure("small")
        for kind, *text in self.said:
            if kind == "back":
                continue
            with self.subTest(text):
                if kind == "row":
                    self.assertLessEqual(width("".join(text)), 246)
                elif kind in ("note", "title"):
                    self.assertLessEqual(width(text[0]), 306 if kind == "note" else 250)

        def lines(text):
            out = [""]
            for word in text.split():
                longer = f"{out[-1]} {word}".strip()
                out[-1:] = [longer] if small(longer) <= 214 or not out[-1] else [out[-1], word]
            return len(out)

        for title, wanted in re.findall(r'^    \{\d+, "[^"]+", "([^"]+)", "([^"]+)"', (ROOT / "port/app/achievements_list.cpp").read_text(encoding="utf-8"), re.M):
            with self.subTest(title):
                self.assertLessEqual(width(self.ours[title]), 225)
                self.assertLessEqual(lines(self.ours[wanted]), lines(wanted))


def bar_places(lump):
    """(sprite and record, x, y) of everything that the bar of buttons of the screen of powers places."""
    movie = unpack(lump)["stats.swb"]

    def take(bit, count):
        value = 0
        for at in range(bit, bit + count):
            value = value << 1 | movie[at // 8] >> (7 - at % 8) & 1
        return bit + count, value - (1 << count) if count and value >> (count - 1) else value

    def tags(at, end):
        while at + 2 <= end:
            head = struct.unpack_from("<H", movie, at)[0]
            code, size, at = head >> 6, head & 63, at + 2
            if size == 63:
                size, at = struct.unpack_from("<I", movie, at)[0], at + 4
            if not code:
                return
            yield code, at, size
            at += size

    places = []
    for code, at, size in tags(8 + (5 + 4 * (movie[8] >> 3) + 7) // 8 + 4, len(movie)):
        if code != 39 or not any(c == 43 and movie[a:a + n] == b"swappointslotdone\0" for c, a, n in tags(at + 4, at + size)):
            continue
        for number, (inner, a, _) in enumerate(tags(at + 4, at + size)):
            if inner != 26 or not movie[a] & 4:
                continue
            bit = 8 * (a + 3 + (2 if movie[a] & 2 else 0))
            for _ in range(2):
                bit, has = take(bit, 1)
                if has:
                    bit, count = take(bit, 5)
                    bit += 2 * (count % 32)
            bit, count = take(bit, 5)
            count %= 32
            bit, x = take(bit, count)
            bit, y = take(bit, count)
            places.append(((at, number), x / 20, y / 20))
    return places


def press(button, *frames):
    return "".join(f"{at}:{button} {at + 6}: " for at in frames)


@unittest.skipUnless(GAME.is_file() and DISC.is_dir(), "sem o jogo do port (JLH_GAME) ou o disco")
class GameTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory(dir=TEMP, ignore_cleanup_errors=True)
        self.addCleanup(folder.cleanup)
        self.folder = Path(folder.name)

    def play(self, language, saves, frames, pad="", *more):
        return subprocess.run([str(GAME), "-", "--disc", str(DISC), *more, "--saves", str(saves), "--options", f"{saves}/", "--controls", "port/input/controls_default.cfg", "--language", language, "--frames", str(frames), "--pad", pad,
                               "--dump", f"{saves}/ram"], cwd=ROOT, capture_output=True, timeout=115)

    def test_a_game_in_it(self):
        """A save made in English opens in Portuguese; there, the pages of the port are in it too, and the choice is kept."""
        saves = self.folder / "saves"
        saves.mkdir()
        done = self.play("english", saves, 2050, press("CROSS", 200, *range(320, 1101, 60), *range(1240, 1701, 60)), "--do", "2000:19A118()")
        self.assertEqual(done.returncode, 0, done.stderr[-500:])
        english = (saves / "ram").read_bytes()
        self.assertIn("Start New Game\0".encode("utf-16-le"), english)
        pad = press("CROSS", 200, 560) + press("DOWN", 660) + press("CROSS", *range(760, 1101, 60))
        pad += press("START", 1500) + press("DOWN", 1580, 1600, 1620) + press("CROSS", 1640) + press("UP", 1700, 1720) + press("RIGHT", 1740) + press("LEFT", 1755) + press("TRIANGLE", 1780)
        done = self.play("portuguese", saves, 1770, pad)
        self.assertEqual(done.returncode, 0, done.stderr[-500:])
        self.assertEqual([line.split()[2] for line in (done.stdout + done.stderr).splitlines() if line.startswith(b"Level loaded")], [b"intro:", b"e1l1a:"])
        ram = (saves / "ram").read_bytes()
        for text in ("Novo Jogo", "Opções", "vazio"):
            self.assertIn(f"{text}\0".encode("utf-16-le"), ram)
            self.assertNotIn(f"{text}\0".encode("utf-16-le"), english)
        self.assertNotIn("Start New Game".encode("utf-16-le"), ram)
        self.assertIn("Menu de Opções\0".encode("latin-1"), ram)  # the heading of the page
        done = self.play("portuguese", saves, 1830, pad)
        self.assertEqual(done.returncode, 0, done.stderr[-500:])
        self.assertIn("language = portuguese\n", (saves / "settings.txt").read_text(encoding="utf-8").replace("\r", ""))

    def test_any_other_file(self):
        """The file is all there is to a language."""
        folder = self.folder / "languages"
        folder.mkdir()
        (folder / "outra.txt").write_text("language\tOutra\nuistrings\tgs5\tVamos lá, irmão\n", encoding="utf-8")
        (folder / "ruim.txt").write_text("language\tRuim\nuistrings\tgs5\n", encoding="utf-8")

        def one(language):
            saves = self.folder / language
            saves.mkdir()
            return self.play(language, saves, 400, press("CROSS", 200), "--languages", str(folder))

        with ThreadPoolExecutor(2) as pool:
            good, bad, unknown = pool.map(one, ("outra", "ruim", "nenhuma"))
        self.assertEqual(good.returncode, 0, good.stderr[-500:])
        ram = (self.folder / "outra/ram").read_bytes()
        self.assertIn("Vamos lá, irmão\0".encode("utf-16-le"), ram)
        self.assertIn("Start New Game\0".encode("utf-16-le"), ram)  # what it lacks
        self.assertEqual(bad.returncode, 21)
        self.assertIn("ruim.txt: line 2", (bad.stdout + bad.stderr).decode("utf-8", "replace"))
        self.assertNotEqual(unknown.returncode, 0)

    def test_beside_the_program(self):
        """Opened as the player does, with the folder `languages` of the package: the names of the files are the ones `language` takes. Wrong on purpose, so that no window opens."""
        shutil.copy(GAME, self.folder / "game.exe"), shutil.copy(GAME.with_name("SDL3.dll"), self.folder)
        shutil.copy(ROOT / "port/input/controls_default.cfg", self.folder / "default_controls.cfg")
        shutil.copytree(FILE.parent, self.folder / "languages")
        shutil.copy(FILE, self.folder / "languages/portuguese.txt")
        (self.folder / "languages/ruim.txt").write_text("language\tRuim\nuistrings\tgs5\n", encoding="utf-8")
        for number, (settings, said) in enumerate((("language = portuguese\nscale = 3\n", "line 2"), ("language = latim\nscale = 3\n", "line 1"), ("language = ruim\n", "ruim.txt: line 2"))):
            with self.subTest(settings):
                data = self.folder / f"data{number}"
                data.mkdir()
                (data / "settings.txt").write_text(settings, encoding="utf-8")
                done = subprocess.run([str(self.folder / "game.exe"), "--game", str(DISC), "--data", str(data)], env={**os.environ, "RECOMPLAUNCHER": "1"}, cwd=self.folder, timeout=60)
                self.assertEqual(done.returncode, 21)
                self.assertIn(said, (data / "game.log").read_text(encoding="utf-8"))


if __name__ == "__main__":
    unittest.main()
