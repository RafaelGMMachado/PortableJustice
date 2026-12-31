"""O importador de saves (port/saves) e a pasta para outro PC (tools/package.py). Os cartões de memória são inventados aqui."""
import os
import hashlib
import random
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
import package  # noqa: E402

NAME = "BASLUS-21304"
EMPTY = b"empty".ljust(16, b"\0") + b"\1" + bytes(0x23)


def slot(seed, wrong=0):
    """Um espaço com conteúdo sorteado e a soma que o jogo confere."""
    data = random.Random(seed).randbytes(0xD000)
    return data + struct.pack("<i", sum(byte - 256 if byte > 127 else byte for byte in data) + wrong)


def entry(level, hero0=0, hero1=2, difficulty=1):
    return level.encode().ljust(16, b"\0") + bytes((0, hero0, hero1, difficulty)) + bytes(range(0x20))


def save(slots):
    """Os arquivos de uma pasta de save: {número: (índice, dados)}."""
    files = {NAME: b"".join(slots[i][0] if i in slots else EMPTY for i in range(6)), "icon.sys": b"PS2D" * 241, "ps2icon.ico": bytes(range(256)) * 9}
    return files | {f"slot{i}.bin": slots[i][1] if i in slots else bytes(0xD004) for i in range(6)}


def digests(files):
    """Para comparar: a diferença entre arquivos inteiros levaria minutos para ser escrita."""
    return {name: hashlib.sha1(data).hexdigest() for name, data in files.items()}


