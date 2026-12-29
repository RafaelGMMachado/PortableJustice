#!/usr/bin/env python3
"""Confere funções do jogo, uma a uma: o C nativo contra o original do console, com as chamadas de verdade de um savestate.

    python tools/game_image/compare.py FUN_0018A9F8 [...]        nos savestates do índice que chamam a função
    python tools/game_image/compare.py --state 5 [--task 183a58] todas as funções que as tarefas daquele quadro chamam
    python tools/game_image/compare.py --index [--state N ...]   refaz o índice (função -> savestates e tarefas)

O original roda uma tarefa do quadro no interpretador (tests/ee_interp.py). Em cada chamada a uma função pedida, a memória de antes vai para
o executável de build.py, que chama a versão nativa com os mesmos argumentos; no fim, a RAM inteira, o scratchpad e o retorno têm que ser
iguais. Nada é escrito por função: os dados ficam nos mesmos endereços nos dois lados.

As funções sem versão nativa (sistema do console, VU0) são a fronteira: respondem zero, ou o que o original respondeu, e a nativa precisa
chamar as mesmas, na mesma ordem. Os argumentos dados a elas NÃO são conferidos. A pilha do console fica de fora.
"""
import argparse
import json
import re
import struct
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path[:0] = [str(HERE), str(HERE.parent), str(ROOT / "tests")]
import numpy as np  # noqa: E402

import build  # noqa: E402
import p2s_reader  # noqa: E402
import signatures  # noqa: E402
from ee_interp import M32, M64, Machine, Wide  # noqa: E402

GP, RAM_END, TEXT_END, STACK_LOW = 0x003FECF0, 0x02000000, 0x0039FFD8, 0x01FE0000
ELF = build.MAIN / "local-data" / "target" / "SLUS_213.04"
INDEX = build.CACHE.parent / "index"  # um arquivo por savestate: {tarefa: [funções]}
VU0 = {0x00105950, 0x00319DD0}  # a pose e a capa, em instruções da VU0: têm teste próprio no port


class Stop(Exception):
    pass


