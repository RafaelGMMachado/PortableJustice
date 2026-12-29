"""Casos das partículas para test_port_game: emissores do cenário (FUN_001bd8e0), respingo da água e a tarefa
"updateParticles" (FUN_0018bf70). O formato é o de read_particles, em port/game/particles.cpp."""
import struct
import zlib

EMITTERS, EMITTER_STEP, EMITTER_SIZE = 0x006BC958, 0xA0, 0x58
SPLASH_EMITTERS = (0x006BF108, 0x006BF0B0)
TYPES_USED, TYPES, TYPE_SIZE, TYPE_COUNT = 0x00656C00, 0x00656C80, 0x40, 32
BLOCKS, PARTICLES, BLOCK_BYTES, BLOCK_COUNT, FREE = 0x00616AF8, 0x00616C00, 0x1000, 64, 0x003FAFA4
SPACES, SPACE_SIZE = [0x005ECC60, *(0x005F4558 + 0x1038 * i for i in range(16))], 0x1038
TRAILS, TRAIL_SIZE, TRAIL_COUNT = 0x00657480, 0x410, 64
CLOCK, CURRENT, SPACE, EMITTED, ONLY_VISIBLE = 0x003FAFA8, 0x003F7E9C, 0x003F7EA0, 0x003F7EA4, 0x003F7EA8
OWNER, KILL = 0x30, 0x14
SIDES = 0x00575180  # os quatro lados da vista (FUN_001623d8): direções e, em seguida, pontos
EMPTY = (0, 0, 1, 0x101)
SOURCE_SIZE = 0x40
# Onde os casos inventados põem os dados dos emissores e um emissor de outro sistema.
SOURCES, OTHER_EMITTER = 0x018D0000, 0x018E0000


def word(ram, address):
    return struct.unpack_from("<I", ram, address)[0]


