"""port/platform: memória do EE, relógio e kernel (autotestes nativos em i386) + a decisão de memória documentada."""
import os
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402


def run(exe, *args, env=None):
    result = subprocess.run([str(exe), *args], capture_output=True, text=True, encoding="utf-8", errors="replace",
                            env=env, timeout=120)
    return result.returncode, result.stdout


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class PlatformTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = build_port.build_tool("ee_tool")

    def selftest(self, name):
        code, out = run(self.exe, name)
        failed = [line for line in out.splitlines() if line.startswith("FALHOU")]
        self.assertEqual(failed, [], out)
        self.assertEqual(code, 0, out)
        self.assertTrue(out.rstrip().endswith("resultado: ok"), out)
        return out

    def test_memory_selftest(self):
        out = self.selftest("memory-selftest")
        self.assertIn("info pointer_bytes=4", out)  # o alvo é i386

    def test_clock_selftest(self):
        self.selftest("clock-selftest")

    def test_kernel_selftest(self):
        self.selftest("kernel-selftest")

    def test_two_runs_are_identical(self):
        for name in ("memory-selftest", "clock-selftest", "kernel-selftest"):
            self.assertEqual(run(self.exe, name), run(self.exe, name), name)

    def test_unknown_command_is_refused(self):
        self.assertEqual(run(self.exe, "nada")[0], 2)

    def test_probe_reports_each_fixed_mapping(self):
        code, out = run(self.exe, "memory-probe")
        self.assertEqual(code, 0)
        probes = [line for line in out.splitlines() if line.startswith("probe ")]
        self.assertGreaterEqual(len(probes), 8)
        for line in probes:
            self.assertRegex(line, r"base=0x[0-9A-F]{8} size=0x[0-9A-F]{8} (ok|falhou)")
        # O medido só vale como decisão se o texto de decisão existir e citar o modelo escolhido.
        readme = (ROOT / "port" / "platform" / "README.md").read_text(encoding="utf-8")
        self.assertIn("base + deslocamento", readme)


class DocsHygieneTest(unittest.TestCase):
    def test_no_drive_paths_in_port_files(self):
        pattern = re.compile(r"(?<![A-Za-z0-9])[A-Za-z]:[\\/]")
        offenders = []
        folders = [ROOT / "port" / "platform", ROOT / "port" / "filesystem", ROOT / "port" / "input",
                   ROOT / "docs" / "port"]
        files = [ROOT / "port" / "README.md"] + [p for f in folders for p in f.rglob("*") if p.is_file()]
        for path in files:
            for number, line in enumerate(path.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
                if pattern.search(line):
                    offenders.append(f"{path.relative_to(ROOT)}:{number}")
        self.assertEqual(offenders, [])


if __name__ == "__main__":
    unittest.main()
