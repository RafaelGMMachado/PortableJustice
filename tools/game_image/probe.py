#!/usr/bin/env python3
"""Confere funções que nenhum savestate chama: o original e a versão nativa, com argumentos tirados da memória do jogo.

    python tools/game_image/probe.py [--state N] [--tries N] [--json ARQUIVO] [--part I/N] [FUN_xxxxxxxx ...]     sem nomes: todas

O primeiro argumento de um método é um objeto de verdade da classe dele, quando o savestate tem um (achado pela tabela virtual). Os outros
são objetos, vetores e números plausíveis. Os registradores que a definição não declara também recebem valores: se o original usa um deles, a
versão nativa vai divergir, e é assim que aparece um argumento omitido. Uma tentativa em que o original lê endereço inválido, ou não termina,
não vale; a função que só tem tentativas assim fica "sem teste". Quando dá diferença, o original roda de novo com outro lixo na pilha: se ele
próprio muda, a tentativa também não vale.
"""
import argparse
import json
import random
import re
import shutil
import struct
import subprocess
import sys
import threading
from pathlib import Path

import numpy as np

import compare
from compare import GP, M32, M64, RAM_END, STACK_LOW, TEXT_END, Stop, Trace

SCRATCH, SCRATCH_END, STEPS = 0x01FC0000, 0x01FE0000, 60000
VTABLE_OFFSETS = (0, 0, 0, 0x10, 4, 8, 0xC, 0x20, 0x378)


