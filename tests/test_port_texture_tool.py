"""The tool that makes a texture pack from a folder of PNGs (port/textures/tool): what it compresses, against the decoder of Pillow, and what it leaves out."""
import io
import json
import os
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

NAME = "0123456789abcde{:x}-0a0b0c0d"


def smooth(seed, width, height, cells=9):
    small = np.random.default_rng(seed).integers(0, 256, (cells, cells, 4), np.uint8)
    return np.asarray(Image.fromarray(small, "RGBA").resize((width, height), Image.BICUBIC))


def noise(found, expected):
    """In decibels: 40 is hard to see."""
    return 10 * np.log10(255**2 / max(((found.astype(float) - expected) ** 2).mean(), 1e-9))


def usual(pixels):
    """The same picture in BC3, by Pillow: what the tool has to do better than."""
    file = io.BytesIO()
    Image.fromarray(pixels, "RGBA").save(file, "DDS", pixel_format="DXT5")
    return np.asarray(Image.open(file).convert("RGBA"))


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class PackToolTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tool = build_port.build_tool("pack_tool")

    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.source = Path(folder.name) / "Ruas à noite"
        self.pack = self.source.with_name("Ruas à noite-pack")
        self.source.mkdir()

    def make(self, code=0, folder=None, language="pt"):
        done = subprocess.run([str(self.tool), str(folder or self.source)], capture_output=True, timeout=120, env={**os.environ, "JLH_TOOL_LANGUAGE": language})
        said = done.stdout.decode("utf-8")
        self.assertEqual(done.returncode, code, said)
        return said

    def save(self, i, pixels, name="{}.png"):
        path = self.source / name.format(NAME.format(i))
        path.parent.mkdir(parents=True, exist_ok=True)
        Image.fromarray(pixels.astype(np.uint8), "RGBA").save(path)
        return path

    def opened(self, i, name="{}.dds"):
        with Image.open(self.pack / name.format(NAME.format(i))) as image:
            return np.asarray(image.convert("RGBA")).astype(int)

    def test_the_pictures_look_the_same(self):
        opaque, clear, apart, flat = smooth(1, 128, 64).copy(), smooth(2, 64, 64).copy(), smooth(3, 64, 64, 5).copy(), np.zeros((8, 8, 4), np.uint8)
        opaque[..., 3] = 255
        clear[..., 3] = np.where(np.add.outer(np.arange(64), np.arange(64)) % 23 < 9, 0, 255)  # hard edges, with colors under what is not there
        apart[..., 3] = 255 - np.arange(64) * 4  # it goes its own way
        flat[:] = (13, 200, 77, 129)
        for i, pixels in enumerate((opaque, clear, apart, flat)):
            self.save(i, pixels)
        self.assertIn("4 comprimidas, 0 como estavam, 0 que não mudaram, 0 com problema", self.make())
        for i, pixels in enumerate((opaque, clear, apart)):
            self.assertGreater(noise(self.opened(i), pixels), noise(usual(pixels), pixels) + 5, str(i))
        self.assertLessEqual(np.abs(self.opened(3) - flat).max(), 1)
        self.save(4, smooth(9, 256, 256, 4))  # as a texture made larger
        self.make()
        self.assertGreater(noise(self.opened(4), smooth(9, 256, 256, 4)), 44)
        # An empty point that is not empty any more draws the grid of the blocks on the screen.
        for i, pixels in ((0, opaque), (1, clear)):
            np.testing.assert_array_equal(self.opened(i)[..., 3], pixels[..., 3])

    def test_the_blocks_have_the_two_modes(self):
        """Pillow only says that the picture is right: if one of the ways were never used, nobody would know."""
        pixels = smooth(3, 64, 64, 5).copy()
        pixels[..., 3] = np.random.default_rng(4).integers(0, 256, (64, 64))
        self.save(0, pixels), self.save(1, smooth(1, 64, 64))
        self.make()
        modes = set()
        for i in range(2):
            blocks = np.frombuffer((self.pack / f"{NAME.format(i)}.dds").read_bytes()[148:], np.uint8).reshape(-1, 16)[:, 0].astype(int)
            modes |= {int(b & -b) for b in blocks}
        self.assertEqual(modes, {32, 64})

    def test_the_smaller_levels(self):
        pixels = smooth(6, 64, 16, 3)
        self.save(0, pixels)
        self.make()
        data = (self.pack / f"{NAME.format(0)}.dds").read_bytes()
        height, width = struct.unpack_from("<2I", data, 12)
        self.assertEqual((width, height, struct.unpack_from("<I", data, 28)[0], struct.unpack_from("<4I", data, 128)), (64, 16, 7, (98, 3, 0, 1)))
        blocks = [(max(64 >> i, 1) + 3) // 4 * ((max(16 >> i, 1) + 3) // 4) for i in range(7)]
        self.assertEqual(len(data), 148 + 16 * sum(blocks))
        second = bytearray(data[:148]) + data[148 + 16 * blocks[0]:][:16 * blocks[1]]
        struct.pack_into("<2I", second, 12, 8, 32), struct.pack_into("<I", second, 28, 1)
        path = self.source.parent / "second.dds"
        path.write_bytes(second)
        half = pixels.astype(int).reshape(8, 2, 32, 2, 4).mean((1, 3))
        with Image.open(path) as image:
            self.assertGreater(noise(np.asarray(image.convert("RGBA")), half), 30)

    def test_what_goes_as_it_is_and_what_is_left_out(self):
        good = self.save(0, smooth(1, 16, 16), "scenery/{}_wall.png")
        odd = self.save(1, smooth(1, 30, 16))
        (self.source / f"{NAME.format(2)}.png").write_bytes(good.read_bytes()[:-40])
        (self.source / "wall.png").write_bytes(good.read_bytes())
        (self.source / "notes.txt").write_text("x")
        self.save(3, smooth(1, 16, 16), "a/b/c/d/e/f/g/{}.png")
        said = self.make(1)
        self.assertIn("1 comprimidas, 1 como estavam, 0 que não mudaram, 4 com problema", said)
        for words in ("wall.png", "notes.txt", "PNG cortado", "múltiplos de 4", "não olha tantas pastas"):
            self.assertIn(words, said)
        files = {path.relative_to(self.pack).as_posix() for path in self.pack.rglob("*") if path.is_file()}
        self.assertEqual(files, {"pack.json", f"scenery/{NAME.format(0)}_wall.dds", odd.name})
        self.assertEqual((self.pack / odd.name).read_bytes(), odd.read_bytes())
        self.assertEqual(json.loads((self.pack / "pack.json").read_text(encoding="utf-8"))["name"], "Ruas à noite")

    def test_in_english(self):
        good = self.save(0, smooth(1, 16, 16))
        self.save(1, smooth(1, 30, 16))
        (self.source / f"{NAME.format(2)}.png").write_bytes(good.read_bytes()[:-40])
        (self.source / "wall.png").write_bytes(b"")
        said = self.make(1, language="en")
        for words in ("1 compressed, 1 as they were, 0 that did not change, 2 with a problem", "PNG cut short or damaged", "multiples of 4", "wall.png", "Before you share it", "It did not work"):
            self.assertIn(words, said)
        self.assertIn("there is no image", self.make(1, self.empty(), "en"))

    def empty(self):
        folder = self.source.with_name("nothing")
        folder.mkdir()
        return folder

    def test_the_second_time(self):
        first, second = self.save(0, smooth(1, 16, 16)), self.save(1, smooth(2, 16, 16))
        self.make()
        (self.pack / "pack.json").write_text('{"name": "Mine"}')
        self.assertIn("0 comprimidas, 0 como estavam, 2 que não mudaram", self.make())
        before = self.opened(1)
        self.save(1, smooth(3, 16, 16))
        os.utime(second, (1e9, 1e9))  # an older picture is another picture
        first.unlink()
        self.save(2, smooth(4, 16, 16))
        said = self.make()
        self.assertIn("2 comprimidas, 0 como estavam, 0 que não mudaram", said)
        self.assertIn(f"apague se não quiser mais): {NAME.format(0)}.dds", said)
        self.assertTrue((self.pack / f"{NAME.format(0)}.dds").exists())
        self.assertGreater(np.abs(self.opened(1) - before).mean(), 5)
        self.assertEqual((self.pack / "pack.json").read_text(), '{"name": "Mine"}')
        # From a picture that can be compressed to one that cannot: only one of them stays.
        self.save(2, smooth(4, 18, 16))
        self.make()
        self.assertEqual([path.suffix for path in self.pack.glob(NAME.format(2) + "*")], [".png"])
        # What is ready wins over the picture that it came from.
        ready = (self.pack / f"{NAME.format(1)}.dds").read_bytes()
        self.save(1, smooth(8, 16, 16))
        (self.source / f"{NAME.format(1)}.dds").write_bytes(ready)
        self.make()
        self.assertEqual((self.pack / f"{NAME.format(1)}.dds").read_bytes(), ready)

    def test_a_folder_that_does_not_serve(self):
        self.assertIn("não há nenhuma imagem", self.make(1))
        self.assertFalse(self.pack.exists())
        self.assertIn("arraste uma pasta", self.make(1, self.source / "nothing"))
        self.save(0, smooth(1, 16, 16))
        self.make()
        self.assertIn("já é um pacote pronto", self.make(1, self.pack))


if __name__ == "__main__":
    unittest.main()
