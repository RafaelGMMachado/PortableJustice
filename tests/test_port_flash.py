"""port/game/flash_*.cpp: os filmes Flash contra o código original: a troca de quadro (FUN_00332418), abrir e soltar, e a tarefa inteira.

Cada caso são quadros avulsos, chamados um depois do outro na mesma memória: depois de cada um são comparados o resultado, as
chamadas ao resto do jogo e tudo o que mudou. Os casos saem de filmes inventados (port_flash_scripts), de filmes que
só mandam comandos ao jogo (port_flash_commands) e dos savestates.
"""
import os
import random
import subprocess
import sys
import unittest
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tests"), str(ROOT / "tools")]
import build_port  # noqa: E402
import ee_interp  # noqa: E402
import p2s_reader  # noqa: E402
import port_flash_commands  # noqa: E402
import port_flash_files  # noqa: E402
import port_flash_frame  # noqa: E402
import port_flash_load  # noqa: E402
import port_flash_run  # noqa: E402
import port_flash_scripts  # noqa: E402
import port_flash_triangles  # noqa: E402
import soft_doubles  # noqa: E402
import test_port_game  # noqa: E402

WORKERS = 3
STATE_FRAMES, TEXTS, BIG = 60, 400, 150_000  # BIG: um filme do disco que o original leva muito tempo para abrir


def compare(tool, ram, calls, code=None, limit=port_flash_frame.STEPS, whole=True):
    """(a primeira diferença ou None, quantas chamadas valeram)."""
    frames = port_flash_frame.FrameRun(ram)
    frames.limit, frames.whole = limit, whole
    if calls is None:
        if not frames.sprites:
            return None, 0
        rng = random.Random(3)
        calls = [(sprite, rng.randrange(max(1, port_flash_frame.half(ram, sprite + 0x54))), 1)
                 for sprite in (rng.choice(frames.sprites) for _ in range(STATE_FRAMES))]
    text = frames.text()
    want, valid = frames.run(calls, code)
    done = subprocess.run([str(tool), "filme"], input=text + frames.calls_text(valid), capture_output=True, text=True, encoding="latin-1", timeout=60)
    got = done.stdout.splitlines()
    for i, (a, b) in enumerate(zip(got, want)):
        if a != b:
            return f"chamada {i // 3} {tuple(map(hex, valid[i // 3][:3]))}\nport:     {a[:1500]}\noriginal: {b[:1500]}", len(valid)
    if done.returncode or len(got) != len(want):
        return f"{len(got)} linhas de {len(want)}, saída {done.returncode}: {done.stderr[-500:]}", len(valid)
    return None, len(valid)


def run_script(job):
    tool, seed = job
    ram, code = ee_interp.load_elf(), set()
    return compare(tool, ram, port_flash_scripts.put_film(ram, random.Random(seed), seed), code, whole=False), code


def run_commands(job):
    """`kind`: que comandos, como em put_commands. `state`: um savestate da tela de escolha, para pôr heróis nela."""
    tool, seed, kind, state = job
    ram, code = bytearray(p2s_reader.Savestate(state).ee_ram()) if state else ee_interp.load_elf(), set()
    film = port_flash_scripts.Film(ram, random.Random(5000 + seed), 0)
    if state:
        film.at = port_flash_commands.HERO_FILM
    calls = port_flash_commands.put_commands(film, seed, kind)
    error, count = compare(tool, ram, calls, code, 20 * port_flash_frame.STEPS)
    return (error or (None if count == len(calls) else f"{len(calls) - count} comandos sem fim"), count), code


def load_and_compare(tool, run, calls, limit=None):
    """Abrir, rodar e soltar filmes (o comando `abre`): o erro, ou None, quantas chamadas acabaram e o código que rodou."""
    code = set()
    run.finish_texts()
    text, run.limit = run.text(), limit or run.limit
    want, valid = run.run(calls, code)
    done = subprocess.run([str(tool), "abre"], input=text + run.calls_text(valid), capture_output=True, text=True, encoding="latin-1", timeout=300)
    got = done.stdout.splitlines()
    for i, (a, b) in enumerate(zip(got, want)):
        if a != b:
            a, b = a.split(), b.split()
            at = next((k for k, pair in enumerate(zip(a, b)) if pair[0] != pair[1]), min(len(a), len(b)))
            return f"chamada {i // 3} {valid[i // 3]}: port {a[at:at + 4]}, original {b[at:at + 4]}", len(valid), code
    if done.returncode or len(got) != len(want):
        return f"o port parou com {done.returncode} depois de {len(got)} de {len(want)} linhas: {done.stderr[-300:]}", len(valid), code
    return None, len(valid), code


