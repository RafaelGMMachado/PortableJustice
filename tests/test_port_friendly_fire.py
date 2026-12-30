"""The powers of a hero do not hit the partner: the searches for targets take the 64-bit kinds of who may be hit (decomp/include/target_mask.h)."""
import struct
import subprocess
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from test_port_free_play import NEW, press
from test_port_psp import DISC, GAME

ROOT = Path(__file__).resolve().parents[1]
PLAYERS, BASE = 0x6C2D60, 0x100000  # 0xB8 bytes a player: health at 0xC, the actor at 0x6C; --dump starts at BASE
ENEMY = 0x10  # the word of bits 32 to 63 of the actor's kinds (actor + 0x54): side of the enemies, and not of the heroes


def attack(button):
    """Player 2 turns to the partner and uses the power of L1 and `button`."""
    return f"2400:START 2406: 2420:LSTICK_DOWN,LSTICK_LEFT 2423: 2450:L1 2460:L1,{button} 2468:L1 2500: "


@unittest.skipUnless(GAME.is_file() and DISC.is_dir(), "sem o jogo do port (JLH_GAME) ou o disco")
class FriendlyFireTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        folder = tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp", ignore_cleanup_errors=True)
        cls.addClassCleanup(folder.cleanup)
        cls.root = Path(folder.name)

    def play(self, name, button, steps=""):
        """(the first player's health, the most it can be seen with, and the actor)."""
        saves, dump = self.root / name, self.root / f"{name}.ram"
        saves.mkdir()
        done = subprocess.run([str(GAME), "-", "--disc", str(DISC), "--saves", str(saves), "--options", str(saves / "options"),
                               "--frames", "2640", "--pad", NEW, "--pad2", attack(button), "--do", steps, "--dump", str(dump)],
                              cwd=ROOT, capture_output=True, text=True, errors="replace", timeout=600)
        self.assertEqual(done.returncode, 0, done.stdout[-2000:] + done.stderr[-2000:])
        ram = dump.read_bytes()
        value = lambda address, form="<I": struct.unpack_from(form, ram, address - BASE)[0]
        self.assertNotEqual(value(PLAYERS + 0xB8 + 0x6C), 0, "the second player did not join")
        return value(PLAYERS + 0xC, "<f"), value(PLAYERS + 0x6C)

    def test_the_powers_of_the_partner(self):
        # CIRCLE and TRIANGLE of Batman reach Superman, who stands beside him
        with ThreadPoolExecutor(3) as pool:
            none = pool.submit(self.play, "none", "R2")  # a button with no power on L1
            usual = {b: pool.submit(self.play, b, b) for b in ("CIRCLE", "TRIANGLE")}
            full, actor = none.result()
            usual = {b: f.result()[0] for b, f in usual.items()}
            # The same powers still hurt him once he is on the enemies' side: they do fire, and they do reach him.
            turned = {b: pool.submit(self.play, f"turned-{b}", b, f"2440:{actor + 0x54:X}={ENEMY:X}") for b in usual}
            turned = {b: f.result()[0] for b, f in turned.items()}
        for button in usual:
            with self.subTest(button=button):
                self.assertEqual(usual[button], full)
                self.assertLess(turned[button], full)


if __name__ == "__main__":
    unittest.main()
