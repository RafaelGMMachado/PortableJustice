"""port/game/script_tool: o agendador de scripts e o free do jogo contra o código original do ELF.

Os dois lados recebem o mesmo caso e os mesmos retornos de script; o teste compara o estado a cada quadro
(ou a cada free). Com savestates locais, os casos partem do estado real do jogo.
"""
import random
import struct
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tests"))
import build_port  # noqa: E402
import ee_interp  # noqa: E402
import p2s_reader  # noqa: E402

SAVESTATES = sorted((ROOT / "local-data" / "savestates").glob("*.p2s"))
SLOTS, GP = 22, 0x003FECF0  # gp: decomp/config/symbol_addrs.txt
THREADS, NULL_SCRIPT, PAUSED = 0x00575E50, 0x003FB030, 0x003F786C
TASK_COUNT, TASK_POSITION, BUILT, REGISTERED = 0x003F7338, 0x003F733C, 0x003FADA0, 0x003F7AE8
HEAP, FIXED, FIXED_COUNT, FREE_HOOKS, FREED_NAME = 0x005CE6D8, 0x005CE3C0, 0x003F7CB0, 0x003FAEEC, 0x003F7CA8
FAKE, SET_TIME, RUN = 0x01FE0000, 0x01FE0100, 0x01FE0200  # scripts falsos, numa área sem uso da RAM


def run_case(slots, results, frames, paused=0):
    values = [paused, *(v for slot in slots for v in slot), frames, len(results), *results]
    return " ".join(map(str, values))


def original_run(ram, slots, results, frames, paused=0, fresh=True):
    """Roda os quadros com o código do jogo, trocando só o interpretador de scripts por um falso."""
    machine = ee_interp.Machine(bytearray(ram))
    word, put = machine.word, machine.set_word
    scripts = [NULL_SCRIPT, FAKE, FAKE + 4]
    ids = {0: 0, **{address: i for i, address in enumerate(scripts)}}
    for address in scripts:
        put(address, FAKE + 0x20)
    put(FAKE + 0x20 + 0x14, SET_TIME)
    put(FAKE + 0x20 + 0x2C, RUN)
    left, calls = list(results), []

    def set_time(script, time, *_):
        calls.append(f"t{ids[script]}:{ee_interp.signed(time, 32)}")

    def run(script, function, *_):
        calls.append(f"r{ids[script]}:{ee_interp.signed(function, 32)}")
        return left.pop(0) if left else -1

    machine.hooks = {SET_TIME: set_time, RUN: run, 0x00376BE0: lambda *_: 0}  # 0x00376BE0 = atexit
    if fresh:
        assert word(BUILT) == word(REGISTERED) == word(TASK_COUNT) == 0
        assert machine.call(0x00171EA0, gp=GP) == THREADS
        assert word(TASK_COUNT) == 1 and word(0x00561580) == 0x00171F18
    for i, (wait, script, function, time) in enumerate(slots):
        element = THREADS + 0x5C + 20 * i
        put(THREADS + 4 + 4 * i, wait)
        put(element, scripts[script] if script else 0)
        put(element + 4, function)
        struct.pack_into("<H", machine.ram, element + 12, time)
    put(PAUSED, paused)
    lines = []
    for _ in range(frames):
        calls.clear()
        machine.call(0x00171F18, gp=GP)
        fields = [str(ee_interp.signed(machine.ram[THREADS], 8))]
        for i in range(SLOTS):
            element = THREADS + 0x5C + 20 * i
            wait, function = (ee_interp.signed(word(a), 32) for a in (THREADS + 4 + 4 * i, element + 4))
            fields.append(f"{wait},{ids[word(element)]},{function},{word(element + 12) & 0xFFFF}")
        lines.append(" ".join(fields + calls))
    return lines


def random_slots(seed):
    rng = random.Random(seed)
    slots = [(rng.choice((-1, -1, 0, 1, 2, 3, 9)), rng.randrange(3), rng.randrange(-3, 40),
              rng.choice((0, 5, 65534, 65535))) for _ in range(SLOTS)]
    results = [rng.choice((-1, 0, 1, 1, 2, 3, 12, -2, 0x7FFFFFFF)) for _ in range(120)]
    return slots, results


def saved_slots(ram):
    slots = []
    for i in range(SLOTS):
        script, function = struct.unpack_from("<Ii", ram, THREADS + 0x5C + 20 * i)
        wait, time = struct.unpack_from("<i", ram, THREADS + 4 + 4 * i)[0], struct.unpack_from("<H", ram, THREADS + 0x68 + 20 * i)[0]
        slots.append((wait, int(script != 0), function, time))
    return slots


