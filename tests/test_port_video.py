"""port/video: os vídeos do disco, decodificados pelo port e pelo ffmpeg. A imagem tem de sair idêntica; o som, a poucas unidades (contas em float)."""
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402
sys.path.insert(0, str(ROOT / "tests"))
import xbox_disc  # noqa: E402

GAME = ROOT / "local-data" / "extracted-run1" / "GAME"
# Nome, quadros comparados e o formato: largura, altura, quadros, ritmo, taxa e canais do som.
MOVIES = {"CS28": (150, "640 336 990 30 48000 2"), "CUTEXBB": (120, "640 448 2050 30 48000 2"), "CUT_INT2": (120, "640 224 7200 60 48000 2"),
          "CUT_SB": (150, "640 224 660 60 48000 2"), "MENU_SEL": (9, "16 2 2 4 18000 1")}


def movie(name):
    return next(GAME.glob(f"CUTS*/{name}.BIK*"), None)


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class VideoTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = build_port.build_tool("video_tool")

    def decode(self, source, frames, folder):
        return subprocess.run([str(self.exe), str(source), str(frames), str(folder / "yuv"), str(folder / "pcm"), str(folder / "rgb")], capture_output=True, text=True, timeout=60)

    @unittest.skipUnless(shutil.which("ffmpeg"), "sem ffmpeg no PATH")
    def test_against_ffmpeg(self):
        for name, (frames, shape) in MOVIES.items():
            source = movie(name)
            if not source:
                self.skipTest("sem os arquivos do disco")
            with self.subTest(name), tempfile.TemporaryDirectory() as tmp:
                folder = Path(tmp)
                done = self.decode(source, frames, folder)
                self.assertEqual(done.returncode, 0, done.stderr)
                self.assertEqual(done.stdout.strip(), shape)
                rate, seconds = float(shape.split()[3]), frames / float(shape.split()[3])
                subprocess.run(["ffmpeg", "-v", "error", "-f", "bink", "-i", str(source), "-map", "0:v", "-frames:v", str(frames), "-fps_mode", "passthrough", "-f", "rawvideo",
                                "-pix_fmt", "yuv420p", str(folder / "yuv2"), "-map", "0:a", "-t", str(seconds), "-f", "s16le", str(folder / "pcm2")], check=True, timeout=60)
                picture = (folder / "yuv").read_bytes()
                self.assertGreater(len(set(picture)), 100 if rate > 4 else 0)
                self.assertTrue(picture == (folder / "yuv2").read_bytes(), "imagem diferente")
                got, want = (list(struct.iter_unpack("<h", (folder / n).read_bytes())) for n in ("pcm", "pcm2"))
                size = min(len(got), len(want))
                self.assertGreaterEqual(size, len(want) * 0.98)
                self.assertGreater(max(abs(a) for a, in want[:size]), 1000)
                self.assertLessEqual(max(abs(a - b) for (a,), (b,) in zip(got, want)), 4)
                self.colors(picture, folder / "rgb", *map(int, shape.split()[:2]))

    @unittest.skipUnless(shutil.which("ffmpeg") and xbox_disc.IMAGE.is_file(), "sem ffmpeg no PATH ou sem o disco de Xbox (JLH_XBOX)")
    def test_the_movies_of_the_xbox(self):
        """The same scene in the two discs: the picture as ffmpeg has it, and the six tracks in the two of the PS2, in its place in time."""
        import numpy as np
        for name, frames in (("CS28", 240), ("CS34A", 301)):
            with self.subTest(name), tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as tmp:
                folder = Path(tmp)
                source = xbox_disc.extract(f"res/{name.lower()}.bik", folder / "x.bik")
                done = self.decode(source, frames, folder)
                self.assertEqual(done.returncode, 0, done.stderr)
                self.assertRegex(done.stdout, r"^640 360 \d+ 30 48000 2")
                read = lambda path, *more: subprocess.run(["ffmpeg", "-v", "error", "-f", "bink", "-i", str(path), *more, "-"], capture_output=True, check=True, timeout=60).stdout
                self.assertTrue((folder / "yuv").read_bytes() == read(source, "-map", "0:v", "-frames:v", str(frames), "-fps_mode", "passthrough", "-f", "rawvideo", "-pix_fmt", "yuv420p"), "imagem diferente")
                got = np.fromfile(folder / "pcm", "<i2").reshape(-1, 2).astype(float)
                tracks = np.stack([np.frombuffer(read(source, "-map", f"0:a:{i}", "-t", str(frames / 30 + 1), "-f", "s16le"), "<i2") for i in range(6)], 1).astype(float)
                self.assertEqual(np.abs(got[:9586]).max(), 0)
                size = min(len(got) - 9586, len(tracks), frames * 1600 - 9586)
                want = np.clip(tracks[:size] @ [[.92, 0], [0, .92], [.45, 0], [0, .45], [.25, .25], [.66, .66]], -32768, 32767)
                self.assertGreater(np.abs(want).max(), 5000)
                self.assertLess(np.abs(got[9586:9586 + size] - want).max(), 12)
                usual = np.frombuffer(read(movie(name), "-map", "0:a", "-t", str(frames / 30), "-f", "s16le"), "<i2").reshape(-1, 2).astype(float)[:9586 + size]
                near = {shift: np.corrcoef(got[20000 + shift:len(usual) - 2000 + shift, 0], usual[20000:len(usual) - 2000, 0])[0, 1] for shift in (-1600, 0, 1600)}
                self.assertGreater(near[0], 0.9)
                self.assertLess(max(near[-1600], near[1600]), 0.8)
                self.assertAlmostEqual(np.log2(got[:len(usual)].std() / usual.std()), 0, delta=0.3)

    def colors(self, picture, path, width, height):
        """O último quadro em RGB, pela fórmula da BT.601."""
        size, half = width * height, width // 2
        last = picture[-(size + 2 * (half * (height // 2))):]
        rgb = path.read_bytes()
        for i in range(0, size, 997 if size > 1000 else 1):
            x, y = i % width, i // width
            chroma = y // 2 * half + x // 2
            light, u, v = 1.16438 * (last[i] - 16), last[size + chroma] - 128, last[size + half * (height // 2) + chroma] - 128
            want = (light + 1.59603 * v, light - 0.39176 * u - 0.81297 * v, light + 2.01723 * u)
            for a, b in zip(rgb[4 * i:4 * i + 4], (*want, 128)):
                self.assertAlmostEqual(a, min(255, max(0, b)), delta=1.1)

    def test_broken_files(self):
        """Um arquivo cortado ou estragado dá erro, e não uma queda."""
        source = movie("CS28")
        if not source:
            self.skipTest("sem os arquivos do disco")
        data = bytearray(source.read_bytes()[:400000])
        first = struct.unpack_from("<I", data, 56)[0] & ~1
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp)
            whole = source.stat().st_size
            for kind, message in {0: "tabela de quadros", 1: "tipo de bloco", 2: "faltam valores", 3: "acabou antes da hora", 5: "tipos de bloco demais", 40: "movimento para fora", 55: "movimento para fora", 158: "movimento para fora", 398: "movimento para fora"}.items():
                bad = bytearray(data) + bytes(whole - len(data) if kind else 0)  # 0: cortado; os outros, com bits trocados
                for at in range(first + 3000 + 511 * kind, len(data), 7919 + kind) if kind else ():
                    bad[at] ^= 1 << kind % 8
                (folder / "bad").write_bytes(bad)
                done = subprocess.run([str(self.exe), str(folder / "bad"), "60", str(folder / "yuv"), str(folder / "pcm")], capture_output=True, text=True, encoding="utf-8", timeout=60)
                self.assertEqual(done.returncode, 1, (kind, done.stderr))
                self.assertIn(message, done.stderr)


if __name__ == "__main__":
    unittest.main()