def card(folders, spare=16, seed=1):
    """Um cartão de 8 MB com os arquivos espalhados pelos blocos, fora de ordem."""
    clusters, first = 8192, 41
    content, table = {}, {}
    free = list(range(1, 7000))
    random.Random(seed).shuffle(free)

    def put(data, start=None):
        chain = [start if start is not None else free.pop()] + [free.pop() for _ in range(max(0, (len(data) - 1) // 1024))]
        for i, cluster in enumerate(chain):
            content[first + cluster] = data[1024 * i:1024 * i + 1024].ljust(1024, b"\0")
            table[cluster] = chain[i + 1] | 0x80000000 if i + 1 < len(chain) else 0xFFFFFFFF
        return chain[0]

    def item(mode, size, start, name):
        return struct.pack("<2I8xI", mode, size, 0)[:16] + struct.pack("<I", start) + bytes(0x2C) + name.encode().ljust(0x1C0, b"\0")

    root = []
    for name, files in folders.items():
        rows = [item(0x8427, 0, 0, "."), item(0x8427, 0, 0, "..")] + [item(0x8497, len(data), put(data), file) for file, data in files.items()]
        rows.append(item(0x0497, 999, 5, "slot0.bin"))  # apagado: sem o bit 0x8000
        root.append(item(0x8427, len(rows), put(b"".join(rows)), name))
    put(b"".join([item(0x8427, len(root) + 2, 0, "."), item(0x8427, 0, 0, "..")] + root), 0)
    lists = [struct.pack("<256I", *(table.get(256 * i + k, 0x7FFFFFFF) for k in range(256))) for i in range(32)]
    for i, data in enumerate(lists):
        content[9 + i] = data
    content[8] = struct.pack("<256I", *range(9, 41), *[0xFFFFFFFF] * 224)
    head = (b"Sony PS2 Memory Card Format 1.2.0.0".ljust(40, b"\0") + struct.pack("<4H4I", 512, 2, 16, 0xFF00, clusters, first, 8135, 0)).ljust(80, b"\0") + struct.pack("<32I", 8, *[0] * 31)
    content[0] = head.ljust(1024, b"\0")
    blank = bytes(1024)
    return b"".join(content.get(i, blank)[at:at + 512] + b"\xEE" * spare for i in range(clusters) for at in (0, 512))


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class SavesTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tool = build_port.build_tool("import_tool")

    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.game = Path(self.temporary.name) / "Liga da Justiça"
        self.data = self.game / "recompdata"  # there the game keeps everything
        self.game.mkdir()
        shutil.copy(self.tool, self.game / "importar.exe")
        (self.data / "saves").mkdir(parents=True)
        self.mine = self.data / "saves" / NAME
        self.source = save({0: (entry("e1l1b"), slot(1)), 1: (entry("e6l1", 8, 7, 5), slot(2)), 3: (entry("e2l1"), slot(3, wrong=1))})

    def run_tool(self, source, answers, language="pt"):
        done = subprocess.run([str(self.game / "importar.exe"), str(source)], input="\n".join(answers).encode() + b"\n", capture_output=True, timeout=60, env={**os.environ, "JLH_TOOL_LANGUAGE": language})
        return done.returncode, done.stdout.decode("utf-8")

    def write(self, data, name="cartão 1.ps2"):
        path = Path(self.temporary.name) / name
        path.write_bytes(data)
        return path

    def files(self, folder=None):
        return digests({path.name: path.read_bytes() for path in (folder or self.mine).iterdir()})

    def test_both_kinds_of_card(self):
        for spare in (0, 16):
            with self.subTest(spare=spare):
                shutil.rmtree(self.mine, ignore_errors=True)
                data = card({"BASLUS-21087": {"x": b"1" * 3000}, NAME: self.source}, spare)
                path = self.write(data)
                code, text = self.run_tool(path, ["2", "5", "0"])
                self.assertEqual(code, 0, text)
                self.assertIn("2. episódio 6, fase 1, Green Lantern (Hal) e Green Lantern (Kyle), Superhero", text)
                self.assertIn("1. episódio 1, fase 1-B, Superman e Batman, Easy", text)
                want = save({4: (entry("e6l1", 8, 7, 5), slot(2))})
                self.assertEqual(self.files(), digests(want))
                self.assertTrue(path.read_bytes() == data, "mexeu no cartão")
                self.assertFalse((self.data / "saves" / "backup").exists())

    def test_in_english(self):
        path = self.write(card({NAME: self.source}))
        code, text = self.run_tool(path, ["4", "1", "3", "1", "3", "n", "1", "3", "y", "0"], "en")
        self.assertEqual(code, 0, text)
        for words in ("1. episode 1, level 1-B, Superman and Batman, Easy", "3. empty", "[DAMAGED]", "That slot is empty or damaged", "Go on? (y/n)", "Done: it is in slot 3."):
            self.assertIn(words, text)
        self.assertIn("Backup in", self.run_tool(path, ["1", "1", "0"], "en")[1])
        code, more = self.run_tool(self.write(b"x" * 5000, "text.ps2"), ["0"], "en")
        self.assertIn("It did not work: this file is not a formatted PS2 memory card.", more)
        for word in ("espaço", "arquivo", "cartão", "fase", "não"):
            self.assertNotIn(word, (text + more).replace(str(path), ""))

    def test_what_was_there_is_kept(self):
        before = save({0: (entry("e3l1"), slot(7)), 2: (entry("e4l1"), slot(8))})
        self.mine.mkdir()
        for name, data in before.items():
            (self.mine / name).write_bytes(data)
        path = self.write(card({NAME: self.source}))
        code, text = self.run_tool(path, ["1", "3", "n", "0"])
        self.assertEqual((code, self.files()), (0, digests(before)), text)
        code, text = self.run_tool(path, ["1", "3", "s", "2", "2", "0"])
        self.assertEqual(code, 0, text)
        self.assertEqual(self.files(), digests(save({0: (entry("e3l1"), slot(7)), 1: (entry("e6l1", 8, 7, 5), slot(2)), 2: (entry("e1l1b"), slot(1))})))
        kept = list((self.data / "saves" / "backup").iterdir())
        self.assertEqual(len(kept), 1)
        self.assertEqual(self.files(kept[0] / NAME), digests(before))

    def test_from_a_folder(self):
        folder = Path(self.temporary.name) / "outra"
        (folder / NAME).mkdir(parents=True)
        for name, data in self.source.items():
            (folder / NAME / name).write_bytes(data)
        for source in (folder, folder / NAME):
            shutil.rmtree(self.mine, ignore_errors=True)
            self.assertEqual(self.run_tool(source, ["1", "1", "0"])[0], 0)
            self.assertEqual(self.files(), digests(save({0: (entry("e1l1b"), slot(1))})))

    def test_the_saves_of_before(self):
        """An earlier version kept everything next to the program: it goes to the data folder first, so that what comes in does not hide it."""
        shutil.rmtree(self.data)
        before = save({0: (entry("e3l1"), slot(7))})
        (self.game / "saves" / NAME).mkdir(parents=True)
        for name, data in before.items():
            (self.game / "saves" / NAME / name).write_bytes(data)
        self.assertEqual(self.run_tool(self.write(card({NAME: self.source})), ["1", "2", "0"])[0], 0)
        self.assertEqual(self.files(), digests(save({0: (entry("e3l1"), slot(7)), 1: (entry("e1l1b"), slot(1))})))
        self.assertEqual(self.files(self.game / "saves" / NAME), digests(before))

    def test_the_setup_of_the_launcher(self):
        """The step of recomplauncher.json: no questions; every good save of the card, only into a game that has none."""
        def setup(*args):
            done = subprocess.run([str(self.game / "importar.exe"), "--setup", *args, f"--data={self.data}"], stdin=subprocess.DEVNULL, capture_output=True, timeout=60)
            return done.returncode, done.stdout.decode("utf-8")

        self.assertEqual(setup()[0], 0)  # no card picked
        (self.data / "setup.done").unlink()  # "prepare.done": written at every run that works
        self.assertFalse(self.mine.exists())
        code, text = setup(f"--card={self.write(b'x' * 5000, 'texto.ps2')}")
        self.assertEqual((code, text.startswith("wrong-input memcard ")), (1, True), text)
        self.assertFalse(self.mine.exists())
        path = self.write(card({NAME: self.source}))
        code, text = setup(f"--card={path}")
        self.assertEqual((code, "progress 1 2 save(s) imported" in text), (0, True), text)
        want = digests(save({0: (entry("e1l1b"), slot(1)), 1: (entry("e6l1", 8, 7, 5), slot(2))}))  # the damaged one stays out
        self.assertEqual(self.files(), want)
        self.assertTrue((self.data / "setup.done").is_file())
        other = self.write(card({NAME: save({0: (entry("e3l1"), slot(7))})}), "outro.ps2")
        code, text = setup(f"--card={other}")
        self.assertEqual((code, "stay as they are" in text), (0, True), text)
        self.assertEqual(self.files(), want)

    def test_the_folder_of_the_settings(self):
        """`saves =` of the file of now; before the game opens for the first time after an update there is only the one of before."""
        path = self.write(card({NAME: self.source}))
        expected = digests(save({0: (entry("e1l1b"), slot(1))}))
        for file, text, folder in (("configuracao.txt", "escala = 2\nsaves = antes\n", "antes"), ("settings.txt", "scale = 2\nsaves = agora\n", "agora")):
            (self.game / file).write_text(text, encoding="utf-8")
            self.assertEqual(self.run_tool(path, ["1", "1", "0"])[0], 0)
            self.assertEqual(self.files(self.data / folder / NAME), expected)
        self.assertFalse(self.mine.exists())
        (self.data / "settings.txt").write_text("scale = 3\n", encoding="utf-8")
        self.assertIn("há um erro em settings.txt, linha 1", self.run_tool(path, ["1", "1", "0"])[1])

    def test_nothing_changes_when_it_cannot(self):
        good = card({NAME: self.source})
        head = bytearray(good)
        head[0x50:0x54] = struct.pack("<I", 0xFFFFFF)
        cases = {"vazio.ps2": b"", "texto.ps2": b"x" * 5000, "cortado.ps2": good[:-100000], "tabela.ps2": bytes(head), "outro jogo.ps2": card({"BASLUS-21087": {"x": b"1"}})}
        for name, data in cases.items():
            with self.subTest(name):
                code, text = self.run_tool(self.write(data, name), ["1", "1", "0"])
                self.assertEqual(code, 1, text)
                self.assertIn("Não deu certo", text)
                self.assertFalse(self.mine.exists())
        code, text = self.run_tool(self.write(good), ["4", "3", "0"])  # a soma não bate; vazio
        self.assertEqual((code, text.count("vazio ou estragado")), (0, 2), text)
        self.assertFalse(self.mine.exists())
        # Uma pasta com arquivos e sem a lista: não é nossa para mexer.
        self.mine.mkdir()
        (self.mine / "slot0.bin").write_bytes(b"algo")
        self.assertEqual(self.run_tool(self.write(good), ["1", "1", "0"])[0], 1)
        self.assertEqual(self.files(), digests({"slot0.bin": b"algo"}))

    def test_not_with_the_game_open(self):
        shutil.copy(Path(sys.base_prefix) / "python.exe", self.game / "jogo.exe")
        for library in Path(sys.base_prefix).glob("*.dll"):
            shutil.copy(library, self.game)
        other = subprocess.Popen([str(self.game / "jogo.exe"), "-S", "-c", "input()"], stdin=subprocess.PIPE, env={"PYTHONHOME": sys.base_prefix, "SYSTEMROOT": "C:\\Windows"})
        try:
            code, text = self.run_tool(self.write(card({NAME: self.source})), ["1", "1", "0"])
        finally:
            other.communicate(b"\n")
        self.assertIn("O jogo está aberto", text)
        self.assertFalse(self.mine.exists())

    def test_old_folder(self):
        """The saves of before, outside the folder of the game: copied once, never over anything, and left where they were."""
        base = Path(self.temporary.name)
        code, tool = base / "main.cpp", base / "bring.exe"
        code.write_text(f'#include "{(ROOT / "port/saves/old_saves.hpp").as_posix()}"\nint wmain(int, wchar_t** w) {{ return jlh::bringSaves(w[1], w[2]) ? 0 : 1; }}\n', encoding="utf-8")
        subprocess.run([build_port.compiler(), "c++", "-target", build_port.TARGET, "-std=c++20", "-municode", str(code), "-o", str(tool), "-lole32", "-lshell32", "-luuid"], check=True, capture_output=True, timeout=110)
        old, now = base / "Jogos Salvos ação", base / "jogo" / "saves"
        now.parent.mkdir()
        bring = lambda: subprocess.run([str(tool), str(old), str(now)], timeout=30).returncode
        everything = lambda folder: {str(path.relative_to(folder)): path.read_bytes() for path in folder.rglob("*") if path.is_file()}
        self.assertEqual((bring(), now.exists()), (0, False))
        for name, data in {**self.source, "../backup/a/x": b"antes"}.items():
            path = old / NAME / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data)
        before = everything(old)
        for empty in (False, True):  # with no folder, and with the empty one of the package
            if empty:
                shutil.rmtree(now)
                now.mkdir()
            self.assertEqual(bring(), 0)
            self.assertTrue(everything(now) == before == everything(old))
        (now / NAME / "slot0.bin").write_bytes(b"mais novo")
        self.assertEqual(bring(), 0)
        self.assertEqual((now / NAME / "slot0.bin").read_bytes(), b"mais novo")
        self.assertEqual([path.name for path in now.parent.iterdir()], ["saves"])
        shutil.rmtree(now)
        now.parent.rmdir()
        now.parent.write_bytes(b"")  # a file in the way: it cannot be done
        self.assertEqual(bring(), 1)

    def test_package(self):
        base = Path(self.temporary.name)
        disc, out, program = base / "d", base / "package", base / "p.exe"
        (disc / "GAME" / "DATA").mkdir(parents=True)
        (disc / "mc0").mkdir()
        for name in ("SLUS_213.04;1", "SYSTEM.CNF;1", "GAME/DATA/A.LMP;1", "mc0/save"):
            (disc / name).write_bytes(name.encode())
        program.write_bytes(b"um")
        names = lambda: {str(path.relative_to(out)).replace("\\", "/") for path in out.rglob("*") if path.is_file()}
        usual = {package.GAME, package.IMPORTER, package.PACKER, "SDL3.dll", "default_controls.cfg", "LICENSE.txt", "THIRD-PARTY-LICENSES.txt", "LEIA-ME.txt", "README.txt", "recomplauncher.json", "languages/portuguese.txt"}
        package.package(out, None, program, self.tool, self.tool)
        self.assertEqual(names(), usual)
        self.assertFalse((out / "saves").exists())
        (out / "saves").mkdir()  # as a folder of an earlier version has
        self.assertIn("não tem os arquivos do disco", (out / "LEIA-ME.txt").read_text(encoding="utf-8"))
        own = {"saves/x": b"progresso", "settings.txt": b"window = 640x480", "controls.cfg": b"meus"}
        for name, data in own.items():
            (out / name).write_bytes(data)
        program.write_bytes(b"dois, mais novo")
        package.package(out, disc, program, self.tool, self.tool)
        self.assertEqual(names(), usual | set(own) | {"disc/SLUS_213.04;1", "disc/SYSTEM.CNF;1", "disc/GAME/DATA/A.LMP;1"})
        self.assertEqual((out / package.GAME).read_bytes(), b"dois, mais novo")
        # Over a folder of before, with names in Portuguese: the disc is not copied again, and what the package brought goes away.
        (out / "disc").rename(out / "disco"), (out / "disco/marca").write_bytes(b"x")
        for name in package.OLD:
            (out / name).write_bytes(b"velho")
        package.package(out, None, program, self.tool, self.tool)
        self.assertEqual(names(), usual | set(own) | {"disc/marca", "disc/SLUS_213.04;1", "disc/SYSTEM.CNF;1", "disc/GAME/DATA/A.LMP;1"})
        for name, data in own.items():
            self.assertEqual((out / name).read_bytes(), data)
        (disc / "SYSTEM.CNF;1").unlink()
        with self.assertRaises(SystemExit):
            package.package(base / "outro", disc, program, self.tool, self.tool)
        self.assertFalse((base / "outro").exists())


if __name__ == "__main__":
    unittest.main()