class HeapCase:
    """Descrição dos heaps lida de uma RAM do EE, para o lado nativo, e a execução do lado original."""

    def __init__(self, ram):
        self.ram = bytearray(ram)
        word = lambda a: struct.unpack_from("<I", self.ram, a)[0]
        signed = lambda a: struct.unpack_from("<i", self.ram, a)[0]
        self.header = word(HEAP + 0x24)
        values = [self.header, signed(HEAP + 0x28), signed(HEAP + 8), signed(HEAP + 12), signed(HEAP + 0x18)]
        self.used = []
        for head in (HEAP, HEAP + 4):
            nodes, node, previous = [], word(head), 0
            while node:
                assert word(node + 4) == node + self.header and word(node + 16) == previous
                nodes.append((node, word(node), signed(node + 8), int(word(node + 20) == FREED_NAME)))
                previous, node = node, word(node + 12)
            values += [len(nodes), *(v for n in nodes for v in n)]
            self.used = nodes  # fica a última lista, a de usados
        self.fixed = word(FIXED_COUNT)
        self.blocks = []
        values.append(self.fixed)
        for i in range(self.fixed):
            heap = FIXED + 0x48 * i
            count, size, chunks, node = word(heap + 8), word(heap + 12), [], word(heap)
            while node:
                chunks.append((node, word(node + 4)))
                node = word(node)
            free, node = [], word(heap + 4)
            while node:
                free.append(node)
                node = word(node)
            taken = set(free)
            self.blocks += [b for _, base in chunks for b in range(base, base + count * size, size) if b not in taken]
            values += [count, size, word(heap + 0x1C), len(free), *free,
                       len(chunks), *(v for c in chunks for v in c)]
        self.values = values

    def operations(self, rng, general, fixed):
        chosen = [n[0] + self.header for n in rng.sample(self.used, min(general, len(self.used)))]
        chosen += rng.sample(self.blocks, min(fixed, len(self.blocks))) + [0]
        rng.shuffle(chosen)
        return chosen

    def text(self, operations):
        return " ".join(map(str, [*self.values, len(operations), *operations]))

    def original(self, operations):
        machine = ee_interp.Machine(bytearray(self.ram))
        word, lines = machine.word, []
        signed = lambda a: ee_interp.signed(word(a), 32)
        for address in operations:
            machine.call(0x0017C548, address, gp=GP)
            fields = [f"{signed(HEAP + 8)} {signed(HEAP + 12)} {signed(HEAP + 0x18)}"]
            for i in range(self.fixed):
                heap = FIXED + 0x48 * i
                first = word(heap + 4)
                fields.append(f"{signed(heap + 0x1C)},{first},{word(first) if first else 0}")
            lines.append(" ".join(fields))
        for head in (HEAP, HEAP + 4):
            node, previous, fields = word(head), 0, []
            while node:
                fields.append(f" {node},{signed(node)},{signed(node + 8)},{int(word(node + 20) == FREED_NAME)},"
                              f"{int(word(node + 16) == previous)}")
                previous, node = node, word(node + 12)
            lines.append("".join(fields))
        return lines


