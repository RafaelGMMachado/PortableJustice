"""Objetos do cenário com modelo próprio (flag 0x800, FUN_001b9ac8) para test_port_game: casos inventados, o que
read_models lê (port/game/models.cpp), as fronteiras no original e o que elas cobriram.

Nenhum dos savestates locais tem um objeto destes: tudo aqui só é comparado em casos inventados.
"""
import struct

import ee_interp
import port_poses

OBJECT, VBLANK, CURSOR = 0x3C, 0x003F7370, 0x003FAA68
POOLS, POOL_SIZE, POOL_COUNT = 0x006BF160, 0x30, 64
LUMP_COUNT, LUMPS, LUMP_SIZE = 0x003F7B28, 0x005ADA50, 0x28
OLDEST, NEWEST, TEMPORARY, EMPTY_POSE, BUFFER_SIZE = 0x003FA910, 0x003FA90C, 0x004BF300, 0x004BECC0, 0x620
# Luz corrente: a da fase, as duas direções, o bloco de cores e as palavras na ordem de read_lights.
SCENE_LIGHT, DIRECTIONS, COLOURS, COLOUR_BYTES = 0x00576068, (0x005760D8, 0x005760E8), 0x003FADB8, 0x24
LIGHT_WORDS = (0x003F7AF8, 0x003F7AFC, 0x003F7B04, 0x003F7B08, 0x003F7B0C, 0x003F7B14)
SHADE, PICKED = 0x003F7B00, 0x0057DF88
# Onde os casos inventados põem cada coisa.
MASK_BITS, RESOURCES, RESOURCE_SIZE, TABLES, NAMES = 0x01920000, 0x01A00000, 0x800, 0x01950000, 0x01960000
NAMES_END = RESOURCES + RESOURCE_SIZE * 256
DEFS, DEF_SIZE, BUFFERS = 0x01970000, 0xB0, 0x01990000
LOAD, POSE, DRAW, NEAR_LIGHTS, GROUND = 0x00176EC0, 0x00105950, 0x001B9AC8, 0x001736A8, 0x001BD1C0
ANIMATE, PLAY, TO_DOUBLE = 0x001072F8, 0x001A3750, 0x00345A88
# Sons das animações: o que já soou por grupo, o limite, o ajuste das notas e a tabela delas.
SOUNDED, SOUNDED_BYTES, SOUND_TABLES = 0x004BF920, 600, ((0x006978A0, 0x68), (0x00697908, 256), (0x004BFB78, 520))
CALLBACK, SOUND_LIST, KEY_LIST = 0x003FA914, 0x300, 0x100
# E nos mesmos dados: as chaves compactadas, o repouso e o pai de cada osso.
STREAM, BASE, PARENTS, POINTERS = 0x400, 0x340, 0x50, (8, 0xC, 0x10, 0x34, 0x38)


def word(ram, address):
    return struct.unpack_from("<I", ram, address)[0]


def signed_word(ram, address):
    return struct.unpack_from("<i", ram, address)[0]


def text_at(ram, address):
    return bytes(ram[address:ram.index(0, address)]).decode("latin-1")


def is_model(flags):
    return flags & 0x880 == 0x800


