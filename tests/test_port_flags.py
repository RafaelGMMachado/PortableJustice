"""The 64 flags of an object on the PC: a console register carries all of them through a C declaration with 32 bits, the PC does not. A function that
reads the flags (FUN_00188fc8) and writes them back (FUN_00188fd0) must declare both with 64 bits, or it ruins the upper half."""
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402
from function_names import plain  # noqa: E402

SOURCES = ROOT / "decomp/src"
WIDE = re.compile(r"\blong\b|\b[su]64\w*\b")
# function -> the flags it leaves, from the ones there were
SMALL = {"00183178": "f | 0x200000", "001d3128": "f & ~0x800000LL", "00258c58": "f | 0x228280", "00267640": "f | 0x200200", "0029d0b8": "f | 0x4000000",
         "0029d108": "f | 0x4000000"}
MAIN = """
#include <cstdio>
#include <initializer_list>
extern "C" {
long long flags;
int thing[256];
int D_003FAF58;
int FUN_00174bc8(void*, int, int) { return 0; }
int FUN_00181df0(int) { return 0; }
int FUN_00188890(int) { return 0; }
long long FUN_00188fc8(void*) { return flags; }
void FUN_00188fd0(void*, long long value) { flags = value; }
%s
}
int main() {
    int* holder = thing;
    int bad = 0;
    for (const long long f : {0x0000005080011010LL, 0x00000008FF7FFFFFLL, -1LL, 0LL, 0x7FFFFFFF00000000LL}) {
%s
    }
    return bad;
}
"""


def on_pc(text):
    """The source as the PC sees it: without comments and the branches of the console."""
    text = re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)
    lines, kept = [], []
    for line in text.splitlines():
        word = line.strip()
        if word.startswith("#if"):
            kept.append({"#ifdef __mips__": False, "#ifndef __mips__": True}.get(word))
        elif word.startswith("#else") and kept[-1] is not None:
            kept[-1] = not kept[-1]
        elif word.startswith("#endif"):
            kept.pop()
        elif False not in kept:
            lines.append(line)
    return "\n".join(lines)


def narrow(text):
    text = on_pc(text)
    if not re.search(r"(?<!void )\bFUN_00188fd0\s*\(", text):
        return []
    result = []
    for found in re.finditer(r"(?:^|[;\n])([\w \t*]+?)\bFUN_00188(fc8|fd0)\s*\(([^()]*)\)\s*;", text):
        if not found[1].strip() or re.search(r"\breturn\b", found[1]):
            continue
        if not WIDE.search(found[1] if found[2] == "fc8" else found[3].split(",")[-1]):
            result.append(" ".join(found[0].split()))
    return result


class FlagsTest(unittest.TestCase):
    def test_declarations(self):
        users = 0
        for path in sorted(SOURCES.glob("FUN_*.c")):
            text = plain(path.read_text(encoding="utf-8", errors="replace"))
            if "FUN_00188fd0" in text and "FUN_00188fc8" in text:
                users += 1
                self.assertEqual(narrow(text), [], path.name)
        self.assertGreater(users, 100)

    def test_the_check_sees_a_narrow_one(self):
        self.assertEqual(len(narrow("extern int FUN_00188fc8(void *);\nextern void FUN_00188fd0(void *, long long);\nvoid f(void *o) { FUN_00188fd0(o, FUN_00188fc8(o) | 1); }")), 1)

    @unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
    def test_upper_half_is_kept(self):
        declared = "\n".join(f"void FUN_{name}(void*);" for name in SMALL)
        calls = "\n".join(f'flags = f, FUN_{name}({"&holder" if name == "001d3128" else "thing"}); if (flags != ({after})) std::printf("{name} %llx %llx\\n", f, flags), bad = 1;'
                          for name, after in SMALL.items())
        with tempfile.TemporaryDirectory() as folder:
            main, program = Path(folder) / "main.cpp", Path(folder) / "t.exe"
            main.write_text(MAIN % (declared, calls), encoding="utf-8")
            objects = []
            for name in SMALL:
                objects.append(str(Path(folder) / f"{name}.o"))
                subprocess.run([build_port.compiler(), "cc", "-target", "x86-windows-gnu", "-std=gnu99", "-O1", "-w", "-c", str(SOURCES / f"FUN_{name}.c"), "-o", objects[-1]], check=True)
            subprocess.run([build_port.compiler(), "c++", "-target", "x86-windows-gnu", "-std=c++20", "-O1", "-w", str(main), *objects, "-o", str(program)], check=True)
            result = subprocess.run([str(program)], capture_output=True, text=True)
        self.assertEqual((result.returncode, result.stdout), (0, ""))


if __name__ == "__main__":
    unittest.main()
