"""Pose das animações (FUN_00105950) para test_port_game: as dos personagens de um savestate ou inventadas."""
import functools
import struct

import ee_interp

POSE, VBLANK = 0x00105950, 0x003F7370
OLDEST, NEWEST, TEMPORARY, BUFFER_SIZE = 0x003FA910, 0x003FA90C, 0x004BF300, 0x620
LAST_STATE, FIRST_STATE, STATE_SIZE, TRACKS = 0x003FA904, 0x003FA908, 0xF1C, 0x1C
LAYER = 0x20
# Onde os casos inventados põem cada coisa.
STATES, SOURCES, SOURCE_SIZE, BLENDS, BUFFERS = 0x01A80000, 0x01900000, 0x2000, 0x01980000, 0x01990000


def word(ram, address):
    return struct.unpack_from("<I", ram, address)[0]


def signed_word(ram, address):
    return struct.unpack_from("<i", ram, address)[0]


def float_bits(value):
    return struct.unpack("<i", struct.pack("<f", value))[0]


@functools.lru_cache(4096)
def pose_hash(data):
    value = 0x811C9DC5
    for byte in data:
        value = (value ^ byte) * 0x01000193 & 0xFFFFFFFF
    return value


def random_stream(rng, bones, frames, limit, skip_first=False):
    """Uma animação compactada, como FUN_00105130 a lê: a pose inicial de cada osso e, em ordem de tempo, as variações.
    Cabe em `limit` bytes e só acaba depois de `frames`."""
    bits = []

    def put(value, size):
        bits.append(format(value & (1 << size) - 1, f"0{size}b"))

    def values(count, reach):
        size = min(16, max(1, reach.bit_length() + 1))
        put(size - 1, 4)
        for _ in range(count):
            put(rng.randrange(-(1 << size - 1), 1 << size - 1), size)

    for bone in range(bones):
        values(3, rng.choice((0, 60, 900, 9000, 32767)))
        if rng.random() < 0.06:  # giro nulo: a normalização divide por zero
            put(0, 4)
            put(0, 4)
        else:
            values(4, 4095)
    when, tail = 0, 12 * (frames // 255 + 2)
    while when <= frames:
        room = sum(map(len, bits)) // 8 < limit - tail - 16
        step = rng.choice((0, 0, 1, 2, max(1, min(255, frames // 12)))) if room else 255
        when += step
        put(step, 8)
        moves = rng.randrange(2)
        put(moves, 1)
        put(rng.randrange(bones), 6)
        values(3 if moves else 4, rng.choice((0, 30, 700)))
    text = "".join(bits)
    text += "0" * (-len(text) % 16 + 64)
    data = b"".join(struct.pack("<H", int(text[i:i + 16], 2)) for i in range(0, len(text), 16))
    assert len(data) <= limit, "animação grande demais"
    return data


def random_parents(rng, bones):
    """A profundidade de cada osso: a do anterior, uma a mais, ou de volta a um antepassado."""
    out = [0]
    while len(out) < bones:
        out.append(rng.choice((out[-1] + 1, out[-1] + 1, rng.randrange(out[-1] + 2))))
    return bytes(out)


def random_base(rng, bones):
    return struct.pack(f"<{4 * bones}h", *(rng.randrange(-4000, 4000) for _ in range(4 * bones)))


def link(ram, first, last, items, previous, following):
    """Refaz uma fila só com `items`."""
    for i, at in enumerate(items):
        struct.pack_into("<I", ram, at + previous, items[i - 1] if i else 0)
        struct.pack_into("<I", ram, at + following, items[i + 1] if i + 1 < len(items) else 0)
    struct.pack_into("<I", ram, first, items[0])
    struct.pack_into("<I", ram, last, items[-1])


def walk(ram, first, following):
    out, at = [], word(ram, first)
    while at:
        out.append(at)
        at = word(ram, at + following)
    return out


class States:
    """A fila de estados das chaves. `owner_number`: camada -> número; `stream_number`: estado -> número da animação."""

    def __init__(self, ram, owner_number):
        self.ram, self.owner_number = ram, owner_number
        self.items = walk(ram, FIRST_STATE, 0x10)
        self.numbers = {at: i for i, at in enumerate(self.items)}

    def text(self, stream_number):
        """O que read_pose_states lê."""
        out = [len(self.items)]
        for at in self.items:
            data, owner = bytearray(self.ram[at:at + STATE_SIZE]), word(self.ram, at + 0x14)
            for k in (0, 0xC, 0x10, 0x14):
                data[k:k + 4] = bytes(4)
            out += [data.hex(), self.owner_number(owner) if owner else -1, stream_number(at)]
        return out

    def line(self):
        """Como print_pose_states."""
        ram, out, previous = self.ram, [], 0
        for at in walk(ram, FIRST_STATE, 0x10):
            owner = word(ram, at + 0x14)
            out.append(f"{self.numbers[at]},{self.owner_number(owner) if owner else -1},{signed_word(ram, at + 4)},"
                       f"{signed_word(ram, at + 8)},{struct.unpack_from('<h', ram, at + 0x18)[0]},"
                       f"{pose_hash(bytes(ram[at + TRACKS:at + STATE_SIZE]))}{'' if word(ram, at + 0xC) == previous else '!'}")
            previous = at
        return " ".join(["chaves", str(self.numbers[word(ram, LAST_STATE)]), *out])


def put_random_blends(ram, rng):
    """Conjuntos de até sete camadas sobre os mesmos ossos. Devolve os endereços."""
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    sources, blends, layers = 0, [], []
    for number in range(rng.randrange(2, 6)):
        bones = rng.choice((1, 2, 7, 20, 64, rng.randrange(1, 65)))
        at = BLENDS + 0x200 * number
        ram[at:at + 0x200] = bytes(0x200)
        blends.append(at)
        count = rng.choice((0, 1, 1, 2, 3, 4, 7)) if number else rng.randrange(2, 6)
        put(at + 4, "b", count)
        mask = 0  # os ossos que a primeira camada não tem, e a segunda completa
        for i in range(count):
            source = SOURCES + SOURCE_SIZE * sources
            sources += 1
            frames = rng.choice((1, 20, 90, 700))
            put(source, "5I", bones, frames, source + 0x400, source + 0x100, source + 0x80)
            some = rng.choice((0, 0, 0, rng.getrandbits(bones), 1))
            mask = rng.choice((0, 0, rng.getrandbits(bones))) if i == 0 else ~mask & (1 << bones) - 1 if i == 1 and mask else some
            put(source + 0x48, "Q", mask)
            ram[source + 0x80:source + 0x80 + bones] = random_parents(rng, bones)
            data = random_base(rng, bones)
            ram[source + 0x100:source + 0x100 + len(data)] = data
            data = random_stream(rng, bones, frames, SOURCE_SIZE - 0x400)
            ram[source + 0x400:source + 0x400 + len(data)] = data
            put(at + 8 + LAYER * i, "I", source)
            layers.append(at + 8 + LAYER * i)
    # Poucos estados: uma camada toma o da outra. Sempre sobra um sem flag que o prenda.
    states = [STATES + 0x1000 * i for i in range(rng.choice((2, 5, 12, 40)))]
    owned = rng.sample(layers, min(len(layers), rng.randrange(len(states))))
    for i, at in enumerate(states):
        ram[at:at + STATE_SIZE] = bytes(STATE_SIZE)
        put(at + 8, "i", 1000000)
        if i < len(owned):
            put(at + 0x14, "I", owned[i])
            put(owned[i] + 4, "I", at)
    link(ram, FIRST_STATE, LAST_STATE, states, 0xC, 0x10)
    buffers = [BUFFERS + 0x800 * i for i in range(rng.choice((1, 2, 3, 8)))]
    put(VBLANK, "i", 1000)
    for at in (*buffers, TEMPORARY):
        ram[at:at + BUFFER_SIZE] = bytes(BUFFER_SIZE)
        put(at + 0x61C, "i", 1000 - rng.randrange(12))
    link(ram, OLDEST, NEWEST, buffers, 0x614, 0x618)
    return blends


def saved_blends(ram):
    """Os conjuntos em uso num savestate; as filas ficam só com o que é deles, e alguns livres."""
    buffers = walk(ram, OLDEST, 0x618)
    blends, used = [], []
    for at in buffers:
        owner = word(ram, at + 0x610)
        if owner and word(ram, owner) == at:
            blends.append(owner)
            used.append(at)
    layers = [at + 8 + LAYER * i for at in blends for i in range(ram[at + 4])]
    states = walk(ram, FIRST_STATE, 0x10)
    owned = [at for at in states if word(ram, at + 0x14) in layers]
    free = [at for at in states if at not in owned][:4]
    for at in free:
        ram[at:at + STATE_SIZE] = bytes(STATE_SIZE)
        struct.pack_into("<i", ram, at + 8, 1000000)
    for at in layers:  # um estado velho, já de outra camada
        state = word(ram, at + 4)
        if state and word(ram, state + 0x14) != at:
            struct.pack_into("<I", ram, at + 4, 0)
    link(ram, FIRST_STATE, LAST_STATE, free + owned, 0xC, 0x10)
    free = [at for at in buffers if at not in used][:3]
    for at in (*free, TEMPORARY):
        struct.pack_into("<I", ram, at + 0x610, 0)
    link(ram, OLDEST, NEWEST, free + used, 0x614, 0x618)
    return blends


class Poses:
    def __init__(self, ram, blends):
        self.ram, self.blends, self.ran = ram, blends, set()
        self.layers = {at + 8 + LAYER * i: 16 * n + i for n, at in enumerate(blends) for i in range(ram[at + 4])}
        self.sources = sorted({word(ram, at) for at in self.layers})
        self.states = States(ram, self.layers.__getitem__)
        self.buffers = walk(ram, OLDEST, 0x618)
        self.numbers = {0: -1, TEMPORARY: -2, **{at: i for i, at in enumerate(self.buffers)}}
        # Animação -> último bit lido. As inventadas vão inteiras: com poucos estados, uma camada toma o de outra no meio da
        # chamada, e o que ela leu não se vê no fim.
        whole = 8 * (SOURCE_SIZE - 0x400 - 32)
        self.reached = {word(ram, at + 8): whole if SOURCES <= at < BLENDS else 0 for at in self.sources}
        assert len(self.states.items) >= max(ram[at + 4] for at in blends) or min(self.reached.values()) == whole
        owner = lambda at: blends.index(word(ram, at + 0x610)) if word(ram, at + 0x610) else -1
        self.before = [len(blends)]
        for at in blends:
            self.before += [ram[at + 4], *(self.sources.index(word(ram, at + 8 + LAYER * i)) for i in range(ram[at + 4]))]
        self.before += self.states.text(self.stream_number)
        self.before += [len(self.buffers), *(v for at in (*self.buffers, TEMPORARY)
                                             for v in (signed_word(ram, at + 0x61C), owner(at)))]
        self.note_reach()

    def stream_number(self, state):
        owner = word(self.ram, state + 0x14)
        if not owner:
            return -1
        source = word(self.ram, owner)
        assert word(self.ram, state) in (0, word(self.ram, source + 8)), "estado de outra animação"
        return self.sources.index(source)

    def note_reach(self):
        for at in self.states.items:
            stream = word(self.ram, at)
            if stream in self.reached:
                self.reached[stream] = max(self.reached[stream], signed_word(self.ram, at + 4))

    def text(self, steps):
        """O que run_poses lê; só depois de rodar o original, que diz até onde cada animação foi lida."""
        ram, out = self.ram, [len(self.sources)]
        for at in self.sources:
            bones, stream = word(ram, at), word(ram, at + 8)
            base, parents = struct.unpack_from("<2I", ram, at + 0xC)
            size = self.reached[stream] // 8 + 32
            out += [bones, *struct.unpack_from("<2i", ram, at + 0x48), ram[base:base + 8 * bones].hex(),
                    ram[parents:parents + bones].hex(), size, ram[stream:stream + size].hex()]
        return out + self.before + [len(steps), *(v for step in steps for v in step)]

    def random_steps(self, rng, count, invented):
        """Quadros seguidos: o tempo anda, recua ou recomeça e os pesos mudam. Nos savestates, primeiro como estava."""
        ram, steps = self.ram, []
        vblank = signed_word(ram, VBLANK)
        times = {at: struct.unpack_from("<f", ram, at + 0x18)[0] for at in self.layers}
        flags = {at: rng.choice((0, 1, 1, 0x100, 0x800, 0x4000, 0x4900)) if invented else word(ram, at + 0x1C) & 0xFFFF
                 for at in self.layers}
        for number in range(count):
            vblank += rng.choice((0, 0, 1, 1, 1, 4))
            blend = rng.randrange(len(self.blends)) if invented or number >= len(self.blends) else number
            step = [vblank, blend, rng.randrange(2), int(rng.random() < 0.9)]
            layers = [at for at, n in self.layers.items() if n // 16 == blend]
            for i, at in enumerate(layers):
                weights, end = list(struct.unpack_from("<f4xf", ram, at + 8)), signed_word(ram, word(ram, at) + 4)
                if invented or number >= len(self.blends):
                    times[at] += rng.choice((0.0, 0.5, 1.0, 3.25, end / 3, -end / 2))
                    if not 0 <= times[at] < end:
                        times[at] = rng.choice((0.0, end - 0.75, rng.random() * end))
                    if invented and rng.random() < 0.08:
                        times[at] = -0.5
                    weights = [rng.choice((1.0, rng.random(), rng.uniform(-0.2, 1.3), 0.0005)) if i or rng.random() < 0.1 else
                               rng.choice((1.0, 1.0, 1.5)) for _ in range(2)]
                    if i == 1 and invented and rng.random() < 0.5:
                        weights = [1.0, 1.0]
                step += [*map(float_bits, (*weights, times[at])), struct.unpack("<h", struct.pack("<H", flags[at]))[0]]
            steps.append(step)
        # FUN_00105050 procura para sempre se todos os estados estão presos (flags 0x4800): não acontece no jogo.
        held = [at for at in self.layers if flags[at] & 0x4800]
        for at in held[max(0, len(self.states.items) - 2):]:
            for step in steps:
                if step[1] == self.layers[at] // 16:
                    step[4 + 4 * (self.layers[at] % 16) + 3] = 1
        return steps

    def run(self, machine, steps, gp):
        """As linhas de run_poses, com o código original."""
        ram, out = self.ram, []
        for vblank, blend, fallback, drawn, *values in steps:
            at, count = self.blends[blend], ram[self.blends[blend] + 4]
            struct.pack_into("<i", ram, VBLANK, vblank)
            for i in range(count):
                weight, weight2, time, flags = values[4 * i:4 * i + 4]
                layer = at + 8 + LAYER * i
                struct.pack_into("<i", ram, layer + 8, weight)
                struct.pack_into("<2ih", ram, layer + 0x10, weight2, signed_word(ram, layer + 0x14), 0)
                struct.pack_into("<ih", ram, layer + 0x18, time, flags)
            if word(ram, at):  # como o jogo: só pede a pose de quem já soltou o buffer (senão, ele tomaria o próprio)
                struct.pack_into("<I", ram, word(ram, at) + 0x610, 0)
                struct.pack_into("<I", ram, at, 0)
            had = {k: word(ram, k) for k in self.blends}
            states = {k: word(ram, k + 4) for k in self.layers}
            read = {k: signed_word(ram, k + 8) for k in self.states.items}
            machine.call(POSE, at, fallback, gp=gp)
            self.note_reach()
            pose = word(ram, at)
            self.watch(at, pose, had, states, read, count)
            row = f"pose {self.numbers[pose]}"
            if pose:
                if drawn:
                    struct.pack_into("<i", ram, pose + 0x61C, vblank)
                bones = struct.unpack_from("<h", ram, pose + 8)[0]
                row += f" {word(ram, pose + 4)} {bones} {ram[pose + 0x10:pose + 0x10 + 24 * min(64, bones + 1)].hex()}"
            out.append(row)
            owner = lambda k: self.blends.index(word(ram, k + 0x610)) if word(ram, k + 0x610) else -1
            out.append(" ".join([f"fila {self.numbers[word(ram, NEWEST)]}",
                                 *(f"{self.numbers[k]},{owner(k)}" for k in walk(ram, OLDEST, 0x618))]))
            out.append(self.states.line())
        return out

    def watch(self, blend, pose, had, states, read, count):
        ram = self.ram
        self.ran.add("sem pose" if not pose else "temporário" if pose == TEMPORARY else "buffer da fila")
        if pose:
            self.ran.add("uma camada" if count == 1 else "várias camadas")
            self.ran.add("64 ossos" if ram[pose + 8] == 64 else "menos ossos")
            if any(at != blend and had[at] and not word(ram, at) for at in self.blends):
                self.ran.add("tomou o buffer de outro")
        for at, old in states.items():
            now = word(ram, at + 4)
            if old and not now:
                self.ran.add("tomou as chaves de outra")
            if old and old == now and signed_word(ram, now + 8) != read[now]:
                self.ran.add("chaves andaram" if signed_word(ram, now + 8) > read[now] else "chaves recomeçaram")


COVERED = {"sem pose", "temporário", "buffer da fila", "uma camada", "várias camadas", "64 ossos", "menos ossos",
           "tomou o buffer de outro", "tomou as chaves de outra", "chaves andaram", "chaves recomeçaram"}