def put_random_models(ram, rng, objects_at, nodes_at, count, centre, map_at, lights_at, many):
    """Definições, pacotes, animações, luzes por perto e a sombra do chão. `many`: quase todos os objetos secos são
    destes, à vista e numa folha só. `lights_at`: área livre para as luzes novas."""
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    record = lambda i: objects_at + OBJECT * i
    flags = lambda i: word(ram, record(i) + 0x24)
    if many:
        dry = [i for i in range(count) if not flags(i) & 0x80][:14]
        for i in dry:
            put(record(i) + 0x24, "I", flags(i) & ~0xC880 | 0x800)
            put(record(i) + 8, "6f", *(v - 3000 for v in centre), *(v + 3000 for v in centre))
        put(nodes_at, f"{1 + len(dry)}h", len(dry), *dry)
    models = [i for i in range(count) if is_model(flags(i))]

    # Recursos: (nome, tipo). Os dados têm só o que o desenho lê.
    resources, texts = [], []

    def add_resource(name, kind):
        at = RESOURCES + RESOURCE_SIZE * len(resources)
        ram[at:at + RESOURCE_SIZE] = bytes(RESOURCE_SIZE)
        put(at, f"{len(name)}s", name.encode())
        data = at + 0x100
        if kind == "vif":
            frames, sides = rng.randrange(0, 6), rng.randrange(1, 4)
            put(data + 0x48, "Hb", rng.getrandbits(16), frames)
            put(data + 0x50, "Q", rng.getrandbits(64))
            put(data + 0x64, "b", sides)
            table, value = [], 0x500000 + 0x1000 * len(resources)
            for _ in range(sides * (frames + 1)):
                table.append(value)
                value += 16 * rng.choice((0, 3, 40))
            put(data + 0x68, f"{len(table)}i", *table)
        else:
            frames = rng.choice((1, 2, 3, 5, 60, 900, rng.randrange(1, 3000)))
            bones = rng.choice((1, 2, 9, 24))
            put(data, "5I", bones, frames, data + STREAM, data + BASE, data + PARENTS)
            for at_, block in ((PARENTS, port_poses.random_parents(rng, bones)), (BASE, port_poses.random_base(rng, bones)),
                               (STREAM, port_poses.random_stream(rng, bones, frames, 0x300))):
                ram[data + at_:data + at_ + len(block)] = block
            for i in range(4):
                put(data + 0x14 + 8 * i, "fh2B", rng.randrange(-1, min(frames, 8) + 2) / 60, rng.choice((0, 1, 2, 64)), rng.randrange(2), 0)
            put(data + 0x34, "2I", data + SOUND_LIST, data + KEY_LIST if rng.random() < 0.8 else 0)
            put(data + 0x3C, "B", rng.choice((0, 0, 1, 2, 90)))
            put(data + 0x48, "q", rng.choice((0, 0, 0, 0, 1 << 33)))
            for i in range(8):
                put(data + SOUND_LIST + 8 * i, "2I", i, rng.choice((0, *[rng.randrange(1, 1 << 24)] * 5)))
            when = 0
            for i in range(12):  # em ordem, com empates; o último nunca chega
                put(data + KEY_LIST + 28 * i, "i2h8b", when if i < 11 else 1 << 23, rng.choice((-2, -1, *range(8))), 0,
                    rng.choice((0, 0, 1, 1, 6, 7)), 0, rng.randrange(-70, 70), rng.choice((0, 0, 5)),
                    rng.randrange(-70, 70), rng.choice((0, 0, 3)), rng.choice((0, 0, 9)), rng.randrange(16))
                when += rng.choice((0, 0, 1, 1, 2, frames // 6))
        resources.append(at)
        return data

    def add_text(name):
        at = NAMES + 0x40 * len(texts)
        ram[at:at + 0x40] = name.encode().ljust(0x40, b"\0")
        texts.append(at)
        return at

    tables, lumps = 0, []

    def add_table(entries):
        """A tabela de um pacote, em ordem alfabética, como a busca exige."""
        nonlocal tables
        at = TABLES + 0x100 * tables
        tables += 1
        ram[at:at + 0x100] = bytes(0x100)
        put(at, "H", len(entries))
        for i, (name, data) in enumerate(sorted(entries.items())):
            put(at + 4 + 12 * i, "2I", add_text(name), data)
        return at

    # Pacotes: os que já estão na memória e os que só o disco tem.
    disk, animations = {}, []
    defs = rng.randrange(1, 6) if not many else rng.randrange(3, 8)
    for number in range(defs):
        at = DEFS + DEF_SIZE * number
        ram[at:at + DEF_SIZE] = bytes(DEF_SIZE)
        base = f"peca{number}"
        put(at, "16s", f"casa{number}".encode())
        put(at + 0x50, "20s", (base + rng.choice(("", "_2", "_b_c"))).encode())
        files = {base + ".vif": add_resource(base + ".vif", "vif")}
        if rng.random() < 0.8:
            files[base + ".tex"] = add_resource(base + ".tex", "tex")
        if rng.random() < 0.8:
            files[base + ".anm"] = add_resource(base + ".anm", "anm")
            animations.append(files[base + ".anm"])
        put(at + 0xAC, "i", rng.choice((0, 1, 1, 1, 2, 4, 5, 8, 9, 12, rng.randrange(16))))
        where = rng.choice(("pronto", "memoria", "memoria", "disco", "arquivos"))
        lump = f"casa{number}.lmp"
        if where == "pronto":
            put(at + 0xA0, "3I", *(files.get(base + kind, 0) for kind in (".vif", ".tex", ".anm")))
        elif where == "arquivos":  # um pacote por arquivo, com o mesmo nome
            lumps += [(lump, 1, data - 0x100) for data in files.values()]
        else:
            for i in range(rng.randrange(5)):
                files[rng.choice(("a", "peca", "z")) + f"{i}x.vif"] = add_resource("outro", "anm")
            if where == "disco":
                disk[lump] = add_table(files)
            else:
                lumps.append((lump, 0, add_table(files)))
    lumps += [(f"outro{i}.lmp", 0, add_table({})) for i in range(rng.randrange(3))]
    rng.shuffle(lumps)
    put(LUMP_COUNT, "i", len(lumps))
    for i, (name, kind, content) in enumerate(lumps):
        put(LUMPS + LUMP_SIZE * i, "16s2I", name.encode(), content, kind)

    # Buffers de pose, na ordem da fila, e as animações em andamento.
    buffers = [BUFFERS + BUFFER_SIZE * i for i in range(rng.randrange(1, 5))]
    vblank = signed_word(ram, VBLANK)
    for i, at in enumerate(buffers):
        ram[at:at + BUFFER_SIZE] = bytes(BUFFER_SIZE)
        put(at + 8, "h", rng.randrange(1, 60))
        put(at + 0x610, "3Ii", 0, buffers[i - 1] if i else 0, buffers[i + 1] if i + 1 < len(buffers) else 0,
            vblank - rng.randrange(20))
    put(OLDEST, "I", buffers[0])
    put(NEWEST, "I", buffers[-1])
    put(TEMPORARY + 8, "h", rng.randrange(1, 60))
    put(TEMPORARY + 0x610, "I", 0)
    put(EMPTY_POSE + 8, "h", rng.randrange(60))
    ram[POOLS:POOLS + POOL_SIZE * POOL_COUNT] = bytes(POOL_SIZE * POOL_COUNT)
    running = rng.choice((0, 0, 1, 3, 62, POOL_COUNT))
    other = add_resource("de.outro", "anm")  # nunca é a animação procurada
    for i in range(POOL_COUNT):
        at = POOLS + POOL_SIZE * i
        put(at + 4, "2b", int(i < running), 1)
        if i < running:
            put(at + 8, "I", rng.choice(animations) if animations and running < 60 and rng.random() < 0.5 else other)
            frames = word(ram, word(ram, at + 8) + 4)
            weight = lambda: rng.choice((1.0, 1.0, 1.0, rng.uniform(-0.2, 1.5)))
            put(at + 0x10, "5f2h", weight(), rng.uniform(-0.3, 0.3), weight(), rng.uniform(-0.3, 0.3),
                rng.choice((-1.5, 0.0, float(rng.randrange(frames)), frames - 0.5)),
                rng.choice((1, 1, 1, 3, 4, 0, 0x41, 0x200, 0x2001)), rng.randrange(9))
    # O que ficou de um uso anterior: buffers e estados das chaves com dono.
    for at, i in zip((*buffers, TEMPORARY), rng.sample(range(POOL_COUNT), len(buffers) + 1)):
        if rng.random() < 0.6:
            put(at + 0x610, "I", POOLS + POOL_SIZE * i)
            put(POOLS + POOL_SIZE * i, "I", at)
    states = [port_poses.STATES + 0x1000 * i for i in range(rng.randrange(2, 7))]
    for at, i in zip(states, rng.sample(range(POOL_COUNT), len(states))):
        ram[at:at + port_poses.STATE_SIZE] = bytes(port_poses.STATE_SIZE)
        put(at + 8, "i", 1000000)
        if rng.random() < 0.6:
            put(at + 0x14, "I", POOLS + POOL_SIZE * i + 8)
            put(POOLS + POOL_SIZE * i + 0xC, "I", at)
    port_poses.link(ram, port_poses.FIRST_STATE, port_poses.LAST_STATE, states, 0xC, 0x10)

    near = lambda k, reach: max(-11000.0, min(11000.0, centre[k] + rng.uniform(-reach, reach)))
    for i in models:
        def_at = DEFS + DEF_SIZE * rng.randrange(defs)
        animation = word(ram, def_at + 0xA8)
        same = [p for p in range(POOL_COUNT) if animation and ram[POOLS + POOL_SIZE * p + 4]
                and word(ram, POOLS + POOL_SIZE * p + 8) == animation]
        put(record(i), "2I", def_at, POOLS + POOL_SIZE * rng.choice(same) if same and rng.random() < 0.5 else 0)
        put(record(i) + 0x28, "3i", *(int(4 * near(k, 500)) for k in range(3)))

    # Luzes de outros sistemas perto dos modelos, na lista da célula em que caem.
    for number in range(rng.randrange(3, 20) if models else 0):
        light = lights_at + 0x40 * number
        x, y, z = (v / 4 for v in struct.unpack_from("<3i", ram, record(rng.choice(models)) + 0x28))
        if rng.random() < 0.85:  # senão, bem no ponto do modelo
            x, y, z = (v + rng.uniform(-150, 150) for v in (x, y, z))
        radius = rng.choice((60.0, 200.0, 290.0))
        ram[light:light + 0x3C] = bytes(0x3C)
        put(light + 8, "2b8h2x", rng.choice((0, 0, 0, 1)), 0, *(rng.randrange(-20, 256) for _ in range(8)))
        put(light + 0x1C, "5f", radius, ee_float(rng.choice((1, 1, 3)) / radius ** 2), radius, ee_float(1 / radius ** 2), rng.random())
        put(light + 0x30, "3f", x, y, z)
        head = 0x005760F8 + 4 * (90 * (int(y) + 0x2D00 >> 8) + (int(x) + 0x2D00 >> 8))
        first = word(ram, head)
        put(light, "2I", first, head)
        put(head, "I", light)
        if first:
            put(first + 4, "I", light)

    for i in range(SOUNDED_BYTES // 2):
        put(SOUNDED + 2 * i, "2B", vblank + rng.randrange(-1, 3) & 0xFF, rng.randrange(6))
    for (at, size), form, values in zip(SOUND_TABLES, "bhf", ((2, 3, 4, 10), range(-90, 20), None)):
        for k in range(at, at + size, struct.calcsize(form)):
            put(k, form, rng.choice(values) if values else rng.random() * 2)
    put(CALLBACK, "I", 0)
    still = rng.random() < 0.1  # sem direção
    put(SCENE_LIGHT, "9f16B", *(0.0 if still else rng.uniform(-1, 1) for _ in range(9)), *(rng.randrange(256) for _ in range(16)))
    for at in DIRECTIONS:
        put(at, "3f", *(rng.uniform(-1, 1) for _ in range(3)))
    put(COLOURS, "12h3f", *(rng.randrange(256) for _ in range(12)), *(rng.choice((1.0, rng.random())) for _ in range(3)))
    for at, choices in zip(LIGHT_WORDS, ((1, 1, 1, 0), (0, 0, 1), (0, 0, 0, 1, 10), (0, 1), (0, 0, 0, 1), (0, 0, 1))):
        put(at, "i", rng.choice(choices))
    put(SHADE, "f", rng.random())
    known = [lights_at + 0x40 * i for i in range(2)] if models else [0, 0]
    put(PICKED, "2I", *rng.choice(((0, 0), (known[0], 0), tuple(known))))
    # Sombra do chão: em volta do centro, para uma parte dos modelos cair fora dela; às vezes nenhuma.
    width, height = 16 * rng.randrange(1, 6), 16 * rng.randrange(1, 6)
    corner = [int(centre[k] // 12) - rng.randrange(8, 48) for k in range(2)]
    ram[MASK_BITS:MASK_BITS + width * height // 8] = rng.randbytes(width * height // 8)
    put(map_at + 0x3C, "4iI", *corner, width, height, MASK_BITS if rng.random() < 0.9 else 0)
    return disk


def ee_float(value):
    """O valor cortado para 32 bits, como o console o guardaria."""
    return struct.unpack("<f", struct.pack("<I", ee_interp.bits_of(value)))[0]


class Models:
    """Os modelos do mapa que está numa RAM. `users`: [(número, endereço)] dos objetos; `disk`: nome do pacote ->
    tabela, o que FUN_00176ec0 devolve; None = savestate, que não pode ter nenhum destes objetos."""

    def __init__(self, ram, map_at, users, disk):
        assert disk is not None or not users, "savestate com objeto 0x800: falta ler os recursos dele"
        self.ram, self.map, self.users, self.disk = ram, map_at, users, disk or {}
        self.invented = disk is not None
        self.defs = sorted({word(ram, at) for _, at in users})
        self.resources = []
        if self.invented:  # em sequência
            at = RESOURCES
            while ram[at] and at < NAMES_END:
                self.resources.append(at)
                at += RESOURCE_SIZE
        # As animações: as que têm a lista de sons no lugar em que os casos a põem.
        self.animated = [i for i, at in enumerate(self.resources) if word(ram, at + 0x134) == at + 0x100 + SOUND_LIST]
        self.buffers = []
        at = word(ram, OLDEST)
        while at:
            self.buffers.append(at)
            at = word(ram, at + 0x618)
        self.poses = {at: i for i, at in enumerate([*self.buffers, TEMPORARY, EMPTY_POSE])}
        self.states = port_poses.States(ram, lambda at: self.pool_number(at - 8)) if self.invented else None
        self.ran, self.played = set(), 0

    @staticmethod
    def pool(number):
        return POOLS + POOL_SIZE * number

    @staticmethod
    def pool_number(address):
        return (address - POOLS) // POOL_SIZE if address else -1

    def resource(self, address):
        number = (address - RESOURCES) // RESOURCE_SIZE
        return number if address and 0 <= number < len(self.resources) else -1

    def lump_text(self, name, flags, content):
        if flags & 1:
            return [name, 1, self.resource(content)]
        entries = [struct.unpack_from("<2I", self.ram, content + 4 + 12 * i) for i in range(word(self.ram, content) & 0xFFFF)]
        return [name, 0, len(entries), *(v for at, data in entries for v in (text_at(self.ram, at), self.resource(data)))]

    def light_text(self, numbers):
        """A luz corrente, no fim do que read_lights lê."""
        ram = self.ram
        out = [ram[SCENE_LIGHT:SCENE_LIGHT + 0x34].hex(), *(v for at in DIRECTIONS for v in struct.unpack_from("<3i", ram, at)),
               ram[COLOURS:COLOURS + COLOUR_BYTES].hex(), *(signed_word(ram, at) for at in LIGHT_WORDS), signed_word(ram, SHADE)]
        return out + [numbers[at] if at else -1 for at in struct.unpack_from("<2I", ram, PICKED)]

    def text(self):
        """O que read_models lê."""
        ram, out = self.ram, []
        x, y, width, height, bits = struct.unpack_from("<4iI", ram, self.map + 0x3C)
        size = (width >> 4) * (height + 15 >> 4) * 32 if bits else 0
        out += [x, y, width, height, size, *([ram[bits:bits + size].hex()] if size else [])]
        out += [len(self.resources), *(v for at in self.resources
                                       for v in (text_at(ram, at), self.resource_bytes(at).hex()))]
        out += [len(self.animated), *self.animated, ram[SOUNDED:SOUNDED + SOUNDED_BYTES].hex()]
        out += [ram[at:at + size].hex() for at, size in SOUND_TABLES]
        assert not word(ram, CALLBACK), "há quem receba os eventos sem som"
        # Nos savestates os pacotes não são consultados.
        lumps = [LUMPS + LUMP_SIZE * i for i in range(word(ram, LUMP_COUNT))] if self.invented else []
        out += [len(lumps), *(v for at in lumps for v in self.lump_text(text_at(ram, at), word(ram, at + 0x14), word(ram, at + 0x10)))]
        out += [len(self.disk), *(v for name, at in self.disk.items() for v in self.lump_text(name, 0, at))]
        out.append(len(self.defs))
        for at in self.defs:
            out += [ram[at:at + 0xA0].hex(), *(self.resource(word(ram, at + k)) for k in (0xA0, 0xA4, 0xA8)), signed_word(ram, at + 0xAC)]
        out.append(len(self.buffers))
        for at in self.poses:
            out += [struct.unpack_from("<h", ram, at + 8)[0], signed_word(ram, at + 0x61C), self.buffer_owner(at),
                    ram[at:at + 8].hex(), ram[at + 0xA:at + 0x610].hex()]
        for i in range(POOL_COUNT):
            out += self.pool_parts(i)[:3]
        out += self.states.text(lambda _: -1) if self.states else [0]
        out.append(len(self.users))
        for number, at in self.users:
            out += [number, self.defs.index(word(ram, at)), self.pool_number(word(ram, at + 4))]
        return out

    def resource_bytes(self, at):
        """Os dados; nas animações, com posições no lugar dos ponteiros."""
        data = self.ram[at + 0x100:at + RESOURCE_SIZE]
        if word(self.ram, at + 0x134) == at + 0x100 + SOUND_LIST:
            for k in POINTERS:
                pointer = word(data, k)
                struct.pack_into("<I", data, k, pointer - at - 0x100 if pointer else 0)
        return data

    def buffer_owner(self, at):
        """A animação dona do buffer; -2, de outro sistema."""
        owner = word(self.ram, at + 0x610)
        return -1 if not owner else self.pool_number(owner) if POOLS <= owner < POOLS + POOL_SIZE * POOL_COUNT else -2

    def pool_parts(self, number):
        """(bytes sem os ponteiros, pose, animação, tem chaves)."""
        at = self.pool(number)
        data = bytearray(self.ram[at:at + POOL_SIZE])
        pose, animation, key = (word(self.ram, at + k) for k in (0, 8, 0xC))
        for k in (0, 8, 0xC):
            data[k:k + 4] = bytes(4)
        assert self.invented or not (pose or animation or key), "savestate com animação de modelo em uso"
        return data.hex(), self.poses.get(pose, -1), self.resource(animation), int(key != 0)

    def state(self):
        """Como a linha "luz" de print_lights e print_models."""
        ram = self.ram
        directions = (",".join(map(str, struct.unpack_from("<3I", ram, at)))
                      for at in (*DIRECTIONS, SCENE_LIGHT + 0xC, SCENE_LIGHT + 0x18))
        light = " ".join(map(str, ["luz", *(signed_word(ram, at) for at in LIGHT_WORDS), word(ram, SHADE),
                                   ram[COLOURS:COLOURS + COLOUR_BYTES].hex(), *directions]))
        rows = [["modelos", *(",".join(map(str, (*(self.resource(word(ram, at + k)) for k in (0xA0, 0xA4, 0xA8)),
                                                 signed_word(ram, at + 0xAC)))) for at in self.defs)]]
        rows.append(["sons", ram[SOUNDED:SOUNDED + SOUNDED_BYTES].hex(), *(
            "".join(str(ram[self.resources[i] + 0x100 + 0x14 + 8 * k + 6]) for k in range(4)) for i in self.animated)])
        pools = []
        for i in range(POOL_COUNT):
            data, pose, animation, key = self.pool_parts(i)
            pools.append(f"{pose},{animation},{key},{data}")
        rows.append(["animacoes", *pools])
        rows.append([self.states.line() if self.states else "chaves -1"])
        buffer = lambda k: ",".join(map(str, (self.poses[k], signed_word(ram, k + 0x61C), self.buffer_owner(k), struct.unpack_from(
            "<h", ram, k + 8)[0], port_poses.pose_hash(bytes(ram[k:k + 0x610])))))
        queue, previous, at = [], 0, word(ram, OLDEST)
        while at:
            queue.append(buffer(at) + ("" if word(ram, at + 0x614) == previous else "!"))
            previous, at = at, word(ram, at + 0x618)
        rows.append(["poses", self.poses.get(word(ram, NEWEST), -1), buffer(TEMPORARY), *queue])
        return light, [" ".join(map(str, row)) for row in rows]

    def objects(self, data, objects_at):
        """Os objetos com o número da animação no lugar do ponteiro."""
        for number, at in self.users:
            struct.pack_into("<i", data, at + 4 - objects_at, self.pool_number(word(self.ram, at + 4)))
        return data

    def hook(self, machine, note):
        """As fronteiras de models.cpp no original."""
        ram, hooks = self.ram, machine.hooks

        def load(name, *_):
            name = text_at(ram, name)
            note(f"pacote:{name}")
            self.ran.add("pacote do disco" if name in self.disk else "pacote que não existe")
            return self.disk.get(name, 0)

        hooks[LOAD] = load

        def play(sound, at, *_):
            memory, where = (machine.pad, at - ee_interp.SCRATCHPAD) if at >= ee_interp.SCRATCHPAD else (ram, at)
            self.played += 1
            note(f"som{sound}," + ",".join(map(str, (*struct.unpack_from("<3I", memory, where), *machine.fregs[12:15]))))

        hooks[PLAY], hooks[TO_DOUBLE] = play, lambda *_: 0

        # Estas rodam o código original e anotam o que ele fez: sem isto, um ramo que nunca roda passaria calado.
        def through(address, watch):
            def run(*arguments):
                registers, floats = machine.registers, machine.fregs
                del hooks[address]
                try:
                    result, mark = watch(arguments, lambda: machine.call(
                        address, *arguments, gp=registers[28] & 0xFFFFFFFF, stack=registers[29] & 0xFFFFFFFF,
                        floats=floats[12:20]))
                finally:
                    hooks[address] = run
                self.ran |= mark
                floats[0] = machine.f0
                return result
            hooks[address] = run

        def draw(arguments, call):
            obj = arguments[1]
            def_at, had_pool = word(ram, obj), word(ram, obj + 4)
            loaded, before = word(ram, def_at + 0xA0), sum(ram[self.pool(i) + 4] for i in range(POOL_COUNT))
            suffix = not loaded and "_" in text_at(ram, def_at + 0x50)
            result = call()
            pool, flags = word(ram, obj + 4), word(ram, def_at + 0xAC)
            assert word(ram, def_at + 0xA0), "modelo que não existe"
            mark = {"sem animação" if not word(ram, def_at + 0xA8) else "sem vaga" if not pool else
                    "já tinha" if had_pool else "abriu" if sum(ram[self.pool(i) + 4] for i in range(POOL_COUNT)) > before
                    else "dividiu"}
            if not loaded:
                mark.add("procurou")
            if suffix:
                mark.add("sufixo")
            if not word(ram, def_at + 0xA4):
                mark.add("sem material")
            mark.add("reto" if word(ram, obj + 0x24) & 1 else "espelhado" if word(ram, obj + 0x24) & 0x40 else "girado")
            mark.add("luz fixa" if flags & 4 else "luz")
            mark.add(next((name for bit, name in ((1, "luzes perto"), (2, "ambiente"), (8, "cor própria")) if flags & bit),
                          "luz da fase"))
            return result, mark

        def near(arguments, call):
            packet = word(ram, arguments[0]) if arguments[0] < len(ram) else None
            picked, off = word(ram, LIGHT_WORDS[5]), word(ram, LIGHT_WORDS[4])
            result = call()
            if packet is None:  # o pacote em montagem está na pilha do scratchpad
                packet = struct.unpack_from("<I", machine.pad, arguments[0] - ee_interp.SCRATCHPAD)[0] - 0x64
            lights = sum(any(ram[packet + 0x3C + 8 * i:packet + 0x42 + 8 * i]) for i in range(2))
            mark = {f"{lights} luzes"}
            if off:
                mark.add("luzes desligadas")
            elif picked:
                mark.add("luzes escolhidas antes")
            return result, mark

        def ground(arguments, call):
            result = call()
            return result, {"sombra" if ee_interp.float_of(machine.f0) < 1 else "sol"}

        def animate(arguments, call):
            pool = arguments[0]
            at, before, sounds = word(ram, pool + 8), struct.unpack_from("<f", ram, pool + 0x20)[0], self.played
            group, flags = ram[at + 0x3C], word(ram, pool + 0x24) & 0xFFFF
            full = ram[SOUNDED + 2 * group] == word(ram, VBLANK) & 0xFF and \
                ram[SOUND_TABLES[0][0] + group] - 2 < ram[SOUNDED + 2 * group + 1]
            result = call()
            now = struct.unpack_from("<f", ram, pool + 0x20)[0]
            happened = {"soou": self.played > sounds, "dois sons": self.played > sounds + 1, "grupo cheio": group and full,
                        "evento": any(ram[at + 0x14 + 8 * k + 6] for k in range(4)), "animação acabou": not ram[pool + 4],
                        "recomeçou": now < before, "ficou no fim": flags & 4 and now == word(ram, at + 4),
                        "animação parada": flags & 0x2000, "ainda não começou": now < 0}
            return result, {name for name, yes in happened.items() if yes}

        def pose(arguments, call):
            result, at = call(), word(ram, arguments[0])
            return result, {"sem pose" if not at else "pose temporária" if at == TEMPORARY else "pose"}

        through(ANIMATE, animate)
        through(POSE, pose)
        through(DRAW, draw)
        through(NEAR_LIGHTS, near)
        through(GROUND, ground)


# O que os casos inventados têm de cobrir.
COVERED = {"pacote do disco", "pacote que não existe", "sem animação", "sem vaga", "já tinha", "abriu", "dividiu",
           "procurou", "sufixo", "sem material", "reto", "espelhado", "girado", "luz fixa", "luz", "luzes perto",
           "ambiente", "cor própria", "luz da fase", "0 luzes", "1 luzes", "2 luzes", "luzes desligadas",
           "luzes escolhidas antes", "sombra", "sol", "soou", "dois sons", "grupo cheio", "evento", "animação acabou",
           "recomeçou", "ficou no fim", "animação parada", "ainda não começou",
           "pose", "sem pose"}  # a temporária não ocorre: o cenário não aceita (ver port_poses)