def put_random_particles(ram, rng, records, centre, many):
    """`records`: endereços dos objetos do mapa que são emissores. `many`: emissão farta, para os blocos encherem."""
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    frame = struct.unpack_from("<i", ram, 0x003F736C)[0]

    def put_emitter(at):
        layer, step = rng.randrange(4), rng.randrange(4)
        put(at, "2I3iI", rng.randrange(3) * 16 + layer * 4 + step, 0xFFFFFFFF, 0,
            layer if rng.random() < 0.8 else rng.randrange(4), rng.choice((step, 40)), 0)
        put(at + 0x18, "2if3iI9f", 0x10, 0x10, rng.uniform(-0.2, 0.2), rng.randrange(1000), 0x1F0, 0x1F0, at,
            *(rng.uniform(-300, 300) for _ in range(9)))

    for at in (*(EMITTERS + EMITTER_STEP * i for i in range(16)), *SPLASH_EMITTERS, OTHER_EMITTER):
        put_emitter(at)
    # Vagas de tipo já ocupadas por outro sistema; às vezes não sobra nenhuma.
    taken = rng.choice((1, 1, 3, 18, 18, 30, 30, TYPE_COUNT))
    for i in range(TYPE_COUNT):
        put(TYPES_USED + 4 * i, "i", 1 if i < taken else -1)
        ram[TYPES + TYPE_SIZE * i:TYPES + TYPE_SIZE * (i + 1)] = ram[OTHER_EMITTER + 0x18:OTHER_EMITTER + EMITTER_SIZE]
    for i, space in enumerate(SPACES):
        for k in range(256):
            put(space + 16 * k, "4I", *EMPTY)
        used = i and rng.random() < 0.3
        put(space + 0x1000, "12f", *(rng.uniform(-2, 2) for _ in range(12)))
        put(space + 0x1030, "2i", 0x100 * rng.randrange(1, 99) + i - 1 if used else 0, rng.choice((-1, 0, 5, 0x1E, 0x1F)))
    current = rng.choice([0, 0, *(i for i, space in enumerate(SPACES) if i and word(ram, space + 0x1030))])
    put(CURRENT, "I", SPACES[current])
    put(SPACE, "I", SPACES[current] if current else 0)
    chain = rng.sample(range(BLOCK_COUNT), rng.choice((BLOCK_COUNT, BLOCK_COUNT, BLOCK_COUNT, 5, 5, 2, 2, 0)))
    for i in range(BLOCK_COUNT):
        put(BLOCKS + 4 * i, "I", 0)
    link = FREE
    for i in chain:
        put(link, "I", BLOCKS + 4 * i)
        link = BLOCKS + 4 * i
    put(link, "I", 0)
    put(CLOCK, "H", rng.choice((0, 700, 0x7FF0, 0x7FFE)))
    put(EMITTED, "i", rng.choice((0, 0, 400, 1200)))
    put(ONLY_VISIBLE, "i", rng.choice((0, 0, 1)))
    for i in range(TRAIL_COUNT):
        at = TRAILS + TRAIL_SIZE * i
        put(at + 0x400, "h", 0)
        if rng.random() < 0.1:
            age = rng.randrange(200)
            for k in range(128):
                put(at + 8 * k, "4h", 0, 0, 0, age - 128 + k)
            put(at + 0x400, "2h4Bh", i + 1, age, 2 * rng.randrange(64), 2 * rng.randrange(64), 0,
                rng.choice((0, 1, 2, 0x10, 0x12)), rng.choice((0, 5, 60)))
    sources = max(1, len(records) // 2)  # mais de um objeto por emissor, como nas fases
    small = lambda: rng.choice((0, 0, rng.randrange(-60, 60)))
    for i in range(sources):
        at = SOURCES + SOURCE_SIZE * i
        ram[at:at + SOURCE_SIZE] = bytes(SOURCE_SIZE)
        still = rng.random() < 0.2  # sem direção: 1/0 na normalização
        put(at + 0x11, "b", rng.choice((1, 2, 4, 6) if many else (-3, -1, 0, 1, 2)))
        put(at + 0x12, "8h3H2h2iB", small(), small(), small(), *(0 if still else small() for _ in range(3)),
            rng.choice((0, rng.randint(-32768, 32767))), rng.choice((0, rng.randint(-32768, 32767))),
            *(rng.choice((0, 25, 300)) for _ in range(3)), rng.choice((0, 35)), rng.choice((0, 6, 0x4000)),
            rng.choice((0, 0, 1, 3)), rng.randrange(1, 10), rng.randrange(4))
    for i, at in enumerate(records):
        put(at, "I", SOURCES + SOURCE_SIZE * rng.randrange(sources))
        put(at + 4, "I", rng.randrange(16) | rng.choice((0, 0x80000000)))
        put(at + 0x20, "i", frame + rng.choice((-1, 0, 1, 3)))
        put(at + 0x28, "3i", *(int(4 * (v + rng.randint(-300, 300))) if rng.random() < 0.8 else rng.randint(-20000, 20000)
                               for v in centre))
        put(at + 0x34, "I", rng.randrange(8) << 16)  # sem textura; as três inversões


class Particles:
    """O estado das partículas de uma RAM. `users`: [(número, endereço)] dos objetos do mapa que são emissores."""

    def __init__(self, ram, users):
        self.ram = ram
        fixed = [*(EMITTERS + EMITTER_STEP * i for i in range(16)), *SPLASH_EMITTERS]
        owners = [word(ram, TYPES + TYPE_SIZE * i + OWNER - 0x18) for i in self.used_types()]
        self.emitters = [*fixed, *sorted({a for a in owners if a and a not in fixed})]
        self.numbers = {a: i for i, a in enumerate(self.emitters)}
        self.sources = sorted({word(ram, at) for _, at in users})
        self.users = [(number, self.sources.index(word(ram, at))) for number, at in users]
        self.trails = [i for i in range(TRAIL_COUNT) if struct.unpack_from("<h", ram, TRAILS + TRAIL_SIZE * i + 0x400)[0]]
        self.done = set()  # o que aconteceu no original: note
        for at in self.emitters:
            assert not word(ram, at + KILL), "emissor com método de término"

    def used_types(self):
        return [i for i in range(TYPE_COUNT) if word(self.ram, TYPES_USED + 4 * i) != 0xFFFFFFFF]

    @staticmethod
    def block(address):
        return (address - BLOCKS) // 4 if address else -1

    def with_owner(self, at, size, owner):
        """(dono, dados com o ponteiro para ele zerado)."""
        data = bytearray(self.ram[at:at + size])
        data[owner:owner + 4] = bytes(4)
        return self.numbers.get(word(self.ram, at + owner), -1), data.hex()

    def groups(self):
        for i, space in enumerate(SPACES):
            data = self.ram[space:space + 0x1000]
            if data == EMPTY_SPACE:
                continue
            for k, values in enumerate(struct.iter_unpack("<4I", data)):
                if values != EMPTY:
                    yield i, k, self.block(values[0]), self.block(values[1]), *struct.unpack("<2i", struct.pack("<2I", *values[2:]))

    def text(self):
        ram = self.ram
        signed = lambda a: struct.unpack_from("<i", ram, a)[0]
        out = [struct.unpack_from("<H", ram, CLOCK)[0], signed(EMITTED), signed(ONLY_VISIBLE),
               *struct.unpack_from("<24i", ram, SIDES), len(self.emitters) - 18]
        for at in self.emitters:
            out += reversed(self.with_owner(at, EMITTER_SIZE, OWNER))
        for i in range(TYPE_COUNT):
            out.append(signed(TYPES_USED + 4 * i))
            if out[-1] != -1:
                out += reversed(self.with_owner(TYPES + TYPE_SIZE * i, TYPE_SIZE, OWNER - 0x18))
        out += [self.block(word(ram, FREE)), *(self.block(word(ram, BLOCKS + 4 * i)) for i in range(BLOCK_COUNT))]
        blocks = [bytes(ram[PARTICLES + BLOCK_BYTES * i:PARTICLES + BLOCK_BYTES * (i + 1)]) for i in range(BLOCK_COUNT)]
        filled = [i for i, data in enumerate(blocks) if any(data)]
        out += [len(filled), *(v for i in filled for v in (i, blocks[i].hex()))]
        groups = list(self.groups())
        assert all(head >= 0 for _, _, head, *_ in groups), "grupo vazio fora do estado inicial"
        out += [len(groups), *(v for group in groups for v in group)]
        for space in SPACES[1:]:
            out += [signed(space + 0x1030), signed(space + 0x1034), ram[space + 0x1000:space + 0x1030].hex()]
        out.append(SPACES.index(word(ram, CURRENT)))
        assert word(ram, SPACE) in (0, word(ram, CURRENT))
        out += [len(self.trails), *(v for i in self.trails for v in (i, ram[TRAILS + TRAIL_SIZE * i:][:TRAIL_SIZE].hex()))]
        out += [len(self.sources), *(ram[at:at + SOURCE_SIZE].hex() for at in self.sources)]
        return [*out, len(self.users), *(v for user in self.users for v in user)]

    def state(self):
        """Como print_particles."""
        ram, signed = self.ram, lambda a: struct.unpack_from("<i", self.ram, a)[0]
        join = lambda pair: f"{pair[0]}:{pair[1]}"
        types = []
        for i in range(TYPE_COUNT):
            used = signed(TYPES_USED + 4 * i)
            types.append(f"{used}" if used == -1 else
                         f"{used}:{join(self.with_owner(TYPES + TYPE_SIZE * i, TYPE_SIZE, OWNER - 0x18))}")
        crc = zlib.crc32(memoryview(ram)[PARTICLES:PARTICLES + BLOCK_BYTES * BLOCK_COUNT])
        rows = [["particulas", struct.unpack_from("<H", ram, CLOCK)[0], signed(EMITTED), f"{crc:08x}"],
                ["vista", *(",".join(map(str, struct.unpack_from("<3I", ram, SIDES + 12 * i))) for i in range(8))],
                ["emissores", *(join(self.with_owner(at, EMITTER_SIZE, OWNER)) for at in self.emitters)],
                ["tipos", *types],
                ["blocos", self.block(word(ram, FREE)), *(self.block(word(ram, BLOCKS + 4 * i)) for i in range(BLOCK_COUNT))],
                ["grupos", *(",".join(map(str, group)) for group in self.groups())],
                ["espacos", *(f"{signed(space + 0x1030)},{signed(space + 0x1034)}" for space in SPACES[1:])],
                ["rastros", *(",".join(map(str, (*struct.unpack_from("<2h", ram, at), ram[at + 4], ram[at + 5])))
                              for at in (TRAILS + TRAIL_SIZE * i + 0x400 for i in self.trails))],
                ["fontes", *(ram[at:at + SOURCE_SIZE].hex() for at in self.sources)]]
        return [" ".join(map(str, row)) for row in rows]

    def snapshot(self):
        ram = self.ram
        return ([struct.unpack_from("<i", ram, at + 8)[0] for at in self.emitters], len(self.used_types()),
                {row[2] for row in self.groups()}, word(ram, FREE), struct.unpack_from("<H", ram, CLOCK)[0],
                [word(ram, space + 0x1030) for space in SPACES[1:]])

    def note(self, before):
        """Junta a `done` o que aconteceu desde `before` (snapshot)."""
        now = self.snapshot()
        for number, (old, new) in enumerate(zip(before[0], now[0])):
            if new > old:
                self.done.add("mapa" if number < 16 else "respingo")
            if new < old:
                self.done.add("morreu")
        happened = {"tipo novo": now[1] > before[1], "tipo livre": now[1] < before[1], "sem blocos": before[3] and not now[3],
                    "bloco devolvido": before[2] - now[2], "relógio deu a volta": now[4] < before[4],
                    "espaço fechado": any(a and not b for a, b in zip(before[5], now[5]))}
        self.done |= {name for name, yes in happened.items() if yes}


EMPTY_SPACE = struct.pack("<4I", *EMPTY) * 256