class Trace(Machine):
    """O original; `wanted`: funções a conferir, no máximo `times` vezes cada (com 0, só anota as que rodaram)."""

    def __init__(self, ram, game, wanted, times=1, folder=None, deadline=None):
        super().__init__(ram)
        self.game, self.wanted, self.times, self.deadline = game, dict.fromkeys(wanted, 0), times, deadline
        self.folder, self.log, self.hardware, self.results = folder, [], {}, []
        from port_flash_movies import text_library
        for at, answers in game.border.items():
            self.hooks[at] = self.library(at) if answers else self.border(at)
        for at in game.native_library:
            self.hooks[at] = self.native_library(at)
        self.touched = None  # dentro de uma biblioteca: {bloco de 16 bytes: como estava antes do primeiro acesso}
        self.hooks.update({at: self.noted(function) for at, function in text_library(self).items()})
        for at in wanted:
            self.hooks[at] = self.wanted_call(at)

    def where(self, address, size):
        if address in (0x1000D000, 0x1000D400):
            self.scratchpad_dma(address)
        if 0x10000000 <= address < 0x20000000:
            return self.hardware.setdefault(address & ~15, bytearray(16)), address & 15
        if 0x20000000 <= address < 0x40000000:
            address &= RAM_END - 1
        if self.touched is not None and address < RAM_END:
            block = address & ~15
            if block not in self.touched:
                self.touched[block] = bytes(self.ram[block:block + 16])
        return super().where(address, size)

    def noted(self, function):
        """Uma função de texto feita em Python escreve direto na memória, a partir do primeiro argumento."""
        def hook(to, second, third, *rest):
            if self.touched is not None and to < RAM_END:
                for block in range(to & ~15, min(to + max(4096, third if third < 1 << 20 else 0), RAM_END), 16):
                    self.touched.setdefault(block, bytes(self.ram[block:block + 16]))
            return function(to, second, third, *rest)
        return hook

    def scratchpad_dma(self, channel):
        """Os canais 8 e 9 copiam entre a memória e o scratchpad assim que são ligados."""
        register = lambda at: int.from_bytes(self.hardware.get(channel + at, b"")[:4], "little")
        memory, pad, size = register(0x10) & RAM_END - 1, register(0x80) & 0x3FF0, register(0x20) * 16
        if channel == 0x1000D000:
            self.ram[memory:memory + size] = self.pad[pad:pad + size]
        else:
            self.pad[pad:pad + size] = self.ram[memory:memory + size]

    def nested(self, at, hook):
        r, f = self.registers, self.fregs
        self.hooks.pop(at)
        try:
            self.call(at, *(x & M64 for x in r[4:12]), gp=r[28] & M32, stack=r[29] & M32, floats=f[12:20], wide=True)
        finally:
            self.hooks[at] = hook
            self.registers, self.fregs = r, f
        f[0] = self.f0
        return self.v0, self.f0

    def arguments(self, at):
        """(tipo, bits) de cada argumento, conforme a definição; vazio se ela não é conhecida."""
        ints, floats, found = list(self.registers[4:12]), list(self.fregs[12:20]), []
        stack = self.registers[29] & M32
        for kind in self.game.signatures.get(at, ((), ""))[0]:
            place = floats if kind == "f4" else ints
            if place:
                found.append((kind, place.pop(0) & M64))
            else:  # do nono em diante, na pilha, uma casa de 8 bytes para cada
                memory, start = self.where(stack, 8)
                found.append((kind, int.from_bytes(memory[start:start + 8], "little")))
                stack += 8
        return found

    def library(self, at):
        """Biblioteca sem versão nativa: o original responde, e a nativa recebe a resposta e o que ela escreveu."""
        kind = self.game.returned(at)

        def hook(*_):
            outer, self.touched, size = self.touched, {}, len(self.log)
            value, real = self.nested(at, hook)
            del self.log[size:]
            writes = []
            for block, before in sorted(self.touched.items()):
                now = bytes(self.ram[block:block + 16])
                if now != before and block < STACK_LOW:
                    first = next(i for i in range(16) if now[i] != before[i])
                    last = next(i for i in range(15, -1, -1) if now[i] != before[i])
                    if first == 0 and writes and writes[-1][0] + len(writes[-1][1]) == block:
                        writes[-1] = (writes[-1][0], writes[-1][1] + now[:last + 1])
                    else:
                        writes.append((block + first, now[first:last + 1]))
            if outer is not None:
                for block, before in self.touched.items():
                    outer.setdefault(block, before)
            self.touched = outer
            self.log.append((at, kind, real if kind == 1 else value & M64, writes))
            return Wide(value)
        return hook

    def native_library(self, at):
        """Biblioteca com versão nativa: o que ela chama por dentro no original não conta."""
        def hook(*_):
            size = len(self.log)
            value, _ = self.nested(at, hook)
            del self.log[size:]
            return Wide(value)
        return hook

    def border(self, at):
        def hook(*_):
            self.log.append((at, self.game.returned(at), 0, ()))
            self.fregs[0] = 0
            return Wide(0)
        return hook

    def wanted_call(self, at):
        def hook(*_):
            if self.deadline and time.time() > self.deadline:
                raise Stop
            if self.wanted[at] >= max(self.times, 1) or self.times and at not in self.game.checkable:
                return Wide(self.nested(at, hook)[0])
            self.wanted[at] += 1
            if not self.times:  # basta saber que rodou: daqui em diante ela corre sem parar aqui
                value = self.nested(at, hook)[0]
                self.hooks.pop(at, None)
                return Wide(value)
            before, pad, start, seen, arguments = bytes(self.ram), bytes(self.pad), len(self.log), len(self.results), self.arguments(at)
            value, real = self.nested(at, hook)
            why = self.check(at, before, pad, arguments, self.log[start:], value, real)
            # A causa está nela se nada do que ela chamou, e foi conferido, deu diferença.
            self.results.append((at, why, bool(why) and not any(found for _, found, _ in self.results[seen:])))
            return Wide(value)
        return hook

    def check(self, at, before, pad, arguments, log, value, real):
        """None, ou a diferença da versão nativa."""
        words, result = [], self.game.signatures[at][1]
        for kind, bits in arguments:
            words += [bits & M32, bits >> 32] if kind in ("i8", "f8") else [bits & M32]
        answers = b"".join(struct.pack("<5I", place, kind, bits & M32, bits >> 32 & M32, len(writes)) +
                           b"".join(struct.pack("<2I", start, len(data)) + data for start, data in writes) for place, kind, bits, writes in log)
        border = list(self.game.border)
        head = struct.pack("<5I", at, len(words), {"f4": 1, "f8": 2}.get(result, 0), len(border), len(answers))
        source, target = self.folder / "in.bin", self.folder / "out.bin"
        with open(source, "wb") as file:
            file.write(head + struct.pack(f"<{len(words)}I", *words) + struct.pack(f"<{len(border)}I", *border) + answers)
            file.write(memoryview(before)[0x00100000:RAM_END])
            file.write(pad)
        try:
            done = subprocess.run([str(self.game.exe), str(source), str(target)], capture_output=True, text=True, errors="replace", timeout=30)
        except subprocess.TimeoutExpired:
            return "não terminou em 30 s"
        if done.returncode:
            return self.game.explain(done.stderr) or f"parou com o código {done.returncode}"
        got = target.read_bytes()
        _, low, high, left = struct.unpack_from("<4I", got)
        native = np.frombuffer(got, np.uint8, STACK_LOW - TEXT_END, 16)
        original = np.frombuffer(self.ram, np.uint8, STACK_LOW - TEXT_END, TEXT_END)
        places = sorted({int(k) + TEXT_END & ~3 for k in np.flatnonzero(native != original)[:4000]})
        del original
        # Um ponteiro para a pilha não se compara: cada lado tem a sua.
        places = [k for k in places if not STACK_LOW <= self.word(k) & 0x0FFFFFFF < RAM_END]
        found = [f"{k:08X}: port {struct.unpack_from('<I', got, 16 + k - TEXT_END)[0]:08X}, original {self.word(k):08X}" for k in places[:6]]
        if len(places) > 6:
            found.append(f"... {len(places)} palavras")
        size = {"f4": 32, "i4": 32, "p": 32, "i2": 16, "i1": 8, "i8": 64, "f8": 64}.get(result)
        if size:
            mask, mine, theirs = (1 << size) - 1, low | high << 32, real if result == "f4" else value
            if (mine ^ theirs) & mask and not (result == "p" and STACK_LOW <= theirs & 0x0FFFFFFF < RAM_END):
                found.append(f"retorno: port {mine & mask:X}, original {theirs & mask:X}")
        if left:
            found.append("deixou de chamar uma função da fronteira que o original chama")
        return " | ".join(found) or None


