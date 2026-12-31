"""RecompLauncher: recomplauncher.json, the arguments it passes, the disc image, and the .zip of a release."""
import contextlib
import ctypes
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import time
import unittest
import zipfile
from ctypes import wintypes
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import package  # noqa: E402
sys.path.insert(0, str(ROOT / "tests"))
import xbox_disc  # noqa: E402

GAME = Path(os.environ.get("JLH_GAME", ROOT / "local-data/build/game-app/game.exe"))
FOLDER = ROOT / "local-data/extracted-run1"
STATE = ROOT / "local-data/build/game-app/frames/18/state.bin"
IMAGE = Path(os.environ.get("JLH_ISO", "sem"))  # the user's own disc image
MANIFEST = json.loads((ROOT / "recomplauncher.json").read_text(encoding="utf-8"))


def image(names):
    """A disc image with small files in its root."""
    def record(name, sector, size, folder=0):
        body = struct.pack("<BBI4xI4x7xBBBHH", 0, 0, sector, size, folder, 0, 0, 1, 256) + bytes([len(name)]) + name
        body += b"\0" * (len(body) % 2)
        return bytes([len(body)]) + body[1:]

    root = record(b"\0", 18, 2048, 2) + record(b"\1", 18, 2048, 2) + b"".join(record(name.encode(), 19, 5) for name in names)
    volume = (b"\1CD001\1".ljust(156, b"\0") + record(b"\0", 18, 2048, 2)).ljust(2048, b"\0")
    return bytes(16 * 2048) + volume + bytes(2048) + root.ljust(2048, b"\0") + b"algo!".ljust(2048, b"\0")


def window_of(pid):
    """The visible window of a process, or None."""
    found, user = [], ctypes.windll.user32

    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def look(window, _):
        owner = wintypes.DWORD()
        user.GetWindowThreadProcessId(window, ctypes.byref(owner))
        if owner.value == pid and user.IsWindowVisible(window):
            found.append(window)
        return True

    user.EnumWindows(look, 0)
    return found[0] if found else None


@contextlib.contextmanager
def held(pid):
    """The first thread of a program, the one of the game, stopped for a while."""
    class Thread(ctypes.Structure):
        _fields_ = [(name, wintypes.DWORD) for name in ("size", "usage", "id", "owner", "base", "delta", "flags")]

    kernel = ctypes.WinDLL("kernel32")
    kernel.CreateToolhelp32Snapshot.restype = kernel.OpenThread.restype = wintypes.HANDLE
    listing, entry = wintypes.HANDLE(kernel.CreateToolhelp32Snapshot(4, 0)), Thread(ctypes.sizeof(Thread))
    ids, more = [], kernel.Thread32First(listing, ctypes.byref(entry))
    while more:
        if entry.owner == pid:
            ids.append(entry.id)
        more = kernel.Thread32Next(listing, ctypes.byref(entry))
    kernel.CloseHandle(listing)

    def born(handle):
        times = [wintypes.FILETIME() for _ in range(4)]
        kernel.GetThreadTimes(handle, *map(ctypes.byref, times))
        return times[0].dwHighDateTime << 32 | times[0].dwLowDateTime

    handles = [wintypes.HANDLE(kernel.OpenThread(0x42, False, i)) for i in ids]
    first = min(handles, key=born)
    kernel.SuspendThread(first)
    try:
        yield
    finally:
        kernel.ResumeThread(first)
        for handle in handles:
            kernel.CloseHandle(handle)