def run_made_film(job):
    """Um filme inventado: uma semente, com a vida inteira dele (negativa: só de textos), ou o nome de um dirigido."""
    tool, film = job
    if film in port_flash_files.DIRECTED:
        run = port_flash_load.LoadRun([(film, port_flash_files.DIRECTED[film]())])
        return load_and_compare(tool, run, [run.open(film, "_level1"), run.drop("_level1"), run.open(film, "_level1"), run.open(film)])
    broken = port_flash_files.BROKEN.items() if film % 5 == 0 else ()
    data = port_flash_files.phrases(-film) if film < 0 else port_flash_files.make(film)
    run = port_flash_load.LoadRun([("x", data), *broken])
    return load_and_compare(tool, run, run.story(random.Random(abs(film))), 600_000)


def run_task(job):
    """A tarefa "flashPlayerRun" num caso inventado."""
    tool, seed = job
    run = port_flash_run.TaskRun([("x", port_flash_run.film(seed))], seed)
    return load_and_compare(tool, run, run.life("x", seed))


def run_disc_film(job):
    """Um filme do disco. Os grandes demoram no original: só abrem e saem."""
    tool, name, data = job
    run = port_flash_load.LoadRun([(name, data)])
    if len(data) > BIG:
        return load_and_compare(tool, run, [run.open(name, "_level1"), run.drop("_level1")], 400_000_000)
    return load_and_compare(tool, run, run.story(random.Random(len(data)), name), 20_000_000)


def run_polygon(job):
    seed, fast = job
    code, contours = set(), port_flash_triangles.polygon(seed)
    return port_flash_triangles.text(contours), port_flash_triangles.original(ee_interp.load_elf(), contours, code, fast), code


def run_state(job):
    tool, path = job
    return compare(tool, bytearray(p2s_reader.Savestate(path).ee_ram()), None)