class Game:
    def __init__(self, repo=ROOT, out=None, workers=3):
        self.repo = Path(repo).resolve()
        self.exe, self.natives, self.errors = build.build(self.repo, out, workers)
        self.signatures, self.outside = signatures.signatures(self.repo, workers)
        census = json.loads((self.repo / "docs/census/functions.json").read_text(encoding="utf-8-sig"))["functions"]
        libc = (self.repo / "port/game/libc.cpp").read_text(encoding="utf-8") + (HERE / "libs.c").read_text(encoding="utf-8")
        self.native_library = {int(k, 16) for k in re.findall(r"^\w[^;=(]*\bFUN_([0-9a-f]{8})\([^;]*\{", libc, re.M)} & self.natives
        self.border, self.functions = dict.fromkeys(VU0, False), []
        for item in census:
            at = int(item["start"], 0)
            if at not in self.natives or item["origin"] == "sdk" or item["origin"] == "libc" and at not in self.native_library:
                self.border[at] = item["origin"] != "sdk" and (item["origin"] != "game" or 0x00344000 <= at < 0x00346900)
            elif at not in self.native_library and at not in VU0:
                self.functions.append(at)
        self.checkable = {at for at in self.functions if at in self.signatures and "S" not in (*self.signatures[at][0], self.signatures[at][1])}
        self.symbols = None

    def returned(self, at):
        """0 inteiro, 1 float, 2 double."""
        return {"f4": 1, "f8": 2}.get(self.signatures[at][1] if at in self.signatures else self.outside.get(at), 0)

    def explain(self, text):
        """Troca os endereços de uma queda pelos nomes das funções."""
        text = text.strip()
        if not text.startswith("queda"):
            return text[:300]
        names = []
        for at in dict.fromkeys(re.findall(r"\b2[0-9a-f]{6}\b", text)):
            name = self.function_of(int(at, 16))
            if name and name not in names:
                names.append(name)
        return f"queda ao acessar {text.split('acesso ')[1].split()[0]}, em " + " < ".join(names[:6])

    def function_of(self, at):
        if self.symbols is None:
            import symbols
            self.symbols = symbols.load(self.exe.parent / "linked.pdb")
        return self.symbols(at)


def states():
    import test_port_game
    return [*test_port_game.objects.SAVESTATES, *test_port_game.EXTRA]


def game_text():
    """O código do jogo como está no disco: os savestates têm um patch de widescreen em duas funções da câmera."""
    data = ELF.read_bytes()
    table = struct.unpack_from("<I", data, 28)[0]
    offset, start = struct.unpack_from("<2I", data, table + 4)
    return data[offset + 0x00100000 - start:offset + TEXT_END - start]