class ManifestTest(unittest.TestCase):
    def test_settings_are_the_ones_of_the_game(self):
        text = (ROOT / "port/app/settings.hpp").read_text(encoding="utf-8")
        usual = dict(re.findall(r'"(\w+) = ([^\\"]+)\\n"', text))
        for setting in MANIFEST["settings"]:
            (key, value), = setting["defaults"].items()
            self.assertEqual(usual[key], value)
            if "choices" in setting:
                self.assertIn({key: value}, [choice["set"] for choice in setting["choices"]])
        self.assertEqual({key for setting in MANIFEST["settings"] for key in setting["defaults"]}, set(usual))

    def test_release(self):
        with tempfile.TemporaryDirectory() as tmp:
            program = Path(tmp) / "p.exe"
            program.write_bytes(b"programa")
            path = package.release(Path(tmp) / "saida", "1.2.3", program, program, program)
            self.assertEqual([item.name for item in path.parent.iterdir()], ["PortableJustice-v1.2.3-Windows-x64.zip"])
            with zipfile.ZipFile(path) as archive:
                self.assertEqual(set(archive.namelist()), {package.GAME, package.IMPORTER, package.PACKER, "SDL3.dll", "default_controls.cfg", "LICENSE.txt", "THIRD-PARTY-LICENSES.txt", "LEIA-ME.txt", "README.txt", "recomplauncher.json", "languages/portuguese.txt"})
                for name, sure in (("THIRD-PARTY-LICENSES.txt", ("Sam Lantinga", "Konstantin Shishkov", "Ripalda", "Dave Gamble", "LLVM Exceptions", "mingw-w64")), ("README.txt", ("SLUS-21304", MANIFEST["repo"])), ("LEIA-ME.txt", ("SLUS-21304", MANIFEST["repo"])), ("LICENSE.txt", ("GNU GENERAL PUBLIC LICENSE",))):
                    text = archive.read(name).decode("utf-8")
                    self.assertEqual([word for word in sure if word not in text], [], name)
                self.assertEqual(json.loads(archive.read("recomplauncher.json")), MANIFEST)
            self.assertEqual(MANIFEST["start"]["program"], [package.GAME])
            with self.assertRaises(SystemExit):
                package.release(Path(tmp), "nova", program, program, program)