class Server:
    def __init__(self, game, memory):
        self.game, self.memory, self.process = game, memory, None

    def start(self):
        self.process = subprocess.Popen([str(self.game.exe), "--serve", str(self.memory)], stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        border = list(self.game.border)
        self.process.stdin.write(struct.pack(f"<{len(border) + 1}I", len(border), *border))

    def close(self):
        if self.process:
            self.process.kill()
            self.process.wait()
            self.process = None

    def ask(self, at, words, kind, answers):
        """(retorno de 64 bits, bytes não usados, {página: bytes}), ou o texto da falha."""
        if not self.process:
            self.start()
        timer = threading.Timer(10, self.process.kill)
        timer.start()
        try:
            self.process.stdin.write(struct.pack(f"<4I{len(words)}I", at, len(words), kind, len(answers), *words) + answers)
            self.process.stdin.flush()
            out, pages = self.process.stdout, {}
            head = out.read(12)
            while len(head) == 12:
                place, size = struct.unpack("<2I", out.read(8).ljust(8, b"\0"))
                if not size:
                    low, high, left = struct.unpack("<3I", head)
                    return low | high << 32, left, pages
                pages[place] = out.read(size)
        except OSError:
            pass
        finally:
            timer.cancel()
        text = self.process.stderr.read().decode("utf-8", "replace")
        self.close()
        return self.game.explain(text) or "não terminou em 10 s"


class Probe(Trace):
    def __init__(self, game, ram):
        super().__init__(ram, game, (), 1)
        self.steps = 0

    def word(self, address):
        self.steps += 1
        if self.steps > STEPS:
            raise Stop
        return struct.unpack_from("<I", self.ram, address)[0]

    def where(self, address, size):
        if address < 0x00100000 or 0x10000000 <= address < 0x20000000:
            raise Stop  # ponteiro nulo ou registrador do console
        return super().where(address, size)


class State:
    """Um savestate, com os objetos dele separados pela tabela virtual."""

    def __init__(self, game, number):
        ram, _ = compare.load(number)
        self.game, rng = game, random.Random(1)
        for at in range(SCRATCH, SCRATCH_END, 0x1000):  # uma página de zeros, uma de floats
            values = [0] * 1024 if at & 0x1000 else [struct.unpack("<I", struct.pack("<f", rng.uniform(-200, 200)))[0] for _ in range(1024)]
            struct.pack_into("<1024I", ram, at, *values)
        self.ram, functions = bytes(ram), set(game.functions)
        words = np.frombuffer(self.ram, np.uint32)
        heap = np.flatnonzero((words >= TEXT_END) & (words < 0x00400000) & (words % 4 == 0))
        heap = heap[(heap >= 0x00400000 // 4) & (heap < STACK_LOW // 4)]
        self.objects, tables = {}, {}
        for place in heap.tolist():
            table = int(words[place])
            if table not in tables:
                entries, k = [], 1
                while table + 8 * k + 8 <= 0x00400000 and int(words[table // 4 + 2 * k + 1]) in functions:
                    entries.append((struct.unpack_from("<h", self.ram, table + 8 * k)[0], int(words[table // 4 + 2 * k + 1])))
                    k += 1
                tables[table] = entries if len(entries) > 2 else None
            if tables[table]:
                self.objects.setdefault(table, []).append(4 * place)
        self.methods = {}
        for table, entries in tables.items():
            for delta, function in entries or ():
                self.methods.setdefault(function, []).append((table, delta))
        self.pool = [place for places in self.objects.values() for place in places[:20]]

    def pointer(self, rng):
        kind = rng.random()
        if kind < 0.4 and self.pool:
            return rng.choice(self.pool)
        return rng.randrange(SCRATCH, SCRATCH_END - 0x1000, 0x1000) + (0 if kind < 0.8 else 0x40)

    def registers(self, at, rng):
        """8 inteiros e 8 floats, plausíveis para a assinatura."""
        kinds = [kind for kind in self.game.signatures[at][0] if kind != "f4"]
        ints = []
        for i in range(8):
            kind = kinds[i] if i < len(kinds) else "p"
            if kind == "p":
                value = self.pointer(rng)
            else:
                value = rng.choice((0, 0, 1, 1, 2, 3, 5, 10, 0x40, rng.randrange(0x4000)))
            ints.append(value)
        if at in self.methods and (not kinds or kinds[0] == "p"):
            table, delta = rng.choice(self.methods[at])
            ints[0] = rng.choice(self.objects[table]) + delta - rng.choice(VTABLE_OFFSETS)
        floats = [struct.unpack("<I", struct.pack("<f", rng.choice((0.0, 1.0, 0.5, 1 / 60, rng.uniform(-100, 100)))))[0] for _ in range(8)]
        return ints, floats

    def original(self, at, ints, floats, garbage):
        ram = bytearray(self.ram)
        if garbage:
            ram[STACK_LOW:RAM_END] = bytes([garbage]) * (RAM_END - STACK_LOW)
        machine = Probe(self.game, ram)
        try:
            machine.call(at, *ints, gp=GP, floats=floats, wide=True)
        except (Stop, AssertionError, struct.error, RecursionError, IndexError, ValueError, OverflowError, ZeroDivisionError, MemoryError):
            return None
        return machine

    def causes(self, at, ints, floats, folder):
        """[(função, diferença)] das mais fundas que divergem quando `at` roda no original com esses argumentos."""
        machine = Trace(bytearray(self.ram), self.game, self.game.functions, 1, folder)
        try:
            machine.call(at, *ints, gp=GP, floats=floats, wide=True)
        except (Stop, AssertionError, struct.error, RecursionError, IndexError, ValueError, OverflowError, ZeroDivisionError, MemoryError):
            pass
        return [(function, why) for function, why, cause in machine.results if cause]

    def attempt(self, server, at, rng):
        """None se não vale, "" se é igual, ou a diferença."""
        ints, floats = self.registers(at, rng)
        kinds, result = self.game.signatures[at]
        if sum(k != "f4" for k in kinds) > 8 or kinds.count("f4") > 8:
            return None
        machine = self.original(at, ints, floats, 0)
        if not machine:
            return None
        words, left_ints, left_floats = [], list(ints), list(floats)
        for kind in kinds:
            value = left_floats.pop(0) if kind == "f4" else left_ints.pop(0)
            words += [value & M32, value >> 32] if kind in ("i8", "f8") else [value & M32]
        answers = b"".join(struct.pack("<5I", place, kind, bits & M32, bits >> 32 & M32, len(writes)) +
                           b"".join(struct.pack("<2I", start, len(data)) + data for start, data in writes) for place, kind, bits, writes in machine.log)
        got = server.ask(at, words, {"f4": 1, "f8": 2}.get(result, 0), answers)
        why = got if isinstance(got, str) else self.difference(machine, result, got)
        if not why:
            return ""
        again = self.original(at, ints, floats, 0x5A)
        if not again or again.ram[TEXT_END:STACK_LOW] != machine.ram[TEXT_END:STACK_LOW] or (again.v0, again.f0) != (machine.v0, machine.f0):
            return None
        self.failed = at, ints, floats
        shown = ", ".join(f"{value:X}" for value in words)
        return f"({shown}): {why}"

    def difference(self, machine, result, answer):
        value, left, pages = answer
        native = bytearray(self.ram)
        for place, data in pages.items():
            if place < RAM_END:
                native[place:place + len(data)] = data
        found = []
        if native[TEXT_END:STACK_LOW] != machine.ram[TEXT_END:STACK_LOW]:
            mine, theirs = np.frombuffer(native, np.uint32), np.frombuffer(machine.ram, np.uint32)
            places = [4 * int(k) for k in np.flatnonzero(mine != theirs)[:2000] if TEXT_END <= 4 * k < STACK_LOW]
            places = [k for k in places if not STACK_LOW <= int(theirs[k // 4]) & 0x0FFFFFFF < RAM_END]
            found += [f"{k:08X}: port {int(mine[k // 4]):08X}, original {int(theirs[k // 4]):08X}" for k in places[:4]]
            found += [f"... {len(places)} palavras"] if len(places) > 4 else []
        size = {"f4": 32, "i4": 32, "p": 32, "i2": 16, "i1": 8, "i8": 64, "f8": 64}.get(result)
        if size:
            mask, theirs = (1 << size) - 1, machine.f0 if result == "f4" else machine.v0
            if (value ^ theirs) & mask and not STACK_LOW <= theirs & 0x0FFFFFFF < RAM_END:
                found.append(f"retorno: port {value & mask:X}, original {theirs & mask:X}")
        if left:
            found.append("deixou de chamar uma função da fronteira que o original chama")
        return " | ".join(found)


def run(game, number, wanted, tries, good=2, say=lambda *_: None, causes=False):
    """{função: [tentativas iguais, diferentes, a primeira diferença, as causas dela]}"""
    state, results = State(game, number), {}
    folder = game.exe.parent / f"probe{compare.build.os.getpid()}"
    folder.mkdir(exist_ok=True)
    memory = folder / "ram.bin"
    memory.write_bytes(state.ram[0x00100000:] + bytes(0x4000))
    server = Server(game, memory)
    try:
        for i, at in enumerate(wanted):
            rng, equal, different, first, found = random.Random(at * 31 + number), 0, 0, None, []
            for _ in range(tries):
                why = state.attempt(server, at, rng)
                if why == "":
                    equal += 1
                elif why:
                    different += 1
                    if causes and not first:
                        found = state.causes(*state.failed, folder)
                    first = first or why
                if equal + different >= good and (equal >= good or different >= good):
                    break
            results[at] = [equal, different, first, found]
            if i % 100 == 99:
                say(f"{i + 1} de {len(wanted)}")
    finally:
        server.close()
        shutil.rmtree(folder, ignore_errors=True)
    return results


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("functions", nargs="*")
    parser.add_argument("--repo", type=Path, default=compare.ROOT)
    parser.add_argument("--state", type=int, default=0)
    parser.add_argument("--tries", type=int, default=12)
    parser.add_argument("--part", default="0/1")
    parser.add_argument("--json", type=Path)
    parser.add_argument("--cause", action="store_true", help="aponta a função mais funda que diverge")
    options = parser.parse_args()
    sys.setrecursionlimit(5000)
    game = compare.Game(options.repo)
    wanted = [int(re.sub(r"(?i)^(fun_|func_|0x)", "", name), 16) for name in options.functions] or sorted(game.checkable)
    part, parts = map(int, options.part.split("/"))
    wanted = [at for at in wanted if at in game.checkable][part::parts]
    results = run(game, options.state, wanted, options.tries, say=lambda *text: print(*text, file=sys.stderr, flush=True), causes=options.cause)
    for at, (equal, different, why, causes) in results.items():
        if different:
            print(f"DIFERE FUN_{at:08x}: {different} de {equal + different} {why}")
            for function, reason in causes:
                if function != at:
                    print(f"    causa FUN_{function:08x}: {reason}")
        elif options.functions and not equal:
            print(f"SEM TESTE FUN_{at:08x}")
    print(f"{sum(e > 0 and not d for e, d, *_ in results.values())} iguais, {sum(d > 0 for _, d, *_ in results.values())} diferentes, "
          f"{sum(not e and not d for e, d, *_ in results.values())} sem teste")
    if options.json:
        options.json.write_text(json.dumps({f"{at:08x}": found for at, found in results.items()}))
    return int(any(d for _, d, *_ in results.values()))


if __name__ == "__main__":
    sys.exit(main())