def load(number):
    import test_port_game as frame
    ram = bytearray(p2s_reader.Savestate(states()[number]).ee_ram())
    ram[0x00100000:TEXT_END] = game_text()
    struct.pack_into("<I", ram, frame.objects.BUFFER, frame.DRAW_BUFFERS[0])
    word = lambda at: struct.unpack_from("<I", ram, at)[0]
    return ram, [word(frame.TASKS + 16 * i) for i in range(word(frame.TASK_COUNT))]


def run_state(game, number, wanted, only=None, times=1, seconds=None, say=lambda *_: None):
    """[(função, diferença ou None, é a causa)] de um savestate."""
    folder = game.exe.parent / f"run{number}"
    folder.mkdir(exist_ok=True)
    ram, tasks = load(number)
    machine = Trace(ram, game, wanted, times, folder, time.time() + seconds if seconds else None)
    ran = {}
    for task in tasks:
        first, before = len(machine.results), dict(machine.wanted)
        if not times:
            machine.wanted = dict.fromkeys(wanted, 0)
            before = dict(machine.wanted)
            machine.hooks.update({at: machine.wanted_call(at) for at in wanted})
        if only and task not in only:
            continue
        try:
            machine.call(task, gp=GP)
            note = ""
        except Stop:
            note = "parou no tempo"
        except Exception as error:  # o interpretador não tem tudo; o que já foi conferido vale
            note = f"o original parou: {type(error).__name__} {error}"
        ran[task] = [at for at, count in machine.wanted.items() if count > before[at]]
        say(f"savestate {number}, tarefa {task:08X}: {len(machine.results) - first} conferidas, "
            f"{sum(bool(r[1]) for r in machine.results[first:])} diferentes {note}")
        if note == "parou no tempo":
            break
    return machine.results, ran


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("functions", nargs="*")
    parser.add_argument("--repo", type=Path, default=ROOT)
    parser.add_argument("--state", type=int, action="append")
    parser.add_argument("--task", type=lambda x: int(x, 16), action="append")
    parser.add_argument("--index", action="store_true")
    parser.add_argument("--times", type=int, default=3, help="chamadas conferidas de cada função por savestate")
    parser.add_argument("--states-each", type=int, default=2, help="quantos savestates do índice usar para cada função")
    parser.add_argument("--seconds", type=float, default=300, help="limite por savestate")
    parser.add_argument("--json", type=Path)
    options = parser.parse_args()
    game, say = Game(options.repo), lambda *text: print(*text, flush=True)
    if options.index:
        for number in options.state or range(len(states())):
            _, ran = run_state(game, number, game.functions, options.task, 0, options.seconds, say)
            INDEX.mkdir(exist_ok=True)
            (INDEX / f"{number}.json").write_text(json.dumps(ran))
        return 0
    wanted = [int(re.sub(r"(?i)^(fun_|0x)", "", name), 16) for name in options.functions]
    plan, idle = {}, []
    if wanted and not options.state:
        index = {}
        for path in sorted(INDEX.glob("*.json"), key=lambda path: int(path.stem)):
            for task, functions in json.loads(path.read_text()).items():
                for at in functions:
                    index.setdefault(at, []).append((int(path.stem), int(task)))
        for at in wanted:
            places = index.get(at, [])
            idle += [at] if not places else []
            for number, task in places[:options.states_each]:
                plan.setdefault(number, set()).add(task)
    else:
        plan = {number: set(options.task or ()) for number in options.state or [0]}
    results = {}
    for number, tasks in plan.items():
        for at, why, cause in run_state(game, number, wanted or game.functions, tasks, options.times, options.seconds, say)[0]:
            results.setdefault(at, []).append((number, why, cause))
    bad = {at: [r for r in found if r[1]] for at, found in results.items()}
    for at, found in sorted(bad.items()):
        if found:
            number, why, cause = next((r for r in found if r[2]), found[0])
            say(f"{'CAUSA   ' if any(r[2] for r in found) else 'depende '} FUN_{at:08x}: {len(found)} de {len(results[at])} (savestate {number}) {why}")
    unchecked = [at for at in wanted if at not in results]
    for at in unchecked:
        say(f"SEM TESTE FUN_{at:08x}: " + ("nenhum savestate do índice chama" if at in idle else
                                           "struct por valor ou sem C no PC" if at not in game.checkable else "não rodou"))
    say(f"{len(results)} funções conferidas, {sum(not f for f in bad.values())} iguais, {sum(bool(f) for f in bad.values())} diferentes, {len(unchecked)} sem teste")
    if options.json:
        options.json.write_text(json.dumps({f"{at:08x}": found for at, found in results.items()}))
    return int(any(bad.values()) or bool(unchecked))


if __name__ == "__main__":
    sys.exit(main())