def small_heap(ram, rng, nodes=60, max_free=12):
    """Heap inventado sobre a RAM do ELF: blocos vizinhos e com vãos, usados e livres, e dois de bloco fixo."""
    ram = bytearray(ram)
    put = lambda a, *values: struct.pack_into(f"<{len(values)}I", ram, a, *(v & 0xFFFFFFFF for v in values))
    address, header, lists = 0x01000000, 0x40, ([], [])
    for _ in range(nodes):
        size = 64 * rng.randint(1, 8)
        lists[rng.random() < 0.8].append((address, size))
        address += header + size + rng.choice((0, 0, 0, 64))
    for members in lists:
        rng.shuffle(members)
    for members, kind in zip(lists, (3, 2)):
        addresses = [0, *(a for a, _ in members), 0]
        for i, (node, size) in enumerate(members, 1):
            put(node, kind, node + header, size, addresses[i + 1], addresses[i - 1], FREED_NAME if kind == 3 else 0)
    put(HEAP, *(m[0][0] if m else 0 for m in lists), *map(len, lists))
    put(HEAP + 0x18, sum(s + header for _, s in lists[0]))
    put(HEAP + 0x24, header, max_free)
    put(FIXED_COUNT, 2)
    for i, size in enumerate((8, 32)):
        chunk, heap = 0x01800000 + 0x10000 * i, FIXED + 0x48 * i
        put(chunk, chunk + 0x4000, chunk + 0x40)
        put(chunk + 0x4000, 0, chunk + 0x4040)
        put(heap, chunk, 0, 10, size)
        put(heap + 0x1C, 20)
    return HeapCase(ram)


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class ScriptTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = build_port.build_tool("script_tool")
        cls.elf = ee_interp.load_elf() if ee_interp.ELF.is_file() else None

    def native(self, command, text=""):
        result = subprocess.run([str(self.exe), command], input=text, capture_output=True, text=True,
                                encoding="utf-8", timeout=60)
        self.assertEqual(result.returncode, 0, result.stdout[-2000:] + result.stderr)
        return result.stdout.splitlines()

    def need_elf(self):
        if self.elf is None:
            self.skipTest("sem o executável do jogo em local-data/target")

    def need_savestates(self):
        self.need_elf()
        if not SAVESTATES:
            self.skipTest("sem savestates em local-data/savestates")

    def test_selftest(self):
        self.assertNotIn("FALHOU", "\n".join(self.native("selftest")))

    def test_scheduler_matches_the_original_code(self):
        self.need_elf()
        for seed in range(24):
            slots, results = random_slots(seed)
            paused = int(seed == 23)
            want = original_run(self.elf, slots, results, 40, paused)
            self.assertEqual(self.native("run", run_case(slots, results, 40, paused)), want, f"semente {seed}")

    def test_original_destructors_and_rtti(self):
        """Os fatos que o selftest exige do lado nativo, conferidos no código original."""
        self.need_elf()
        machine = ee_interp.Machine(bytearray(self.elf))
        word, put, released = machine.word, machine.set_word, []
        text = lambda a: bytes(machine.ram[a:machine.ram.index(0, a)]).decode()
        machine.hooks = {0x00376BE0: lambda *_: 0, RUN: lambda pointer, *_: released.append(pointer)}
        put(FREE_HOOKS, FAKE)
        put(FAKE + 8, RUN)
        machine.call(0x00171EA0, gp=GP)
        self.assertEqual([word(THREADS + 0x214), text(word(0x00561588))], [0x003B66C0, "Script"])
        machine.call(0x00171E78, gp=GP)
        self.assertEqual((released, word(THREADS + 0x214)), ([], 0x003B66E0))
        machine.call(0x00171E50, THREADS, 3, gp=GP)
        self.assertEqual(released, [THREADS])
        machine.call(0x00380F18, THREADS + 0x5C, 3, gp=GP)
        machine.call(0x00380F18, THREADS + 0x70, 2, gp=GP)
        self.assertEqual(released, [THREADS, THREADS + 0x5C])
        self.assertEqual((word(THREADS + 0x64), word(THREADS + 0x6C)), (0x003B7050, 0x003B1948))

        derived = machine.call(0x00386D38, gp=GP)
        base = machine.call(0x00386CF8, gp=GP)
        self.assertEqual((text(word(derived)), word(derived + 8)), ("18LevelScriptThreads", base))
        self.assertEqual(text(word(base)), "t12ThreadSystem2Z19LevelScriptFunctioni22")
        self.assertEqual(text(word(machine.call(0x0038AB80, gp=GP))), "14ScriptFunction")
        self.assertEqual(text(word(machine.call(0x00380DD0, gp=GP))), "19LevelScriptFunction")
        # Vtables montadas à mão no script_tool: RTTI, destrutor e o passo de uma vaga.
        for table, functions in {0x003B7050: (0x0038AB80, 0x0019D090), 0x003B1948: (0x00380DD0, 0x00380F18),
                                 0x003B66E0: (0x00386CF8, 0x00386C58, 0x00344B28),
                                 0x003B66C0: (0x00386D38, 0x00171E50, 0x00171F48)}.items():
            entries = [v for f in functions for v in (0, f)] + [0, 0]
            self.assertEqual([word(table + 4 * i) for i in range(len(entries))], entries)

    def test_free_matches_the_original_code(self):
        self.need_elf()
        for seed in range(24):
            rng = random.Random(seed)
            case = small_heap(self.elf, rng)
            operations = case.operations(rng, 60, 30)
            self.assertEqual(self.native("free", case.text(operations)), case.original(operations), f"semente {seed}")

    def test_savestates(self):
        self.need_savestates()
        waiting = 0
        for path in SAVESTATES:
            with self.subTest(path.name):
                ram = p2s_reader.Savestate(path).ee_ram()
                slots = saved_slots(ram)
                wait = max(s[0] for s in slots)
                waiting += wait >= 0
                paused = int(struct.unpack_from("<i", ram, PAUSED)[0] != 0)
                results, frames = [3, 1, 0, 2, -1], max(wait, 0) + 12
                want = original_run(ram, slots, results, frames, paused, fresh=False)
                self.assertEqual(self.native("run", run_case(slots, results, frames, paused)), want)

                if struct.unpack_from("<I", ram, FREE_HOOKS)[0] == 0:
                    for limit in (None, -0x7FFFFFFF):  # o limite do jogo, e outro que força a junção de blocos
                        patched = bytearray(ram)
                        if limit is not None:
                            struct.pack_into("<i", patched, HEAP + 0x28, limit)
                        case = HeapCase(patched)
                        operations = case.operations(random.Random(1), 30, 60)
                        self.assertEqual(self.native("free", case.text(operations)), case.original(operations))
        self.assertGreater(waiting, 0, "nenhum savestate tem script em espera")


if __name__ == "__main__":
    unittest.main()
