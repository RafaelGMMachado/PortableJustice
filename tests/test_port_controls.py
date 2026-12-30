"""As teclas do personagem separadas das dos menus (port/app/hero_pads.cpp) e as páginas de opções nos menus do jogo (port/app/menus.cpp)."""
import os
import struct
import subprocess
import sys
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "game_image"))
import build  # noqa: E402
sys.path.insert(0, str(ROOT / "tests"))
import xbox_disc  # noqa: E402

FRAMES = ROOT / "local-data" / "build" / "game-app" / "frames"
OUT = Path(os.environ.get("JLH_APP_OUT") or ROOT / "local-data" / "build" / "game-app")


PSP = os.environ.get("JLH_PSP", "sem")  # the PSP disc of the user, as in test_port_psp


class Controls(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = build.build(ROOT, OUT, 3, True)[0]

    def pictures(self, scene, pad):
        with tempfile.TemporaryDirectory() as folder:
            done = subprocess.run([str(self.exe), str(FRAMES / scene / "state.bin"), "--frames", "31", "--every", "15", "--picture", folder + "/", "--pad", pad, "--saves", folder],
                                  cwd=ROOT, capture_output=True, text=True, errors="replace")
            self.assertEqual(done.returncode, 0, done.stderr)
            return [(Path(folder) / f"{n}.ppm").read_bytes() for n in (15, 30)]

    @unittest.skipUnless((FRAMES / "12" / "state.bin").exists(), "sem os quadros gravados")
    def test_each_side_obeys_its_own(self):
        names = ["CROSS", "CIRCLE", "TRIANGLE", "R1", "L1", "L1,CROSS", "START"]
        scripts = ["0:"] + [f"8:{pad} 14:" for name in names for pad in (name, "|" + name, name + "|")]
        with ThreadPoolExecutor(4) as pool:
            got = dict(zip(scripts, pool.map(lambda pad: self.pictures("12", pad), scripts)))
        for name in names:
            both, hero, menus = (got[f"8:{pad} 14:"] for pad in (name, "|" + name, name + "|"))
            self.assertNotEqual(both, got["0:"], f"{name} não faz nada nesta cena")
            mine, other = (menus, hero) if name == "START" else (hero, menus)
            self.assertEqual(mine, both, name)
            self.assertEqual(other, got["0:"], name)
        self.assertNotEqual(got["8:L1,CROSS 14:"], got["8:L1 14:"])
        self.assertNotEqual(got["8:L1,CROSS 14:"], got["8:CROSS 14:"])

    @unittest.skipUnless((FRAMES / "0" / "state.bin").exists(), "sem os quadros gravados")
    def test_one_press_in_two_steps(self):
        """Com dois passos de lógica no quadro, um aperto troca de herói uma vez só."""
        ports = {}
        with tempfile.TemporaryDirectory() as folder:
            for pad in ("0:", "8:|UP 14:", "8:UP| 14:"):
                memory = Path(folder) / "ram.bin"
                done = subprocess.run([str(self.exe), str(FRAMES / "0" / "state.bin"), "--frames", "31", "--steps", "2", "--pad", pad, "--dump", str(memory), "--saves", folder],
                                      cwd=ROOT, capture_output=True, text=True, errors="replace")
                self.assertEqual(done.returncode, 0, done.stderr)
                ports[pad] = memory.read_bytes()[0x3FB1C8 - 0x100000:][:2]  # o controle de cada herói (D_003FB1C8)
        self.assertEqual(ports, {"0:": b"\1\0", "8:|UP 14:": b"\0\1", "8:UP| 14:": b"\1\0"})

    @unittest.skipUnless((FRAMES / "0" / "state.bin").exists(), "sem os quadros gravados")
    def test_the_clock_of_the_menus_runs(self):
        """Com o ritmo da janela, a partir de um estado com dois quadros na fila, o relógio (D_003F72E0) anda e a pausa aparece."""
        with tempfile.TemporaryDirectory() as folder:
            clock = []
            for frames in (31, 91):
                memory = Path(folder) / "ram.bin"
                done = subprocess.run([str(self.exe), str(FRAMES / "0" / "state.bin"), "--frames", str(frames), "--steps", "1", "--dump", str(memory), "--saves", folder],
                                      cwd=ROOT, capture_output=True, text=True, errors="replace")
                self.assertEqual(done.returncode, 0, done.stderr)
                clock.append(int.from_bytes(memory.read_bytes()[0x3F72E0 - 0x100000:][:4], "little"))
        self.assertGreaterEqual(clock[1] - clock[0], 60)
        self.assertNotEqual(self.menu("42", more=("--steps", "1"))[0], self.menu("DOWN 28", more=("--steps", "1"))[0])

    @unittest.skipUnless((FRAMES / "0" / "state.bin").exists(), "sem os quadros gravados")
    def test_a_finished_task_leaves_the_list(self):
        """A gravação automática se tira da lista de tarefas pelo próprio endereço. Se ficasse, a de carregar um save pularia etapas: a pausa
        continuaria aberta e faltaria memória na fase seguinte."""
        state = bytearray((FRAMES / "0" / "state.bin").read_bytes())
        state[0x3FAC6B - 0x100000 + 8] = 3  # quantos quadros faltam para gravar; a RAM vem depois de 8 bytes
        there = []
        with tempfile.TemporaryDirectory() as name:
            folder = Path(name)
            (folder / "state.bin").write_bytes(state)
            for frames in (3, 31):
                done = subprocess.run([str(self.exe), str(folder / "state.bin"), "--frames", str(frames), "--dump", str(folder / "ram.bin"), "--saves", name],
                                      cwd=ROOT, capture_output=True, text=True, errors="replace")
                self.assertEqual(done.returncode, 0, done.stderr)
                ram = (folder / "ram.bin").read_bytes()
                word = lambda at: int.from_bytes(ram[at - 0x100000:][:4], "little")
                there.append(0x19B298 in [word(0x561580 + 16 * i) for i in range(word(0x3F7338))])
        self.assertEqual(there, [True, False])

    def menu(self, steps, scene="0", more=()):
        """Aperta uma coisa por vez a partir da pausa. Devolve a última imagem (None: o programa saiu antes) e o que ficou gravado."""
        time, script = 47, ["3:START", "7:"]
        for step in steps.split():
            if step.isdigit():
                time += int(step)
                continue
            script += [f"{time}:{step}", f"{time + 4}:"]
            time += 14
        with tempfile.TemporaryDirectory() as name:
            folder = Path(name)
            done = subprocess.run([str(self.exe), str(FRAMES / scene / "state.bin"), "--frames", str(time + 1), "--every", str(time), "--picture", name + "/", "--pad", " ".join(script),
                                   "--controls", "port/input/controls_default.cfg", "--options", name + "/", "--saves", name, *more], cwd=ROOT, capture_output=True, text=True, errors="replace")
            self.assertEqual(done.returncode, 0, done.stderr)
            picture, controls, settings = folder / f"{time}.ppm", folder / "controls.cfg", folder / "settings.txt"
            hero, menus = controls.read_text(encoding="utf-8").split("[heroes]")[1].split("[menus]") if controls.exists() else ("", "")
            lines = [line for line in settings.read_text(encoding="utf-8").split("\n") if "=" in line and line[0] != "#"] if settings.exists() else []
            return picture.read_bytes() if picture.exists() else None, set(hero.split("\n")), set(menus.split("\n")), lines

    @unittest.skipUnless((FRAMES / "0" / "state.bin").exists(), "sem os quadros gravados")
    def test_menus(self):
        """As páginas dentro dos menus do jogo (port/app/menus.cpp)."""
        page = "DOWN DOWN DOWN CROSS 40 "  # Options
        graphics, sound, gameplay, controls = page + "CROSS ", page + "DOWN CROSS ", page + "DOWN DOWN CROSS ", page + "DOWN DOWN DOWN CROSS "
        buttons, back = controls + "CROSS ", "TRIANGLE TRIANGLE TRIANGLE 14"
        attack = buttons + "DOWN " * 8
        menu_up = buttons + "RIGHT DOWN DOWN "
        cases = {
            "usual": buttons + back, "stick down": page + "LSTICK_DOWN 14", "pad down": page + "DOWN 14", "back": page + "TRIANGLE 56", "never": "DOWN DOWN DOWN 124", "page": page + "28", "unpaused": page + "START 56",
            "free": attack + "CROSS @F " + back, "swap": attack + "CROSS @C " + back, "pause": attack + "CROSS @TAB @ESC @F1 " + back,
            "trigger": buttons + "DOWN RIGHT " + "DOWN " * 7 + "CROSS @RT " + back, "stick": buttons + "DOWN RIGHT DOWN CROSS @RT " + back,
            "restore": attack + "CROSS @F " + "UP " * 9 + "CROSS " + back, "menu": menu_up + "DOWN DOWN DOWN DOWN CROSS @F " + back, "taken": buttons + "RIGHT UP UP UP CROSS @X @ESC " + back,
            "video": graphics + "DOWN RIGHT DOWN RIGHT RIGHT DOWN RIGHT DOWN RIGHT RIGHT RIGHT DOWN RIGHT DOWN LEFT DOWN RIGHT DOWN RIGHT DOWN RIGHT TRIANGLE DOWN CROSS DOWN DOWN LEFT LEFT TRIANGLE "
                     "DOWN DOWN CROSS DOWN RIGHT RIGHT TRIANGLE DOWN DOWN RIGHT TRIANGLE 14",
            "round": graphics + "DOWN DOWN DOWN DOWN LEFT TRIANGLE TRIANGLE 14", "graphics": graphics + "28", "graphics back": graphics + "UP TRIANGLE 14", "later": page + "56", "wrap": page + "DOWN " * 8, "wait": page + "112",
            "extras": page + "UP UP CROSS 10 " + "TRIANGLE 14", "extras shown": page + "UP UP CROSS 10 28", "extras line": page + "UP UP 28", "wrong extras": page + "UP UP CROSS 10 " + "TRIANGLE 14",
            "movies": page + "UP CROSS 10 " + "TRIANGLE 14", "wrong movies": page + "UP CROSS 10 " + "TRIANGLE 14",
            "no": "UP CROSS CROSS 14", "yes": "UP CROSS DOWN CROSS 14", "quit line": "UP 42"}
        with ThreadPoolExecutor(4) as pool:
            wrong = {name: str(ROOT / "recomplauncher.json") for name in cases if name.startswith("wrong")}
            more = [("--pick", wrong.get(name, PSP if "extras" in name else str(xbox_disc.IMAGE))) if "extras" in name or "movies" in name else () for name in cases]
            got = dict(zip(cases, pool.map(lambda name, extra: self.menu(cases[name], more=extra), cases, more)))
        chosen = lambda name: [line for line in got[name][3] if line.startswith("psp")]
        self.assertEqual(chosen("wrong extras"), ["psp ="])
        movies = lambda name: [line for line in got[name][3] if line.startswith("xbox")]
        self.assertEqual(movies("wrong movies"), ["xbox ="])
        if xbox_disc.IMAGE.is_file():
            self.assertEqual(movies("movies"), [f"xbox = {xbox_disc.IMAGE.as_posix()}" if "/" in movies("movies")[0] else f"xbox = {xbox_disc.IMAGE}"])
            self.assertEqual(chosen("movies"), ["psp ="])
        if Path(PSP).exists():
            self.assertEqual(chosen("extras"), [f"psp = {PSP}"])
            self.assertNotEqual(got["extras shown"][0], got["extras line"][0])
        usual = got["usual"]
        self.assertIn("key X = CROSS", usual[1])
        changed = lambda name: (got[name][1] - usual[1], usual[1] - got[name][1], got[name][2] - usual[2], usual[2] - got[name][2])
        self.assertEqual(changed("free"), ({"key F = CROSS"}, {"key X = CROSS"}, set(), set()))
        self.assertEqual(changed("swap"), ({"key C = CROSS", "key X = CIRCLE"}, {"key X = CROSS", "key C = CIRCLE"}, set(), set()))
        self.assertEqual(changed("trigger")[0], {"xinput RTRIGGER = CROSS", "xinput A = R2"})
        self.assertEqual(changed("menu"), (set(), set(), {"key F = CROSS"}, {"key ENTER = CROSS"}))
        for name in ("pause", "stick", "restore", "taken"):  # a de pausar não serve, o analógico é fixo, o de fábrica volta, e a letra do ataque não serve para pausar
            self.assertEqual(changed(name), (set(),) * 4, name)
        self.assertEqual(got["video"][3], ["fullscreen = yes", "window = 1280x720", "position =", "scale = 1", "aspect = 16:10", "sharpness = 0.20", "framerate = 144", "vsync = no", "motion_trail = no", "heat_haze = no", "lighting = yes",
                                           "voice_volume = 90", "button_icons = keyboard", "one_controller = player1", "language = spanish", "game =", "psp =", "xbox =", "texture_packs =", "controls =", "saves ="])
        self.assertEqual([line for line in got["round"][3] if line.startswith(("framerate", "voice_volume"))], ["framerate = unlimited", "voice_volume = 100"])  # a lista dá a volta
        self.assertEqual(got["graphics back"][0], got["later"][0])
        self.assertNotEqual(got["later"][0], got["graphics"][0])
        # As linhas novas aparecem, a página abre e, ao voltar, a tela do jogo fica como estava.
        back, never = (got[name][0][15:] for name in ("back", "never"))
        for rows in (slice(0, 640 * 3 * 195), slice(640 * 3 * 226, None)):  # no meio, a barra da linha escolhida, que pulsa
            self.assertEqual(back[rows], never[rows])
        self.assertIsNotNone(got["unpaused"][3] or None, "Start não saiu das opções")
        self.assertEqual(got["stick down"][0], got["pad down"][0])
        self.assertNotEqual(got["stick down"][0], got["page"][0])
        self.assertEqual(got["wrap"][0], got["wait"][0])
        self.assertEqual(got["no"][0], got["quit line"][0])
        self.assertEqual(len({got[name][0] for name in ("back", "page", "graphics", "quit line", "unpaused")}), 5)
        # O texto da linha escolhida é amarelo vivo e fica por cima da janela azul (as linhas de 640 pontos, a partir do cabeçalho de 15 bytes).
        row = got["page"][0][15:][640 * 3 * 102:640 * 3 * 122]
        yellow = sum(r > 230 and g > 230 and b < 60 for r, g, b in zip(row[0::3], row[1::3], row[2::3]))
        self.assertGreater(yellow, 150)
        self.assertIsNone(got["yes"][0], "não saiu")

    @unittest.skipUnless((FRAMES / "0" / "state.bin").exists(), "sem os quadros gravados")
    def test_the_sounds_of_the_options(self):
        """Andar, entrar e mudar um valor tocam, como nas linhas do próprio jogo; apertar um lado onde nada muda, não."""
        page = "DOWN DOWN DOWN CROSS 40 "
        cases = {"still": "54", "nothing": "LEFT 40", "down": "DOWN 40", "enter": "CROSS 40", "entered": "CROSS 54", "value": "CROSS RIGHT 40"}

        def heard(steps):
            with tempfile.TemporaryDirectory() as folder:
                self.menu(page + steps, more=("--audio", folder + "/sound"))
                return (Path(folder) / "sound").read_bytes()

        with ThreadPoolExecutor(4) as pool:
            got = dict(zip(cases, pool.map(heard, cases.values())))
        self.assertEqual(got["nothing"], got["still"])
        self.assertEqual(len({got["still"], got["down"], got["enter"]}), 3)
        self.assertNotEqual(got["value"], got["entered"])

    @unittest.skipUnless((FRAMES / "0" / "state.bin").exists(), "sem os quadros gravados")
    def test_the_options_of_the_game(self):
        """As do próprio jogo, nas seções: valem na hora, só a que se muda, e ao sair da tela o jogo as guarda (FUN_00161cf0)."""
        page = "DOWN DOWN DOWN CROSS 40 "
        changes = {"brightness": "CROSS LEFT ", "music": "DOWN CROSS RIGHT ", "effects": "DOWN CROSS DOWN LEFT LEFT ", "split": "DOWN DOWN CROSS " + "LEFT " * 6, "damage": "DOWN DOWN CROSS DOWN RIGHT ",
                   "vibration": "DOWN DOWN DOWN CROSS UP RIGHT "}
        where = {"brightness": (0x3F72C8, 4), "music": (0x3F7F80, 8), "effects": (0x3F7F7C, 12), "split": (0x3F860C, 16), "damage": (0x3FA9A4, 36), "vibration": (0x3F7DF8, 24)}
        cases = {"": page + "14"} | {name: page + steps for name, steps in changes.items()} | {name + " kept": page + steps + "TRIANGLE TRIANGLE 14" for name, steps in changes.items()}

        def values(steps):
            with tempfile.TemporaryDirectory() as folder:
                self.menu(steps, more=("--dump", folder + "/ram"))
                ram = (Path(folder) / "ram").read_bytes()
            read = lambda at, kind: struct.unpack_from("<" + kind, ram, at - 0x100000)[0]
            kinds = {name: "i" if name in ("damage", "vibration") else "f" for name in where}
            return [{name: round(read(at[i] if not i else 0x575278 + at[i], kinds[name]), 4) for name, at in where.items()} for i in (0, 1)]

        with ThreadPoolExecutor(4) as pool:
            got = dict(zip(cases, pool.map(values, cases.values())))
        now, saved = got[""]
        wanted = {"brightness": now["brightness"] - 0.05, "music": now["music"] + 0.05, "effects": now["effects"] - 0.1, "split": 0.5, "damage": 1 - now["damage"], "vibration": 1 - now["vibration"]}
        self.assertGreater(now["split"], 0.5)
        for name, value in wanted.items():
            with self.subTest(name):
                self.assertEqual(got[name], [now | {name: round(value, 4)}, saved])
                self.assertEqual(got[name + " kept"], [now | {name: round(value, 4)}] * 2)

    @unittest.skipUnless((FRAMES / "0" / "state.bin").exists(), "sem os quadros gravados")
    def test_cheats(self):
        """Options, Gameplay, Cheats: a marca do jogo muda na hora; as que o save guarda pedem para confirmar outra vez."""
        page = "DOWN DOWN DOWN CROSS 40 DOWN DOWN CROSS UP CROSS "
        flags = {"one": ("CROSS ", 2), "side": ("LEFT ", 2), "off": ("CROSS CROSS ", 0), "all": ("CROSS DOWN " * 5, 0x57), "all off": ("CROSS DOWN " * 5 + "UP CROSS " * 5, 0),
                 "asked": ("DOWN " * 7 + "CROSS ", 0), "sure": ("DOWN " * 7 + "CROSS CROSS ", 0x80), "changed": ("DOWN " * 7 + "CROSS DOWN UP CROSS ", 0), "side of kept": ("DOWN " * 7 + "RIGHT RIGHT ", 0),
                 "costumes": ("UP UP CROSS CROSS ", 0x20), "heroes": ("UP UP UP CROSS CROSS ", 8), "shields asked": ("DOWN " * 5 + "CROSS ", 0), "shields": ("DOWN " * 5 + "CROSS CROSS ", 0), "scenes asked": ("UP CROSS ", 0), "scenes": ("UP CROSS CROSS ", 0)}

        def after(case):
            with tempfile.TemporaryDirectory() as folder:
                self.menu(page + case[0] + "14", more=("--dump", folder + "/ram"))
                ram = (Path(folder) / "ram").read_bytes()
            return ram[0x3C0120], ram[0x2A5450:0x2A5460], ram[0x2A63E8:0x2A63FF], sum(struct.unpack("<64H", ram[0x475DD0:0x475E50])[1::2])

        with ThreadPoolExecutor(4) as pool:
            got = dict(zip(flags, pool.map(after, flags.values())))
        self.assertEqual({name: out[0] for name, out in got.items()}, {name: case[1] for name, case in flags.items()})
        self.assertEqual(got["scenes"][1], struct.pack("<4I", 0xFFFFFFFF, 0, 0xFFFFFFFF, 0))
        self.assertNotEqual(got["scenes asked"][1], got["scenes"][1])
        self.assertTrue(all(got["heroes"][2][i] for i in (4, 11, 12, 16, 18, 19)))
        self.assertTrue(all(got["costumes"][2][i] for i in (0, 1, 2, 3, 5, 20)))
        self.assertEqual([got[name][3] - got["one"][3] for name in ("shields asked", "shields")], [0, 248])  # 250, mas havia 7 e só cabem 255

    def test_the_codes_do_nothing(self):
        """As trapaças só saem pela página: as sequências do jogo, digitadas com L1 preso na pausa, não mudam a marca, a loja, as cenas, o inventário nem os heróis."""
        t, o, x, q = "UP", "RIGHT", "DOWN", "LEFT"
        codes = [(t, o, x, q), (o, x, q, t), (x, q, t, o), (q, t, o, x), (t, t, x, x), (q, o, q, o), (o, x, o, x), (x, o, x, q),
                 (t, t, x, q, t, t, x, o), (q, x, o, t, q, x, o, t), (x, x, o, o, t, t, q, q)]

        def after(code):
            script = ["3:START", "7:", "40:L1"] + [step for i, key in enumerate(code) for step in (f"{47 + 8 * i}:L1,{key}", f"{51 + 8 * i}:L1")] + ["120:"]
            with tempfile.TemporaryDirectory() as folder:
                done = subprocess.run([str(self.exe), str(FRAMES / "0" / "state.bin"), "--frames", "126", "--pad", " ".join(script), "--options", folder + "/", "--saves", folder, "--dump", folder + "/ram"],
                                      cwd=ROOT, capture_output=True, text=True, errors="replace")
                self.assertEqual(done.returncode, 0, done.stderr)
                ram = (Path(folder) / "ram").read_bytes()
            heroes = [ram[0x2A5CE0 + 0x78 * i:][:0x78] for i in range(15)]
            return ram[0x3C0120], ram[0x2A5450:0x2A5460], ram[0x2A63E8:0x2A63FF], ram[0x475DD0:0x475E50], [(hero[:4], hero[0x14:0x77]) for hero in heroes]

        with ThreadPoolExecutor(4) as pool:
            none, *got = pool.map(after, ((), *codes))
        self.assertEqual([i for i, out in enumerate(got) if out != none], [])

    def test_the_menu_of_the_makers_does_nothing(self):
        """O menu de trapaças de quem fez o jogo: os nove comandos não mudam nada, e a marca que o mostra não muda a pausa."""
        names = {0x3EE618: 1, 0x3EE628: 1, 0x3EE638: 1, 0x3EE648: 1, 0x3EE658: 1, 0x3EE668: 1, 0x3EE678: 1, 0x3EE690: 9, 0x3EE6A8: 5}

        def after(do):
            with tempfile.TemporaryDirectory() as folder:
                picture = self.menu("20", more=("--dump", folder + "/ram", *(("--do", do) if do else ())))[0]
                ram = (Path(folder) / "ram").read_bytes()
            camera = struct.unpack_from("<I", ram, 0x2FABF8)[0] - 0x100000
            return [ram[0x3C0120], ram[0x2A5CE0:0x2A63FF], ram[0x475DD0:0x475E50], ram[camera + 0x34:camera + 0x38]], picture

        with ThreadPoolExecutor(4) as pool:
            none, shown, *got = pool.map(after, ("", "2:3FB000=1", *(f"20:337E00(0,{name:X},0,{value})" for name, value in names.items())))
        self.assertEqual([hex(name) for name, out in zip(names, got) if out[0] != none[0]], [])
        self.assertEqual(shown, none)


if __name__ == "__main__":
    unittest.main()