@unittest.skipUnless(ee_interp.ELF.is_file(), "sem o ELF do jogo")
class FlashFrameTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tool = build_port.build_tool("game_tool")

    def test_scripts(self):
        code, seeds = set(), range(port_flash_scripts.SEEDS)
        with ProcessPoolExecutor(WORKERS) as pool:
            for seed, ((error, count), ran) in zip(seeds, pool.map(run_script, [(self.tool, seed) for seed in seeds])):
                with self.subTest(seed=seed):
                    self.assertIsNone(error)
                    self.assertGreater(count, 0)
                code |= ran
        self.assertEqual(port_flash_frame.missing(ee_interp.load_elf(), code), [], "instruções que nenhum caso executou")

    def commands(self, functions, count, kind="", states=(None,)):
        code, seeds = set(), range(count)
        with ProcessPoolExecutor(WORKERS) as pool:
            for seed, ((error, count), ran) in zip(seeds, pool.map(run_commands, [(self.tool, seed, kind, states[seed % len(states)]) for seed in seeds])):
                with self.subTest(seed=seed):
                    self.assertIsNone(error)
                    self.assertGreater(count, 0)
                code |= ran
        self.assertEqual(port_flash_commands.missing(ee_interp.load_elf(), code, functions), [], "instruções que nenhum caso executou")

    def test_commands(self):
        """O que um filme pede ao jogo: GET e UNICODE, um comando por quadro."""
        self.commands(port_flash_commands.FUNCTIONS, port_flash_commands.SEEDS)

    def test_actions(self):
        """O que um filme manda o jogo fazer."""
        self.commands(port_flash_commands.ACTIONS, port_flash_commands.SEEDS, kind="actions")

    def test_settings(self):
        """As opções, as trapaças e os comandos de O a U."""
        self.commands(port_flash_commands.SETTINGS, port_flash_commands.SETTING_SEEDS, kind="settings")

    def test_heroes(self):
        """Pôr um herói na tela de escolha, com os pacotes dos savestates."""
        folders = {folder for path in test_port_game.EXTRA for folder in path.parents if folder.name == "savestates"}
        states = sorted((path for folder in folders for path in folder.rglob("*charsel*.p2s")), key=lambda path: path.name)
        if len(states) < 2:
            self.skipTest("sem savestates da tela de escolha")
        self.commands(port_flash_commands.HEROES, port_flash_commands.HERO_SEEDS, "heroes", states=(states[0], states[-1]))

    def test_savestates(self):
        states, total = [*test_port_game.objects.SAVESTATES, *test_port_game.EXTRA], 0
        if not states:
            self.skipTest("sem savestates em local-data")
        with ProcessPoolExecutor(WORKERS) as pool:
            for path, (error, count) in zip(states, pool.map(run_state, [(self.tool, path) for path in states])):
                with self.subTest(state=os.path.basename(path)):
                    self.assertIsNone(error)
                total += count
        self.assertGreater(total, 0, "nenhum savestate tem um filme")

    maxDiff = None

    def test_made_films(self):
        """Abrir em vários níveis, rodar, abrir por cima, soltar, e os arquivos estragados."""
        code, films = set(), [*port_flash_files.DIRECTED, *port_flash_load.SEEDS]
        with ProcessPoolExecutor(WORKERS) as pool:
            for film, (error, count, ran) in zip(films, pool.map(run_made_film, [(self.tool, film) for film in films])):
                with self.subTest(film=film):
                    self.assertIsNone(error)
                    self.assertGreater(count, 2)
                code |= ran
        self.assertEqual(port_flash_load.missing(ee_interp.load_elf(), code), [], "instruções que nenhum caso executou")

    def test_task(self):
        """A tarefa "flashPlayerRun" inteira: teclas, botões, avanço dos sprites e a saída de cada tela."""
        code = set()
        with ProcessPoolExecutor(WORKERS) as pool:
            jobs = [(self.tool, seed) for seed in range(port_flash_run.SEEDS)]
            for (_, seed), (error, calls, covered) in zip(jobs, pool.map(run_task, jobs)):
                with self.subTest(seed=seed):
                    self.assertIsNone(error)
                    self.assertGreater(calls, 1000)
                code |= covered
        self.assertEqual(port_flash_run.missing(ee_interp.load_elf(), code), [], "instruções da tarefa que nenhum caso rodou")

    def test_disc_films(self):
        code, films = set(), port_flash_load.disc_movies()
        if not films:
            self.skipTest("sem os arquivos do disco em local-data")
        with ProcessPoolExecutor(WORKERS) as pool:
            for (name, data), (error, count, ran) in zip(films, pool.map(run_disc_film, [(self.tool, *film) for film in films])):
                with self.subTest(film=name):
                    self.assertIsNone(error)
                    self.assertGreaterEqual(count, 2 if len(data) > BIG else 20)
                code |= ran
        self.assertLessEqual(set(port_flash_load.ANIMATED), code, "nenhum filme saiu com um sprite animado")

    def test_triangles(self):
        """A triangulação do port é outra implementação: os mesmos triângulos, na mesma ordem."""
        jobs = [(seed, True) for seed in port_flash_triangles.SEEDS] + [(seed, False) for seed in range(port_flash_triangles.KINDS)]
        code = set()
        with ProcessPoolExecutor(WORKERS) as pool:
            cases = [(job, *case) for job, case in zip(jobs, pool.map(run_polygon, jobs, chunksize=4))]
        cases = [case for case in cases if case[2] is not None]  # contornos que se cruzam: o original não acaba
        self.assertGreater(len(cases), len(jobs) * 3 // 4)
        text = "\n".join([str(len(cases)), *(case[1] for case in cases)])
        done = subprocess.run([str(self.tool), "triangulos"], input=text, capture_output=True, text=True, check=True)
        lines = done.stdout.splitlines()
        self.assertEqual(len(lines), len(cases))
        for line, (job, _, want, ran) in zip(lines, cases):
            with self.subTest(polygon=job):
                self.assertEqual(line, want)
            code |= ran
        self.assertEqual(port_flash_triangles.missing(ee_interp.load_elf(), code), [], "instruções que nenhum caso executou")

    def test_doubles(self):
        """As contas em double que o interpretador faz em Python são as da libgcc do jogo."""
        self.assertEqual(soft_doubles.differences(ee_interp.load_elf(), 400), [])

    def test_text_numbers(self):
        text, want = port_flash_frame.text_numbers(ee_interp.load_elf(), TEXTS)
        done = subprocess.run([str(self.tool), "textos"], input=text, capture_output=True, text=True, check=True)
        self.assertEqual(done.stdout.splitlines(), want)


if __name__ == "__main__":
    unittest.main()
