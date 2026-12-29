"""tools/build_port.py: suites that use the same tool can run at the same time."""
import subprocess
import sys
import tempfile
import threading
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from unittest import mock

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402


@unittest.skipUnless(build_port.compiler(), "sem o zig")
class BuildToolTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name).resolve()
        self.out = self.root / "out"
        (self.root / "port" / "mini").mkdir(parents=True)
        (self.root / "decomp" / "include").mkdir(parents=True)
        self.write("main.cpp", '#include <cstdio>\n#include <cstdlib>\n#include "answer.hpp"\n#include <windows.h>\n'
                               'int main(int n, char** a) { if (n > 1) Sleep(std::atoi(a[1])); std::printf("%d", kAnswer); }\n')
        self.write("answer.hpp", "constexpr int kAnswer = 1;\n")
        for what in (mock.patch.object(build_port, "ROOT", self.root), mock.patch.object(build_port, "PORT", self.root / "port"),
                     mock.patch.dict(build_port.TOOLS, {"mini": ("mini", ())}), mock.patch.object(build_port, "stamp_of", self.stamp)):
            what.start()
            self.addCleanup(what.stop)
        self.zig = mock.patch.object(build_port, "run_zig", side_effect=build_port.run_zig).start()
        self.addCleanup(mock.patch.stopall)

    stamp_of = staticmethod(build_port.stamp_of)

    def stamp(self, name, zig):
        with mock.patch.object(build_port, "__file__", str(self.root / "port/mini/main.cpp")):  # the real one is outside this root
            return self.stamp_of(name, zig)

    def write(self, name, text):
        (self.root / "port" / "mini" / name).write_text(text)

    def make(self):
        return build_port.build_tool("mini", self.out)

    def answer(self, exe, *args):
        return subprocess.run([str(exe), *args], capture_output=True, text=True, check=True).stdout

    def test_only_what_changed_is_made_again(self):
        self.assertEqual(self.answer(self.make()), "1")
        self.assertEqual(self.answer(self.make()), "1")
        self.assertEqual(self.zig.call_count, 1)
        self.write("answer.hpp", "constexpr int kAnswer = 2;\n")
        self.assertEqual(self.answer(self.make()), "2")
        self.write("answer.hpp", "constexpr int kAnswer = ;\n")
        with self.assertRaises(build_port.BuildError):
            self.make()
        self.write("answer.hpp", "constexpr int kAnswer = 2;\n")
        self.assertEqual(self.answer(self.make()), "2")
        self.assertEqual(self.zig.call_count, 4)  # after an error nothing is taken for granted

    def test_many_at_once_make_it_one_time(self):
        with ThreadPoolExecutor(4) as pool:
            exes = list(pool.map(lambda _: self.make(), range(4)))
        self.assertEqual([self.answer(exe) for exe in exes], ["1"] * 4)
        self.assertEqual(self.zig.call_count, 1)

    def test_a_tool_in_use_is_replaced_when_it_ends(self):
        exe = self.make()
        running = subprocess.Popen([str(exe), "4000"], stdout=subprocess.PIPE, text=True)
        self.addCleanup(running.stdout.close)
        self.write("answer.hpp", "constexpr int kAnswer = 2;\n")
        failed = []

        def again():
            try:
                self.make()
            except Exception as error:
                failed.append(error)
        maker = threading.Thread(target=again)
        maker.start()
        self.assertEqual(running.communicate()[0], "1")
        maker.join()
        self.assertEqual((failed, self.answer(exe)), ([], "2"))


if __name__ == "__main__":
    unittest.main()
