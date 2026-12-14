"""port/game/water: a versão nativa da FUN_00100000 contra o código original do ELF, executado instrução por instrução."""
import hashlib
import random
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tests"))
import build_port  # noqa: E402
import ee_interp  # noqa: E402

START, BASE = 0x00100000, 0x01000000
HEIGHT, VELOCITY, GRID, MASK = 33 * 40, 33 * 32, (33 * 40 + 33 * 32) * 2, 2 * 32 * 2  # s16, s16, bytes, bytes


def original(machine, grid, mask):
    """Executa a FUN_00100000 do jogo sobre a grade."""
    machine.ram[BASE:BASE + GRID + len(mask)] = grid + mask
    machine.call(START, BASE + 80, BASE + HEIGHT * 2 + 64, BASE + GRID)  # alturas e velocidades na linha 0; máscara
    return bytes(machine.ram[BASE:BASE + GRID])


def case(seed):
    """Grade e máscara aleatórias; a amplitude varia até o limite de 16 bits, onde tudo satura."""
    rng = random.Random(seed)
    size = (50, 3000, 32767)[seed % 3]
    values = [rng.randint(-size - (size == 32767), size) for _ in range(HEIGHT + VELOCITY)]
    wet = (0xFFFF, None)[seed % 2]
    mask = [rng.getrandbits(16) if wet is None else wet for _ in range(64)]
    return struct.pack(f"<{len(values)}h", *values), struct.pack("<64H", *mask)


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class WaterTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = build_port.build_tool("water_tool")

    def native(self, grid, mask, steps=1):
        with tempfile.TemporaryDirectory() as tmp:
            source, target = Path(tmp, "in.bin"), Path(tmp, "out.bin")
            source.write_bytes(grid + mask)
            subprocess.run([str(self.exe), "step", str(source), str(target), str(steps)], check=True, timeout=60)
            return target.read_bytes()

    def test_task_selftest(self):
        result = subprocess.run([str(self.exe), "selftest"], capture_output=True, text=True, encoding="utf-8", timeout=60)
        self.assertNotIn("FALHOU", result.stdout)
        self.assertEqual(result.returncode, 0, result.stdout)

    def test_known_result(self):
        # Resumo do resultado do código original (conferido no teste seguinte), para quem não tem o ELF.
        digest = hashlib.sha256(b"".join(self.native(*case(seed), steps=4) for seed in range(6))).hexdigest()
        self.assertEqual(digest, "40acab7f30c06df6d46b9331df06e9130b83a63fc32bb348e1341a57f9b78745")

    @unittest.skipUnless(ee_interp.ELF.is_file(), "sem o executável do jogo em local-data/target")
    def test_matches_the_original_code(self):
        machine = ee_interp.Machine(ee_interp.load_elf())
        for seed in range(24):
            grid, mask = case(seed)
            want = grid
            for _ in range(4):
                want = original(machine, want, mask)
            self.assertNotEqual(want, grid)
            self.assertEqual(self.native(grid, mask, steps=4), want, f"semente {seed}")


if __name__ == "__main__":
    unittest.main()