@unittest.skipUnless(GAME.exists(), "sem o jogo construído")
class StartTest(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp", ignore_cleanup_errors=True)
        self.addCleanup(temporary.cleanup)
        self.place = Path(temporary.name) / "Liga ação 正義"
        self.place.mkdir()

    def start(self, game, data=True, environment=(), psp=None, xbox=None):
        env = {**os.environ, "RECOMPLAUNCHER": "1", **dict(environment)}
        filled = {"{input:game}": str(game), "{data}": str(self.place / "recompdata")}
        arguments = [filled.get(word, word).replace("{input:psp}", str(psp)).replace("{input:xbox}", str(xbox)) for word in MANIFEST["start"]["args"] if (psp or "{input:psp}" not in word) and (xbox or "{input:xbox}" not in word)]  # an optional one not picked is left out
        process = subprocess.Popen([str(GAME), *(arguments if data else arguments[:2])], env=env, cwd=self.place, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

        def close():
            process.kill()
            process.wait()

        self.addCleanup(close)
        return process

    @unittest.skipUnless(STATE.exists(), "sem os estados do jogo")
    def test_slow_is_not_stuck(self):
        """A PC that holds the game for 25 seconds, as a sleeping disk does; and a function that never ends."""
        command = [str(GAME), str(STATE), "--frames"]
        stuck = subprocess.Popen([*command, "60", "--do", "20:5F0000=FEEB 21:5F0000()"], stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)
        slow = subprocess.Popen([*command, "6000"], stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)
        for process in (stuck, slow):
            self.addCleanup(process.stderr.close)
            self.addCleanup(process.wait)
            self.addCleanup(process.kill)
        time.sleep(8)  # loaded and drawing: only then is it watched
        self.assertIsNone(slow.poll())
        with held(slow.pid):
            time.sleep(25)
            self.assertIsNone(slow.poll())
        self.assertEqual(slow.wait(60), 0, slow.stderr.read()[-300:])
        self.assertEqual(stuck.wait(60), 5)
        self.assertIn(b"stuck", stuck.stderr.read())

    def test_a_wrong_copy_says_so(self):
        (self.place / "outro.iso").write_bytes(image(["SLES_123.45;1"]))
        (self.place / "texto.iso").write_bytes(b"nada" * 20000)
        # Of the Xbox: another game, and this one with a program that the port does not know.
        (self.place / "xbox.iso").write_bytes(xbox_disc.made_up({"intro.bik": b"BIKi"}))
        (self.place / "versao.iso").write_bytes(xbox_disc.made_up({"e1l1a.gob": b"nada", "engine.lmp": b"nada", "mouth.vat": b"nada"}))
        for name, message in (("outro.iso", "not a disc of Justice League Heroes"), ("texto.iso", "not a disc image"), ("nao existe.iso", "nao existe"), ("xbox.iso", "not the Xbox disc"),
                              ("versao.iso", "another version of the Xbox disc")):
            with self.subTest(name):
                self.assertEqual(self.start(self.place / name).wait(20), 20)
                self.assertIn("20", MANIFEST["exit_codes"])
                self.assertIn(message, (self.place / "recompdata/game.log").read_text(encoding="utf-8"))

    def test_a_wrong_setting_says_so(self):
        (self.place / "dados").mkdir()
        (self.place / "dados/settings.txt").write_text("scale = 3\n", encoding="utf-8")
        self.assertEqual(self.start(FOLDER, data=False, environment={"RECOMPLAUNCHER_DATA": str(self.place / "dados")}).wait(20), 21)
        self.assertIn("21", MANIFEST["exit_codes"])
        self.assertIn("line 1", (self.place / "dados/game.log").read_text(encoding="utf-8"))

    def test_the_files_of_before(self):
        """A folder of a version whose files had names in Portuguese: they become the ones of now, once, and the old ones stay as .old. The disc is wrong on purpose, so that no window opens."""
        data = self.place / "dados"
        data.mkdir()
        old = {"configuracao.txt": "\ufeff# minha\r\ntela_cheia = nao\r\njanela = 900x700 maximizada\r\nposição = 5,-7\r\nescala = 4\r\nproporcao = 21:9\r\nnitidez = 0,75\r\nquadros = livre\r\nvsync = não\r\nrastro = nao\r\n"
                                   "calor = nao\r\niluminação = sim\r\nfalas = 40\r\nbotões = teclado\r\ncontrole_unico = jogador2\r\nidioma = portugues\r\njogo = Liga = da Justiça.iso\r\ntexturas = Um | *sim\r\n",
               "conquistas.json": '{"conquistas": {"variant-cover": "2026-01-02 03:04"}}', "controles.cfg": "[personagens]\nkey X = CROSS\n", "jogo.log": "antigo"}
        for name, text in old.items():
            (data / name).write_bytes(text.encode("utf-8"))
        run = lambda: self.assertEqual(self.start(self.place / "nada.iso", data=False, environment={"RECOMPLAUNCHER_DATA": str(data)}).wait(20), 20)
        run()
        now = {"settings.txt", "achievements.json", "controls.cfg", "game.log"}
        self.assertEqual({path.name for path in data.iterdir()}, now | {"configuracao.txt.old", "conquistas.json.old", "controles.cfg.old"})
        text = (data / "settings.txt").read_text(encoding="utf-8")
        self.assertEqual([line for line in text.splitlines() if line and line[0] != "#"],
                         ["fullscreen = no", "window = 900x700 maximized", "position = 5,-7", "scale = 4", "aspect = 21:9", "sharpness = 0,75", "framerate = unlimited", "vsync = no", "motion_trail = no", "heat_haze = no",
                          "lighting = yes", "voice_volume = 40", "button_icons = keyboard", "one_controller = player2", "language = portuguese", "game = Liga = da Justiça.iso", "psp =", "xbox =", "texture_packs = Um | *sim",
                          "controls =", "saves ="])
        for name, was in (("conquistas.json.old", "conquistas.json"), ("achievements.json", "conquistas.json"), ("controls.cfg", "controles.cfg"), ("configuracao.txt.old", "configuracao.txt")):
            self.assertEqual((data / name).read_bytes(), old[was].encode("utf-8"), name)
        # The next time what is there now counts, even with an old one put back.
        (data / "configuracao.txt").write_text("escala = 1\n", encoding="utf-8")
        run()
        self.assertEqual((data / "settings.txt").read_text(encoding="utf-8"), text)
        self.assertTrue((data / "configuracao.txt").exists())

    @unittest.skipUnless(FOLDER.exists(), "sem os arquivos do disco")
    def test_a_wrong_extra_says_so(self):
        """The disc of the PSP version is optional, but a wrong one is not passed over in silence."""
        (self.place / "outro.iso").write_bytes(image(["SLUS_213.04;1"]))
        for name, message in (("outro.iso", "PSP disc"), ("nao existe.iso", "nao existe")):
            with self.subTest(name):
                self.assertEqual(self.start(FOLDER, psp=self.place / name).wait(20), 21)
                self.assertIn(message, (self.place / "recompdata/game.log").read_text(encoding="utf-8"))

    @unittest.skipUnless(FOLDER.exists(), "sem os arquivos do disco")
    def test_a_wrong_xbox_disc_says_so(self):
        """The same for the one of the Xbox version: of another game, cut short, with entries that go round, and none at all. A good one opens."""
        first = {f"cs{i:02}.bik": b"BIKi" for i in (0, 40)}
        good = xbox_disc.made_up(first)
        round_ = bytearray(good)
        round_[34 * 2048:34 * 2048 + 4] = b"\1\0\1\0"
        whole = xbox_disc.made_up(first, start=0x18300000)
        (self.place / "recompdata").mkdir()
        (self.place / "recompdata/settings.txt").write_text("fullscreen=no\nwindow=640x480\n", encoding="utf-8")
        for name, data, message in (("outro.iso", image(["SLUS_213.04;1"]), "Xbox disc"), ("jogo.iso", xbox_disc.made_up({"intro.bik": b"BIKi"}), "Xbox disc"), ("cortado.iso", good[:34 * 2048 + 9], "Xbox disc"),
                                    ("volta.iso", bytes(round_), "Xbox disc"), ("nao existe.iso", None, "nao existe"), ("bom.iso", good, ""), ("inteiro.iso", whole, "")):
            if data:
                (self.place / name).write_bytes(data)
            with self.subTest(name):
                process = self.start(FOLDER, xbox=self.place / name)
                if message:
                    self.assertEqual(process.wait(20), 21)
                    self.assertIn(message, (self.place / "recompdata/game.log").read_text(encoding="utf-8"))
                else:
                    with self.assertRaises(subprocess.TimeoutExpired):
                        process.wait(4)
                    process.kill(), process.wait()
            (self.place / name).unlink(missing_ok=True)

    def test_what_was_next_to_the_program(self):
        """Without a folder given, everything is in recompdata; what an earlier version left next to the program is copied there, once. The disc is wrong on purpose."""
        program = self.place / "game.exe"
        shutil.copy(GAME, program), shutil.copy(GAME.with_name("SDL3.dll"), program.parent)
        old = {"settings.txt": b"game = nada.iso\n", "controls.cfg": b"[personagens]\nkey X = CROSS\n", "saves/BASLUS-21304/slot0.bin": b"progresso"}
        for name, data in old.items():
            (self.place / name).parent.mkdir(parents=True, exist_ok=True)
            (self.place / name).write_bytes(data)
        data = self.place / "recompdata"
        for given in ({}, {"RECOMPLAUNCHER_DATA": str(data)}):  # opened by itself, and by a launcher that says the same folder
            with self.subTest(given=bool(given)):
                shutil.rmtree(data, ignore_errors=True)
                env = {**{key: value for key, value in os.environ.items() if key != "RECOMPLAUNCHER_DATA"}, "RECOMPLAUNCHER": "1", **given}
                self.assertEqual(subprocess.run([str(program)], env=env, cwd=self.place, capture_output=True, timeout=20).returncode, 20)
                for name, was in old.items():
                    self.assertEqual((data / name).read_bytes(), was, name)
                    self.assertEqual((self.place / name).read_bytes(), was, name)
        (data / "saves/BASLUS-21304/slot0.bin").write_bytes(b"mais novo")
        self.assertEqual(subprocess.run([str(program)], env=env, cwd=self.place, capture_output=True, timeout=20).returncode, 20)
        self.assertEqual((data / "saves/BASLUS-21304/slot0.bin").read_bytes(), b"mais novo")

    @unittest.skipUnless(FOLDER.exists(), "sem os arquivos do disco")
    def test_everything_goes_to_the_data_folder(self):
        data = self.place / "recompdata"
        data.mkdir()
        (data / "settings.txt").write_text("fullscreen=no\nwindow=640x480\n", encoding="utf-8")  # as the launcher writes a new file
        beside = {path.name: path.stat().st_mtime_ns for path in GAME.parent.iterdir()}
        for game in filter(Path.exists, (FOLDER, IMAGE)):
            with self.subTest(game=game.name):
                process = self.start(game)
                try:
                    until = time.time() + 40
                    while process.poll() is None and time.time() < until and not window_of(process.pid):
                        time.sleep(0.2)
                    time.sleep(10)  # past the first loading
                    self.assertIsNone(process.poll())
                    ctypes.windll.user32.PostMessageW(window_of(process.pid), 0x10, 0, 0)  # WM_CLOSE
                    self.assertEqual(process.wait(20), 0)
                finally:
                    process.kill()  # one game at a time
                    process.wait()
                log = data / "game.log"
                self.assertIn("Load World", log.read_text(encoding="utf-8", errors="replace"))
                log.unlink()
        self.assertLessEqual({path.name for path in data.iterdir()}, {"settings.txt", "saves"})
        self.assertEqual({path.name: path.stat().st_mtime_ns for path in GAME.parent.iterdir()}, beside)

    @unittest.skipUnless(FOLDER.exists(), "sem os arquivos do disco")
    def test_the_window_is_kept(self):
        """The size and the place it had when the game closed, next to what the file already said; a place that no screen shows is not used."""
        data, user = self.place / "recompdata", ctypes.windll.user32
        data.mkdir()
        file = data / "settings.txt"

        def opened(text=None, move=None, show=0):
            if text is not None:
                file.write_text(text, encoding="utf-8")
            process = self.start(FOLDER)
            until = time.time() + 40
            while process.poll() is None and time.time() < until and not window_of(process.pid):
                time.sleep(0.1)
            time.sleep(1)
            window, place, inside = window_of(process.pid), wintypes.RECT(), wintypes.RECT()
            if move:
                user.SetWindowPos(window, 0, *move, 0x14)
            if show:
                user.ShowWindow(window, show)
                time.sleep(0.5)
            zoomed.append(bool(user.IsZoomed(window)))
            user.GetWindowRect(window, ctypes.byref(place)), user.GetClientRect(window, ctypes.byref(inside))
            user.PostMessageW(window, 0x10, 0, 0)
            self.assertEqual(process.wait(20), 0)
            return place.left, place.top, inside.right, inside.bottom

        zoomed = []
        usual = "# mine\nfullscreen = no\nwindow = 700x500\n"
        self.assertEqual(opened(usual)[2:], (700, 500))
        self.assertEqual(file.read_text(encoding="utf-8"), usual)  # nobody moved it
        x, y, across, down = opened(move=(90, 70, 660, 540))
        self.assertEqual(file.read_text(encoding="utf-8"), f"# mine\nfullscreen = no\nwindow = {across}x{down}\nposition = {x},{y}\n")
        self.assertEqual(opened(), (x, y, across, down))
        lost = opened("fullscreen = no\nwindow = 700x500\nposition = 90000,70\n")
        self.assertLess(lost[0], 80000)
        self.assertEqual(lost[2:], (700, 500))
        # Maximized: it comes back like that, and what it was before is still there, even closed while it was minimized.
        zoomed.clear()
        opened(usual, move=(90, 70, 660, 540))
        kept = file.read_text(encoding="utf-8")
        for show in (3, 0, 6):  # SW_MAXIMIZE, nothing, SW_MINIMIZE
            opened(show=show)
            self.assertEqual(file.read_text(encoding="utf-8"), kept.replace("\nposition", " maximized\nposition"), str(show))
        self.assertEqual(zoomed, [False, True, True, False])
        opened(show=9)  # SW_RESTORE
        self.assertEqual((zoomed[-1], file.read_text(encoding="utf-8")), (False, kept))
        opened(usual.replace("700x500", "700x500 maximized"))  # with no place
        self.assertTrue(zoomed[-1])

    @unittest.skipUnless(FOLDER.exists() and IMAGE.exists(), "sem a imagem do disco (JLH_ISO)")
    def test_the_image_is_the_same_as_its_files(self):
        pictures = []
        for disc in (FOLDER, IMAGE):
            prefix = self.place.parent / f"{len(pictures)}_"
            done = subprocess.run([str(GAME), "-", "--disc", str(disc), "--frames", "241", "--every", "40", "--steps", "1", "--picture", str(prefix)], capture_output=True, timeout=90)
            self.assertEqual(done.returncode, 0, done.stderr[-300:])
            pictures.append([(self.place.parent / f"{prefix.name}{n}.ppm").read_bytes() for n in range(0, 241, 40)])
        self.assertGreater(len(set(pictures[0])), 2)
        self.assertTrue(pictures[0] == pictures[1])


if __name__ == "__main__":
    unittest.main()
