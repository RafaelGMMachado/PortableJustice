"""The first fight against Brainiac: once his health is gone he has to come back in the second form. And no file of the
game may write to what it declares constant: the compiler of the PC takes the writes away."""
import os
import re
import struct
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
GAME = Path(os.environ.get("JLH_GAME", ROOT / "local-data/build/game-app/game.exe"))
STATE = ROOT / "local-data/build/game-app/frames/0/state.bin"
BOSS, MARKS, DIE = 0x3F9A88, 0x3FBBC8, 0x2D4548
TIMES = [120, 180, 300, 480, 540, 840, 960, 1020, 1050]


def written_constants(text):
    """Names declared const in a C file and then written through a cast."""
    text = re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)
    if "#ifdef __mips__" in text:  # o que só o PS2 compila não conta
        text = re.sub(r"#ifdef __mips__\n(?:(?!#endif|#else).)*#else\n((?:(?!#endif).)*)#endif", r"\1", text, flags=re.S)
    names = set()
    for found in re.finditer(r"^\s*(?:extern\s+|static\s+)?const\s+[A-Za-z_]\w*\s+([^;=(){}*]+);", text, flags=re.M):
        names.update(part.split("[")[0].strip() for part in found[1].split(","))
    writes = (r"INIT\w*\([^;\n]*\b{0}\b", r"\(\s*\w+\s*\*+\s*\)\s*&\s*{0}\b\s*\)?\s*(?:\[[^\]]*\])?\s*[+\-|&^*/]?=(?!=)")
    return sorted(name for name in names if name and any(re.search(p.format(re.escape(name)), text) for p in writes))


class ConstantsTest(unittest.TestCase):
    def test_the_search_finds_one(self):
        self.assertEqual(written_constants("extern const s32 A, B;\nvoid f(void) {\n    INIT(G, A, 1)\n    *(s32 *)&B = 2;\n}\n"), ["A", "B"])

    def test_no_file_writes_to_a_constant(self):
        bad = {path.name: found for path in (ROOT / "decomp/src").glob("*.c")
               if (found := written_constants(path.read_text(encoding="utf-8", errors="replace")))}
        self.assertEqual(bad, {})


@unittest.skipUnless(GAME.exists() and STATE.exists(), "sem o jogo construído ou sem o estado")
class SecondFormTest(unittest.TestCase):
    def run_game(self, folder, frames, steps):
        dump = Path(folder) / "ram.bin"
        pad = "".join(f"{at}:CROSS {at + 6}: " for at in range(2200, 2900, 60))  # o aviso do começo da fase
        done = subprocess.run([str(GAME), str(STATE), "--frames", str(frames), "--levels", "5:e1l7", "--pad", pad, "--do", steps, "--dump", str(dump)],
                              cwd=ROOT, capture_output=True, timeout=300)
        self.assertEqual(done.returncode, 0, done.stdout[-600:])
        ram = dump.read_bytes()
        return lambda address: struct.unpack_from("<i", ram, address - 0x100000)[0]

    def test_the_second_form_comes(self):
        # O estado de onde o teste parte já passou por esta luta: os marcos voltam a zero, como numa partida nova.
        fresh = " ".join(f"5:{MARKS + 4 * i:X}=0" for i in range(18))
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as folder:
            word = self.run_game(folder, 3100, fresh)
            boss = word(BOSS)
            self.assertEqual([word(MARKS + 4 * i) for i in range(18)], [0] * 18)
            self.assertEqual(word(boss + 0x554), 0)
            word = self.run_game(folder, 4800, f"{fresh} 3200:{DIE:X}({boss:X})")
        self.assertEqual([word(MARKS + 8 * i) for i in range(9)], TIMES)
        self.assertEqual(word(boss + 0x554), 1)


if __name__ == "__main__":
    unittest.main()
