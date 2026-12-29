"""port/game/objects_tool: as três tarefas de objetos contra o código original do ELF.

Os dois lados recebem o mesmo caso; o teste compara, a cada quadro, as chamadas aos objetos (atualizar, destruir,
desenhar e a camada), a fila de desenho, as posições dos jogadores e o tremor, e no fim todas as listas. Só os
métodos dos objetos são falsos. Com savestates locais, os casos partem do estado real do jogo.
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
GP, GRID = 0x003FECF0, 120
VISIBILITY, RUN, DRAW, QSORT = 0x00160310, 0x00183A58, 0x001831D8, 0x00377160
FRAME, USED_BLOCKS, FREE_BLOCKS, SCENE, EXCLUDED = 0x003F736C, 0x003F7C90, 0x003F7D9C, 0x003F7D52, 0x003F7D88
PAUSES, REFERENCE, HEIGHT = (0x003F786C, 0x003F6ECC, 0x003F798C), 0x006BC900, 0x006BC8F8
DRAW_ON, LAYER, CAPACITY, BUFFER, CURSOR = 0x003F7D90, 0x003F7D24, 0x003F7318, 0x003FAA64, 0x003FAA68
VISIBLE, CAMERA, PLAYER_COUNT, PLAYERS = 0x003F7D91, 0x003FABF8, 0x003F85F8, 0x006C2D60
POSITION_COUNT, POSITIONS = 0x003FAF64, 0x005CE810
QUEUE_COUNT, QUEUE_ORDER, QUEUE, LATE_COUNT = 0x003FAF70, 0x005EAD70, 0x005EAE70, 0x003F7DA0
VOLUMES = ((0x006BEF60, 0x006C1DC8), (0x006BF008, 0x006C1DE0))
SHAKE, CAMERA_SHAKE, PAD_COUNT, PAD_PLAYERS, PADS = 0x003F7EE0, 0x003FAC08, 0x003FABF4, 0x003FABE8, 0x003FB1C8
RUMBLE_ON, RUMBLES, FREE_HOOKS = 0x003F7DF8, 0x005ECA50, 0x003FAEEC
# (cabeças, quantidade), na ordem de kLists em objects_tool.cpp
LISTS = ((0x003FAF40, 1), (0x005CE840, 15), (0x005CE880, 60), (0x005CE970, GRID * GRID), (0x005DCA70, GRID * GRID),
         (0x003FAF50, 1), (0x003FAF58, 1))
POSITION, REACH, DESTROY, UPDATE, PAINT, MODEL = 1, 5, 21, 23, 24, 39  # métodos de um objeto
KEY, COLOUR = 2, 10  # métodos do modelo
# Objetos, nós e código falsos, numa área sem uso da RAM.
OBJECT_STEP = 0x400  # entre os objetos falsos
CODE, OBJECTS, NODES, FAKE_SHAKE, HOOKS = 0x01FE0000, 0x01000000, 0x01400000, 0x01FD0000, 0x01FD0100
def reaches(ram, case, addresses):
    """O raio (bits do float) de cada objeto da grade e de cada jogador de um savestate, pelo método original dele."""
    machine = ee_interp.Machine(bytearray(ram))
    listed = {n for (table, _), members in case.lists.items() if table in (3, 4) for n in members} | {p[0] for p in case.players}
    out = []
    for number, address in enumerate(addresses, 1):
        if number in listed:
            entry = machine.word(address) + 8 * REACH
            machine.call(machine.word(entry + 4), address + struct.unpack_from("<h", ram, entry)[0], gp=GP)
        out.append(machine.f0 if number in listed else 0)
    return out


ANOTHER_STACK = 0x01FF0000


def bits(value):
    return struct.unpack("<I", struct.pack("<f", value))[0]


class Case:
    """Um caso em números. `objects`: [x, y, z, flags, raio, altura, chave, cor, alvo], com as posições em bits."""

    def __init__(self):
        self.frame, self.free, self.used, self.scene, self.excluded = 1, 600, 100, 0, 0
        self.pauses, self.reference, self.height = [0, 0, 0], [0, 0, 0], 0
        self.draw, self.capacity, self.filled, self.cost, self.mode = 1, 100000, 0, 1, 0
        self.volumes = []  # (24 floats em bits, 18 índices)
        self.objects, self.lists = [], {}  # lists: (lista, índice) -> números dos objetos
        self.players = []  # (objeto, vida, ocupado)
        self.pad_players, self.pads, self.rumble_on = [0, 1], [0, 1, 0, 0], 1
        self.pad_count, self.rumbles, self.camera_shake, self.shake = 2, [[1, 0, 0, 0]] * 4, 0, None

    def text(self, frames):
        wide = lambda v: (v & 0xFFFFFFFF, v >> 32)
        values = [self.frame, self.free, self.used, self.scene, *wide(self.excluded), *self.pauses, *self.reference,
                  self.height, self.draw, self.capacity, self.filled, self.cost, self.mode]
        for planes, corners in self.volumes:
            values += [*planes, *corners]
        values.append(len(self.objects))
        for x, y, z, flags, *rest in self.objects:
            values += [x, y, z, *wide(flags), *rest]
        values.append(len(self.lists))
        for (table, index), members in self.lists.items():
            values += [table, index, len(members), *members]
        values += [len(self.players), *(v for p in self.players for v in p), self.pad_count, *self.pad_players,
                   *self.pads, self.rumble_on, *(v for r in self.rumbles for v in r), self.camera_shake]
        values += [1, *self.shake] if self.shake else [0]
        return " ".join(map(str, [*values, frames]))


class Original:
    """O código do jogo sobre uma RAM, com os métodos dos objetos trocados por registros."""

    def __init__(self, ram, case, addresses, nodes):
        self.machine = ee_interp.Machine(ram)
        self.case, self.addresses, self.nodes = case, addresses, nodes  # nodes: objeto -> endereços dos nós dele
        self.ids = {a: i for i, a in enumerate(addresses, 1)}
        self.events = []
        word, put = self.machine.word, self.machine.set_word
        for address, value in ((FREE_HOOKS, HOOKS), (HOOKS + 8, CODE), (QUEUE_COUNT, word(QUEUE_COUNT) & ~0xFF),
                               (LATE_COUNT, 0), (CAPACITY, case.capacity), (CURSOR, word(BUFFER) + 8 * case.filled),
                               (FRAME, case.frame), (FREE_BLOCKS, case.free), (USED_BLOCKS, case.used)):
            put(address, value)
        ram[SCENE], ram[DRAW_ON], ram[LAYER] = case.scene & 0xFF, case.draw & 0xFF, 0
        for address, value in zip(PAUSES, case.pauses):
            put(address, value)
        self.machine.hooks[CODE] = lambda *_: self.events.append("free")
        self.slots = {}  # (método, this) -> objeto
        for number, address in enumerate(addresses, 1):
            for slot, handler in ((DESTROY, self.destroy), (UPDATE, self.update), (PAINT, self.paint)):
                entry = word(address) + 8 * slot
                function = word(entry + 4)
                self.slots[slot, address + self.half(entry)] = number
                assert self.machine.hooks.setdefault(function, handler) == handler, f"0x{function:08X}"

    def half(self, address):
        return struct.unpack_from("<h", self.machine.ram, address)[0]

    def unlink(self, number):
        word, put = self.machine.word, self.machine.set_word
        for node in self.nodes[number]:
            following, previous = word(node), word(node + 4)
            if previous:
                put(previous, following)
            if following:
                put(following + 4, previous)
            put(node, 0)
            put(node + 4, 0)

    def destroy(self, this, *_):
        number = self.slots[DESTROY, this]
        self.events.append(f"x{number}")
        self.unlink(number)

    def update(self, this, *_):
        number = self.slots[UPDATE, this]
        self.events.append(f"u{number}")
        target = self.case.objects[number - 1][8]
        if target:
            self.unlink(target)

    def paint(self, this, *_):
        self.events.append(f"d{self.slots[PAINT, this]}:{self.signed_byte(LAYER)}")
        self.machine.set_word(CURSOR, self.machine.word(CURSOR) + 8 * self.case.cost)

    def signed_byte(self, address):
        return ee_interp.signed(self.machine.ram[address], 8)

    def run(self, frames):
        lines = []
        for _ in range(frames):
            self.events = ["eventos"]
            self.machine.call(VISIBILITY, gp=GP)
            self.events.append("|")
            self.machine.call(RUN, gp=GP)
            self.events.append("|")
            self.machine.call(DRAW, gp=GP)
            self.machine.set_word(FRAME, self.machine.word(FRAME) + 1)
            lines += self.state()
        return lines + self.lists()

    def state(self):
        """O que aconteceu no quadro e como ficaram as globais, como em print_objects."""
        word, ram = self.machine.word, self.machine.ram
        signed = lambda a: ee_interp.signed(word(a), 32)
        lines = [" ".join(self.events)]
        count = ram[POSITION_COUNT]
        fields = [ram[VISIBLE], count, signed(FREE_BLOCKS), self.signed_byte(LAYER), signed(LATE_COUNT)]
        fields += [",".join(str(word(POSITIONS + 12 * i + 4 * j)) for j in range(3)) for i in range(count)]
        lines.append(" ".join(map(str, ["estado", *fields])))
        lines.append(" ".join(["fila", *(
            f"{ram[QUEUE_ORDER + i]}:{word(entry)},{self.ids[word(entry + 4)]},{self.signed_byte(entry + 8)}"
            for i, entry in ((i, QUEUE + 12 * i) for i in range(ram[QUEUE_COUNT])))]))
        fields, shake = ["tremor", str(word(CAMERA_SHAKE))], word(SHAKE)
        if shake:
            fields.append(f"{word(shake + 12)},{word(shake + 16)},{signed(shake + 20)}")
        fields += [f"{signed(r + 0x2C)},{word(r + 0x30)},{word(r + 0x34)}"
                   for r in range(RUMBLES, RUMBLES + 4 * 0x38, 0x38)]
        lines.append(" ".join(fields))
        return lines

    def lists(self):
        word, lines = self.machine.word, []
        for table, (heads, count) in enumerate(LISTS):
            for index in range(count):
                link, fields = heads + 4 * index, []
                while word(link):
                    node = word(link)
                    fields.append(f"{self.ids[word(node + 12)]}{'' if word(node + 4) == link else '!'}")
                    link = node
                if fields:
                    lines.append(" ".join([f"lista {table},{index}", *fields]))
        return lines


def random_case(seed):
    rng = random.Random(seed)
    case, crowd = Case(), seed % 4 == 0  # crowd: passa dos 250 da fila de desenho e dos 64 transparentes
    edges = seed % 4 == 1  # edges: planos alinhados aos eixos e objetos exatamente nos limites
    case.frame = rng.choice((0, 1, 59, 64, 127, 899, 3600, 0x10000000))
    case.free, case.used = rng.choice((600, 299, 10)), rng.choice((100, 401, 690))
    case.scene, case.excluded = int(rng.random() < 0.2), rng.choice((0, 1 << 8, 1 << 35))
    case.pauses = [int(rng.random() < 0.08) for _ in range(3)]
    centre = [rng.uniform(-9000, 9000), rng.uniform(-9000, 9000), rng.uniform(-50, 300)]
    if edges:
        case.free, case.used, case.scene, centre = 10, 690, 0, [float(round(v)) for v in centre]
    case.reference = [bits(v if edges else v + rng.uniform(-100, 100)) for v in centre]
    case.height = bits(centre[2])
    case.draw, case.cost = int(rng.random() < 0.95), rng.choice((0, 1, 7))
    case.filled = rng.choice((0, 0, 0, 96950))
    case.mode = rng.randrange(9)
    for margin in (500, 600) if edges else rng.sample((500, 900), 2):
        planes, corners = [], []
        for i in range(6):
            normal = [rng.uniform(-1, 1) for _ in range(3)]
            length = sum(v * v for v in normal) ** 0.5
            normal = [v / length for v in normal]
            reach = margin * rng.uniform(0.6, 1.6)
            if edges:
                normal, reach = [0.0, 0.0, 0.0], float(margin)
                normal[i % 3] = 1.0 if i < 3 else -1.0
            planes += [*map(bits, normal), bits(reach - sum(n * c for n, c in zip(normal, centre)))]
            corners += [int(v >= 0) for v in normal]
        case.volumes.append((planes, corners))
    count = 420 if crowd else rng.randrange(5, 120)
    cells = {}
    for number in range(1, count + 1):
        spread = 450 if crowd else 1500
        x, y = (centre[i] + rng.uniform(-spread, spread) for i in range(2))
        flags = sum(1 << bit for bit, chance in ((8, .05), (35, .05), (20, .3), (21, .05), (24, .3), (29, .1), (40, .5))
                    if rng.random() < chance)
        z, radius = centre[2] + rng.uniform(-200, 200), rng.randrange(256)
        if edges:
            x, y, z = centre[0] + rng.randrange(-400, 400), centre[1] + rng.randrange(-400, 400), centre[2]
            side = rng.choice((-1, 1))
            if rng.random() < 0.5:  # a caixa encosta num plano, por dentro ou por fora
                edge = rng.choice((500, 600)) + rng.choice((0, 0, -.5, .5))
                x = centre[0] + side * (edge + rng.choice((-1, 1)) * radius)
            elif rng.random() < 0.5:  # a 480 do ponto de referência, o limite do descarte
                x, y, flags = centre[0] + side * rng.choice((480, 480, 479.75, 480.25)), centre[1], flags | 1 << 24
        key = rng.choice((0, 1, 2, 0x00A00000, 0x80000000, rng.getrandbits(32)))
        colour = rng.choice((0, 0, 0x00FFFFFF, 0x01000000, 0x80FFFFFF))
        target = rng.randrange(1, count + 1) if rng.random() < 0.08 else 0
        case.objects.append([bits(x), bits(y), bits(z), flags, radius, rng.randrange(256), key, colour, target])
        cell = int((y + 15360) // 256) * GRID + int((x + 15360) // 256)
        grid = 4 if edges and flags >> 24 & 1 else rng.choice((3, 3, 4))
        places = [(grid, cell)] if crowd or rng.random() < 0.9 else []
        if rng.random() < 0.5:
            table = rng.choice((0, 0, 1, 2))
            places.append((table, rng.randrange(LISTS[table][1])))
        places += [(table, 0) for table in (5, 6) if rng.random() < 0.04]
        for place in places:
            cells.setdefault(place, []).append(number)
    case.lists = cells
    if edges:
        case.frame = discard_frame(case)
    case.players = [(rng.randrange(count + 1), bits(rng.choice((0.0, 50.0, -1.0))), rng.choice((0, 0, 1)))
                    for _ in range(rng.randrange(3))]
    case.rumbles = [[rng.randrange(2), rng.choice((0, 59, 60, 90)), bits(rng.random()), bits(rng.random())]
                    for _ in range(4)]
    case.rumble_on, case.pads = int(rng.random() < 0.8), [rng.randrange(4) for _ in range(4)]
    case.camera_shake = bits(rng.choice((0.0, 3.0)))
    if rng.random() < 0.7:
        attack, strength = rng.randrange(1, 5), rng.choice((2.0, 9.7, 31.3))
        case.shake = [rng.randrange(2), bits(rng.choice((0.05, 0.11, 2.0))), bits(strength), bits(strength / attack),
                      bits(strength / 3), 0, attack, attack + rng.randrange(3)]
    return case


def fake_original(elf, case):
    """Monta o caso sobre a RAM do ELF, com objetos falsos."""
    ram = bytearray(elf)
    put = lambda a, *values: struct.pack_into(f"<{len(values)}I", ram, a, *(v & 0xFFFFFFFF for v in values))
    table, model_table = CODE + 0x1000, CODE + 0x2000
    for slot in (POSITION, REACH, DESTROY, UPDATE, PAINT, MODEL):
        put(table + 8 * slot + 4, CODE + 0x10 * slot)
    for slot in (KEY, COLOUR):
        put(model_table + 8 * slot + 4, CODE + 0x400 + 0x10 * slot)
    addresses = [OBJECTS + OBJECT_STEP * i for i in range(len(case.objects))]
    for address, (x, y, z, flags, radius, height, key, colour, _) in zip(addresses, case.objects):
        put(address, table)
        ram[address + 0x10], ram[address + 0x11] = radius, height
        struct.pack_into("<Q", ram, address + 0x50, flags)
        put(address + 0x60, x, y, z)
        put(address + 0x70, key, colour, 0, 0, model_table)
    nodes, node = {i: [] for i in range(1, len(addresses) + 1)}, NODES
    for (kind, index), members in case.lists.items():
        link = LISTS[kind][0] + 4 * index
        for number in members:
            put(link, node)
            put(node, 0, link, 0, addresses[number - 1])
            nodes[number].append(node)
            link, node = node, node + 16
    struct.pack_into("<Q", ram, EXCLUDED, case.excluded)
    put(REFERENCE, *case.reference)
    put(HEIGHT, case.height)
    put(BUFFER, 0x01F00000)
    put(CAMERA, CODE + 0x3000)
    put(CODE + 0x3034, case.mode)
    for (planes, corners), (plane_base, corner_base) in zip(case.volumes, VOLUMES):
        put(plane_base, *planes)
        ram[corner_base:corner_base + 18] = bytes(corners)
    put(PLAYER_COUNT, len(case.players))
    for i, (actor, health, busy) in enumerate(case.players):
        put(PLAYERS + 0xB8 * i + 0x0C, health)
        put(PLAYERS + 0xB8 * i + 0x6C, addresses[actor - 1] if actor else 0, busy)
    put(PAD_COUNT, case.pad_count)
    put(PAD_PLAYERS, *case.pad_players)
    ram[PADS:PADS + 4] = bytes(case.pads)
    put(RUMBLE_ON, case.rumble_on)
    for i, (active, *rest) in enumerate(case.rumbles):
        put(RUMBLES + 0x38 * i + 4, active)
        put(RUMBLES + 0x38 * i + 0x2C, *rest)
    put(CAMERA_SHAKE, case.camera_shake)
    if case.shake:
        put(SHAKE, FAKE_SHAKE)
        put(FAKE_SHAKE, *case.shake)
    original = Original(ram, case, addresses, nodes)
    hooks, word = original.machine.hooks, original.machine.word
    hooks[CODE + 0x10 * POSITION] = lambda this, *_: this + 0x60
    hooks[CODE + 0x10 * REACH] = lambda this, *_: original.machine.fregs.__setitem__(0, word(this + 0x90))
    hooks[CODE + 0x10 * MODEL] = lambda this, *_: this + 0x80
    hooks[CODE + 0x400 + 0x10 * KEY] = lambda model, *_: word(model - 0x10)
    hooks[CODE + 0x400 + 0x10 * COLOUR] = lambda model, *_: word(model - 0x0C)
    return original


def saved_case(ram):
    """Descreve para o lado nativo os objetos de um savestate, lidos pelos métodos originais deles."""
    machine = ee_interp.Machine(bytearray(ram))
    word = machine.word
    signed = lambda a: ee_interp.signed(word(a), 32)
    words = lambda a, n: list(struct.unpack_from(f"<{n}I", ram, a))

    def method(address, slot):
        entry = word(address) + 8 * slot
        delta = struct.unpack_from("<h", ram, entry)[0]
        return machine.call(word(entry + 4), address + delta, gp=GP) & 0xFFFFFFFF

    case, numbers, addresses, nodes, in_grid = Case(), {}, [], {}, set()

    def number_of(address):
        if address not in numbers:
            addresses.append(address)
            numbers[address] = len(addresses)
            nodes[len(addresses)] = []
        return numbers[address]

    for table, (heads, count) in enumerate(LISTS):
        for index in range(count):
            link, members = heads + 4 * index, []
            while word(link):
                node = word(link)
                assert word(node + 4) == link and word(node + 12)
                members.append(number_of(word(node + 12)))
                nodes[members[-1]].append(node)
                if table in (3, 4):
                    in_grid.add(members[-1])
                link = node
            if members:
                case.lists[table, index] = members
    player_count = word(PLAYER_COUNT)
    actors = [word(PLAYERS + 0xB8 * i + 0x6C) for i in range(player_count)]
    case.players = [(number_of(a) if a else 0, word(PLAYERS + 0xB8 * i + 0x0C), signed(PLAYERS + 0xB8 * i + 0x70))
                    for i, a in enumerate(actors)]
    for number, address in enumerate(addresses, 1):
        flags = struct.unpack_from("<Q", ram, address + 0x50)[0]
        position = words(method(address, POSITION), 3) if number in in_grid or address in actors else [0, 0, 0]
        key = colour = 0
        if number in in_grid and not flags & 0x200000:
            model = method(address, MODEL)
            key, colour = method(model, KEY), method(model, COLOUR)
        case.objects.append([*position, flags, ram[address + 0x10], ram[address + 0x11], key, colour, 0])
    case.frame, case.free, case.used = signed(FRAME), signed(FREE_BLOCKS), signed(USED_BLOCKS)
    case.scene = ee_interp.signed(ram[SCENE], 8)
    case.excluded = struct.unpack_from("<Q", ram, EXCLUDED)[0]
    case.pauses = [signed(a) for a in PAUSES]
    case.reference, case.height = words(REFERENCE, 3), word(HEIGHT)
    case.draw, case.capacity = ee_interp.signed(ram[DRAW_ON], 8), signed(CAPACITY)
    case.mode = signed(word(CAMERA) + 0x34) if word(CAMERA) else 0
    case.volumes = [(words(planes, 24), list(ram[corners:corners + 18])) for planes, corners in VOLUMES]
    case.pad_count, case.pad_players = word(PAD_COUNT), words(PAD_PLAYERS, 2)
    case.pads, case.rumble_on = list(ram[PADS:PADS + 4]), signed(RUMBLE_ON)
    case.rumbles = [[word(r + 4), *words(r + 0x2C, 3)] for r in range(RUMBLES, RUMBLES + 4 * 0x38, 0x38)]
    case.camera_shake = word(CAMERA_SHAKE)
    if word(SHAKE):  # o tremor em andamento vai para fora do heap, que o port não tem
        case.shake = words(word(SHAKE), 8)
        struct.pack_into("<8I", ram, FAKE_SHAKE, *case.shake)
        struct.pack_into("<I", ram, SHAKE, FAKE_SHAKE)
    return case, addresses, nodes


def discard_frame(case):
    """Quadro em que a varredura de 16 células passa pelo primeiro objeto descartável."""
    cells = [cell for (table, cell), members in case.lists.items()
             if table == 4 and any(case.objects[n - 1][3] & 0x01000000 for n in members)]
    return (cells[0] - 1) // 16 if cells else 1


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class ObjectsTest(unittest.TestCase):
    maxDiff = 2000

    @classmethod
    def setUpClass(cls):
        cls.exe = build_port.build_tool("objects_tool")
        cls.elf = ee_interp.load_elf() if ee_interp.ELF.is_file() else None

    def native(self, command, text=""):
        result = subprocess.run([str(self.exe), command], input=text, capture_output=True, text=True,
                                encoding="utf-8", timeout=60)
        self.assertEqual(result.returncode, 0, result.stdout[-2000:] + result.stderr)
        return result.stdout.splitlines()

    def need_elf(self):
        if self.elf is None:
            self.skipTest("sem o executável do jogo em local-data/target")

    def test_selftest(self):
        self.assertNotIn("FALHOU", "\n".join(self.native("selftest")))

    def test_sort_matches_the_original_code(self):
        self.need_elf()
        compare, keys = 0x00181AC0, QUEUE
        for seed in range(40):
            rng = random.Random(seed)
            count = rng.choice((0, 1, 2, 6, 7, 8, 40, 41, 100, 250))
            kinds = rng.choice((1, 2, 5, 1000))
            values = [rng.randrange(kinds) for _ in range(count)]
            if seed % 5 == 0:
                values.sort(reverse=seed % 2 == 0)
            machine = ee_interp.Machine(bytearray(self.elf))
            for i, value in enumerate(values):
                machine.set_word(keys + 12 * i, value)
                machine.ram[QUEUE_ORDER + i] = i
            machine.call(QSORT, QUEUE_ORDER, count, 1, compare, gp=GP)
            want = list(machine.ram[QUEUE_ORDER:QUEUE_ORDER + count])
            got = [int(v) for v in " ".join(self.native("sort", " ".join(map(str, [count, *values])))).split()]
            self.assertEqual(got, want, f"semente {seed}")

    def test_tasks_match_the_original_code(self):
        self.need_elf()
        seen = set()
        for seed in range(24):
            case = random_case(seed)
            want = fake_original(self.elf, case).run(4)
            self.assertEqual(self.native("run", case.text(4)), want, f"semente {seed}")
            events = [line for line in want if line.startswith("eventos")]
            seen |= {event[0] for line in events for event in line.split()[1:]}
            seen |= {"fila cheia" for line in want if line.startswith("fila") and len(line.split()) == 251}
            # Só cabem 64 transparentes: os que sobram entram na fila e não são desenhados.
            for line, state, queue, _ in zip(*[iter(want[:16])] * 4):
                if state.split()[5] == "0" and len(queue.split()) - 1 > line.count(" d"):
                    seen.add("transparentes cheio")
        self.assertLessEqual({"u", "x", "d", "f", "fila cheia", "transparentes cheio"}, seen, "casos sem cobertura")

    def test_savestates(self):
        self.need_elf()
        if not SAVESTATES:
            self.skipTest("sem savestates em local-data/savestates")
        drawn = destroyed = 0
        for path in SAVESTATES:
            ram = p2s_reader.Savestate(path).ee_ram()
            case, addresses, nodes = saved_case(ram)
            for low_memory in (False, True):
                with self.subTest(path.name, low_memory=low_memory):
                    if low_memory:  # o jogo passa a descartar objetos, e o buffer de desenho acaba no meio
                        case.free, case.used, case.frame, case.pauses = 100, 600, discard_frame(case), [0, 0, 0]
                        case.scene, case.filled, case.cost = 1, case.capacity - 3010, 1
                    want = Original(bytearray(ram), case, addresses, nodes).run(3)
                    self.assertEqual(self.native("run", case.text(3)), want)
                    drawn += sum(line.count(" d") for line in want)
                    destroyed += sum(line.count(" x") for line in want)
        self.assertGreater(drawn, 0, "nenhum savestate desenhou objetos")
        self.assertGreater(destroyed, 0, "nenhum savestate descartou objetos")


if __name__ == "__main__":
    unittest.main()
