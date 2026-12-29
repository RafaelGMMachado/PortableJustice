"""A tarefa "drawParticles" (FUN_0018a9f8) para test_port_game: rastros, raios, brilhos, partículas, linhas e distorções.

A tarefa inteira é o código original, até o pacote pronto para a VU1 e o GS. Nos savestates quase não há efeitos em
curso: quem passa por todos os ramos são os casos inventados, e `missing` diz que instruções nenhum deles rodou.
"""
import struct
from collections import Counter

import port_particles as particles
from port_hud_draw import value, word
from port_world import fnv

FRAME_IMAGE, STAMP, CACHES = 0x003FAA6C, 0x003F7B20, (0x005EDC60, 0x005EDC70, 0x005EDC80)
GLOW, SPARK_COUNT, SPARKS, SPARK_SIZE = 0x003FB198, 0x003F7E94, 0x005EDD00, 0x20
LINE_COUNT, LINES, LINE_SIZE, OFFSETS, NODE = 0x003FAFAC, 0x005EFD00, 0x24, 0x006168F8, 0x003FAFB0
BOLTS, BOLT_SIZE, BOLT_COUNT = 0x006048D8, 0x734, 40
LUMP_COUNT, LUMPS, LUMP_SIZE = 0x003F7B28, 0x005ADA50, 0x28
FLOOR_CACHE, FLOOR_NAME = 0x00561900, 0x003CBC38  # a textura do chão (port_floor.py), que está no mesmo pacote
ENGINE, NAMES = 0x003D1F30, (0x003D1F50, 0x003D1F40, 0x003D1F60)  # "engine.lmp"; as texturas, em ordem alfabética
VU, FLOOR_VU, MAP_VU, SWOOSH, LOAD = 0x003F7EB0, 0x003F73E8, 0x003F7C48, 0x003D1F20, 0x00176EC0
FRAME, VIEW, PROJECTION, LENS, SEED = 0x003F736C, 0x006BC800, 0x006BC830, 0x003F8594, 0x003F7278
# Onde os casos inventados põem as texturas, os dois pacotes e o programa da VU1.
AREA = 0x01D90000
TEXTURES, ENGINE_TABLE, VU_TABLE, PROGRAM, PROGRAM_SIZE = AREA, AREA + 0x400, AREA + 0x500, AREA + 0x600, 0x2A8
CAPACITY = 100000
FADING = 31  # tipo que some em 20 passos
DRAWING_OFF, NO_PARTICLES = 8, 16  # os casos em que uma das duas chaves da tarefa está desligada
ASPECT = (0x0019054C, 0x00190554)  # a proporção da imagem, que o emulador trocou nos savestates (tela larga)
# O código da tarefa: (começo, fim) de cada função.
CODE = ((0x0018A9F8, 0x0018AA18), (0x00190418, 0x00191234), (0x0018F598, 0x00190024), (0x00190028, 0x00190414),
        (0x0018C4B8, 0x0018CFC0), (0x0018CFC0, 0x0018DDFC), (0x0018EF40, 0x0018F598), (0x00141618, 0x001417D8),
        (0x00142558, 0x00142640), (0x00177090, 0x001770DC), (0x0018DF68, 0x0018E058), (0x0018E298, 0x0018E2CC),
        (0x0018E6B0, 0x0018E900), (0x0018E900, 0x0018EAF4), (0x0018EAF8, 0x0018EB40))
# Ramos que não rodam: completar um pacote que já sai alinhado em 16 bytes; fechar com uma tag nova o pacote que não acaba
# em dados (acaba sempre); o modo 2 de FUN_0018cfc0 (só é chamada com 0 e 1); e a quarta das três passadas de FUN_00190028.
UNREACHABLE = ((0x00190614, 0x0019061C), (0x00190620, 0x00190628), (0x00190630, 0x00190638), (0x00190B00, 0x00190B04),
               (0x00190B08, 0x00190B10), (0x00190B18, 0x00190B20), (0x00191084, 0x00191090), (0x00191098, 0x001910A4),
               (0x001910FC, 0x0019111C), (0x0018F70C, 0x0018F714), (0x0018F718, 0x0018F720), (0x0018F728, 0x0018F730),
               (0x0018F890, 0x0018F894), (0x0018F898, 0x0018F8A0), (0x0018F8A8, 0x0018F8B0), (0x0018FE44, 0x0018FE4C),
               (0x0018FE50, 0x0018FE58), (0x0018FE60, 0x0018FE68), (0x0018FF3C, 0x0018FF48), (0x0018FF50, 0x0018FF58),
               (0x0018FFB8, 0x0018FFD8), (0x00190054, 0x0019005C), (0x00190064, 0x0019006C), (0x0019009C, 0x001900A4),
               (0x001900A8, 0x001900B0), (0x001900B8, 0x001900C0), (0x0019010C, 0x00190114), (0x00190118, 0x00190120),
               (0x00190128, 0x00190130), (0x0018C594, 0x0018C59C), (0x0018C5A0, 0x0018C5A8), (0x0018C5B0, 0x0018C5B8),
               (0x0018CECC, 0x0018CED8), (0x0018CEE0, 0x0018CEE8), (0x0018CF48, 0x0018CF68), (0x0018D038, 0x0018D050),
               (0x0018D058, 0x0018D060), (0x0018D160, 0x0018D170), (0x0018D178, 0x0018D180), (0x0018DCD8, 0x0018DCDC),
               (0x0018DCE0, 0x0018DCE8), (0x0018DCF0, 0x0018DCF8), (0x0018DD58, 0x0018DD78), (0x0018EFB0, 0x0018EFC0),
               (0x0018EFC8, 0x0018EFD0), (0x0018F49C, 0x0018F4A8), (0x0018F4B0, 0x0018F4B8), (0x0018F518, 0x0018F538))
# Em cada 32 lugares de um bloco, o primeiro e o último são códigos da VIF; 0x101 = bloco cheio. O último
# bloco nunca está vazio (fim no lugar 1): a emissão já põe nele uma partícula, e a "updateParticles" o devolve.
PLACES = [n for n in range(256) if 0 < n % 32 < 31]
PLACES_END = [*PLACES[1:], 0x101, 0x101, 0x101]


def filled(number):
    """Quanto do buffer já está ocupado, em unidades de 8 bytes: em quatro de cada oito casos, falta espaço no meio."""
    return {1: CAPACITY - 6100, 3: CAPACITY - 7400, 5: CAPACITY - 3300, 7: CAPACITY - 2000}.get(number % 8, 0)


def put_random_effects(ram, rng, number):
    """`number` nulo: o resto do quadro também roda, e só entram as texturas e o que as partículas já tinham."""
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    chance = lambda p: rng.random() < p
    textures = [TEXTURES + 0x20 * i for i in range(6)]
    for at in textures:
        put(at, "2h", *(rng.choice((8, 16, 32, 64, 128, 256)) for _ in range(2)))
    glow = word(ram, GLOW)
    if glow:
        put(glow, "2h", 32, 64)
    put(FRAME_IMAGE, "I", rng.randrange(0, 0x200) << 13)
    stamp = rng.randrange(1, 100)
    put(STAMP, "i", stamp)
    for at, texture in zip(CACHES, textures[3:]):  # as guardadas são outras: usar a errada aparece
        put(at, "i2I", stamp if chance(.5) else stamp - 1, ENGINE, 0)
        put(at + 0xC, "I", texture)
    for at, name in zip(CACHES, (NAMES[1], NAMES[0], NAMES[2])):
        put(at + 8, "I", name)
    put(ENGINE_TABLE, "2H", 3, 0)
    for i, name in enumerate(NAMES):
        put(ENGINE_TABLE + 4 + 12 * i, "3I", name, textures[i], 0)
    count = word(ram, LUMP_COUNT)
    assert count < 63
    put(LUMPS + LUMP_SIZE * count, "16s2I", b"engine.lmp", ENGINE_TABLE, 0)
    put(LUMP_COUNT, "I", count + 1)
    put(VU_TABLE, "2H3I", 1, 0, SWOOSH, PROGRAM, PROGRAM_SIZE - rng.randrange(16))
    ram[PROGRAM:PROGRAM + PROGRAM_SIZE] = bytes(rng.randrange(256) for _ in range(PROGRAM_SIZE))
    put(OFFSETS, "128i", *(rng.randrange(-5, 6) for _ in range(128)))
    if number is None:
        return
    put(0x003F7D90, "b", int(number != DRAWING_OFF))
    put(0x003F8534, "b", int(number != NO_PARTICLES))
    # A câmera olha para +y, da origem: tudo o que segue fica em volta dela.
    put(VIEW, "12f", *(rng.uniform(-1, 1) for _ in range(12)))
    put(VIEW + 4 * 5, "f", 0.5)  # quanto a profundidade de um brilho o puxa em y
    put(PROJECTION, "16f", 700.0, 0.0, 0.0, 0.0, 0.0, 0.0, 3000.0, 1.0, 0.0, -400.0, 0.0, 0.0, 0.0, 0.0, 90000.0, 400.0)
    put(LENS, "f", rng.choice((600.0, 1024.0)))
    near = lambda: (rng.uniform(-600, 600), rng.uniform(-420, 600), rng.uniform(-400, 400))
    frame = value(ram, FRAME, "i")
    few = number % 8 in (1, 5, 7)

    # Tipos de partícula: a imagem que anda e a aparência das distorções. Cada um é de um emissor da fase, da camada
    # `tipo % 4`: a tarefa que anda o relógio mata as partículas que estão num grupo de outra camada.
    for i in range(16):
        put(particles.EMITTERS + particles.EMITTER_STEP * i + 0xC, "i", i % 4)
    for i in range(particles.TYPE_COUNT):
        at = particles.TYPES + particles.TYPE_SIZE * i
        put(particles.TYPES_USED + 4 * i, "i", 1)
        put(at + particles.OWNER - 0x18, "I", particles.EMITTERS + particles.EMITTER_STEP * (i % 16))
        put(at, "2i", rng.randrange(0, 0x2000, 0x200), rng.randrange(7) << 9 | rng.randrange(512))
        put(at + 0xC, "f", rng.choice((0.0, 0.2, -3.0)))
        put(at + 0x10, "i", rng.randrange(0, 0x2000, 0x200))
        put(at + 0x1C, "2f", rng.choice((10.0, 60.0, 900.0, 5000.0, 9000.0)), rng.choice((0.0, 0.1, -0.4)))
        put(at + 0x2C, "f", rng.choice((40.0, 128.0, 300.0)))
        put(at + 0x3C, "f", rng.choice((0.0, 0.0, -0.5, -2.0)))  # -2: some em 20 passos
    fading = particles.TYPES + particles.TYPE_SIZE * FADING
    put(fading + 0x2C, "f", 40.0)
    put(fading + 0x3C, "f", -2.0)
    # Os grupos: cadeias de um a três blocos; o que sobra fica livre.
    clock = value(ram, particles.CLOCK, "h")
    for at in particles.SPACES:
        for k in range(256):
            put(at + 16 * k, "4I", *particles.EMPTY)
    spare = rng.sample(range(particles.BLOCK_COUNT), particles.BLOCK_COUNT)
    for i in range(particles.BLOCK_COUNT):
        for k in range(256):
            put(particles.PARTICLES + particles.BLOCK_BYTES * i + 16 * k, "8h", *map(int, near()),
                (clock - rng.randrange(60) + 0x8000) % 0x10000 - 0x8000, *(rng.randrange(-3000, 3000) for _ in range(3)),
                rng.randrange(particles.TYPE_COUNT) << 2 | rng.randrange(4))
    alive = [0, *(i for i in range(1, 17) if word(ram, particles.SPACES[i] + 0x1030))]
    where = [(space, k) for space in alive for k in range(12) if chance(.3)]
    where += [(0, k) for k in range(12, 16) if number % 8 != 2 and chance(.7)]
    for space, k in where:
        length = rng.choice((1, 1, 2, 3))
        if len(spare) < length:
            break
        chain = [particles.BLOCKS + 4 * spare.pop() for _ in range(length)]
        for a, b in zip(chain, [*chain[1:], 0]):
            put(a, "I", b)
        for block in chain:
            for n in range(256):
                kind = rng.randrange(particles.TYPE_COUNT) if chance(.05) else rng.randrange(0, particles.TYPE_COUNT, 4) + k // 4
                at = particles.PARTICLES + particles.BLOCK_BYTES * ((block - particles.BLOCKS) // 4) + 16 * n
                put(at + 14, "h", kind << 2 | rng.randrange(4))
                if k >= 12 and n % 8 == 3:  # distorções paradas nos limites: o maior tamanho (0x1F0) e a borda da vista
                    size = struct.unpack_from("<f", ram, particles.TYPES + particles.TYPE_SIZE * kind + 0x1C)[0]
                    put(at, "3h", 0, int(size * 16 / 505 - 400), 0)
                    put(at + 8, "3h", 0, 0, 0)
                elif k >= 12 and n % 8 == 1:  # e as que estão acabando de sumir
                    put(at, "3h", 0, 400, 0)
                    put(at + 6, "h", (clock - rng.randrange(16, 24) + 0x8000) % 0x10000 - 0x8000)
                    put(at + 8, "3h", 0, 0, 0)
                    put(at + 14, "h", FADING << 2)
                elif k >= 12 and n % 8 == 5:
                    put(at, "3h", 0, 400, rng.choice((-601, 601)))
                    put(at + 8, "3h", 0, 0, 0)
        first, used = rng.choice(PLACES), rng.choice(PLACES_END)
        if length == 1 and first > used:
            first, used = used, first
        put(particles.SPACES[space] + 16 * k, "2I2i", chain[0], chain[-1], first, used)
    put(particles.FREE, "I", particles.BLOCKS + 4 * spare[0] if spare else 0)
    for a, b in zip(spare, [*spare[1:], None]):
        put(particles.BLOCKS + 4 * a, "I", 0 if b is None else particles.BLOCKS + 4 * b)

    # Rastros, de qualquer imagem e mistura; os dos raios vêm no fim da tabela.
    trail = lambda i: particles.TRAILS + particles.TRAIL_SIZE * i
    bolts = rng.sample(range(BOLT_COUNT), 0 if number % 8 == 4 else 4)
    for i in range(particles.TRAIL_COUNT):
        bolt = i >= particles.TRAIL_COUNT - 2 * len(bolts)
        put(trail(i) + 0x400, "h", 0)
        if not bolt and not chance(.1 if few else .5):
            continue
        put(trail(i), "512h", *(rng.randrange(-2000, 2000) for _ in range(512)))
        start = rng.randrange(128)
        end = start if chance(.1) else rng.randrange(128)
        put(trail(i) + 0x400, "2h2BbBh4B", rng.randrange(1, 100) << 8 | i, rng.randrange(200), start, end, rng.randrange(9),
            (0, 2, 4, 8, 10, 12, 1, 3)[(i + number) % 8], (0, 5, 60, 300)[i // 8 % 4], *(rng.randrange(256) for _ in range(4)))
        ram[trail(i) + 0x40F] = rng.randrange(256)
    for i in range(BOLT_COUNT):
        ram[BOLTS + BOLT_SIZE * i:BOLTS + BOLT_SIZE * (i + 1)] = bytes(BOLT_SIZE)
    for order, i in enumerate(bolts):
        at, pair = BOLTS + BOLT_SIZE * i, [particles.TRAIL_COUNT - 1 - 2 * order, particles.TRAIL_COUNT - 2 - 2 * order]
        for k in range(64):
            put(at + 0x1C * k, "6fi", *(rng.uniform(-20, 20) for _ in range(3)), *(rng.uniform(-3, 3) for _ in range(3)), rng.choice((-1, 0, 1, 5)))
        put(at + 0x700, "8f", *near(), *near(), rng.uniform(1, 60), rng.uniform(1, 60))
        put(at + 0x720, "2Ii2b", *map(trail, pair), frame + rng.choice((-1, 0, 2, 50, 50)), 1, rng.choice((0, 2, 5)))
        put(at + 0x730, "i", 0x100 + i)
        if chance(.2):  # o rastro já é de outro
            put(trail(pair[0]) + 0x400, "h", 0x100)
    # Brilhos, linhas.
    put(GLOW, "I", glow or textures[0])
    count = 0 if number % 8 == 6 else rng.choice((1, 12, 40, 256 if number % 8 == 0 else 40))
    if number % 8 == 3:
        count = 256
    put(SPARK_COUNT, "I", count)
    for i in range(count):
        flags = rng.randrange(16) if number % 8 != 3 else rng.choice((0, 1))
        at = near() if not flags & 8 else (rng.uniform(0, 640), rng.uniform(0, 448), rng.uniform(0, 90))
        put(SPARKS + SPARK_SIZE * i, "5f4BIhH", *at, rng.uniform(1, 80), rng.choice((0.0, 10.0, 60.0)), *(rng.randrange(256) for _ in range(4)),
            0 if chance(.05) and i % 16 != 1 else rng.choice(textures[:2] if number % 8 == 3 else textures), rng.randint(-32768, 32767), flags)
        if i % 16 == 1:  # no plano da câmera, ou quase: a profundidade o deixa visível, mas z é dividido por (quase) zero
            put(SPARKS + SPARK_SIZE * i, "5f", 0.0, -370.0 + rng.choice((0.0, 0.0, 0.001, -0.001)), rng.uniform(-30, 30), 20.0, 60.0)
            put(SPARKS + SPARK_SIZE * i + 0x1E, "H", flags & 7)
    count = rng.choice((0, 3, 40))
    put(LINE_COUNT, "i", count)
    def edge():
        """Um ponto perto dos limites da vista: w (y + 400) em volta de 20, ou |y| na tela em volta de 1000."""
        w = rng.choice((rng.uniform(15, 45), rng.uniform(45, 300)))
        return 0.0, w - 400, -rng.choice((0.0, rng.uniform(800, 1100))) * w / 400

    for i in range(count):
        ends = (*near(), *near()) if i % 2 else (*edge(), *edge())
        put(LINES + LINE_SIZE * i, "6f8Bf", *ends, *(rng.randrange(256) for _ in range(8)), rng.choice((0.0, 5.0, 60.0)) if i % 2 else 0.0)


def missing(elf, code):
    """As instruções da tarefa que não rodaram, fora as que não rodam nunca e os `nop` de alinhamento."""
    return [f"0x{at:08X}" for start, end in CODE for at in range(start, end, 4)
            if at not in code and word(elf, at) and not any(a <= at < b for a, b in UNREACHABLE)]


def lump_entries(ram, wanted):
    """Os arquivos de um pacote que está na memória: nome -> endereço."""
    lumps = [LUMPS + LUMP_SIZE * i for i in range(word(ram, LUMP_COUNT))]
    table = next(word(ram, at + 0x10) for at in lumps if bytes(ram[at:at + len(wanted) + 1]) == wanted + b"\0")
    entries = [struct.unpack_from("<2I", ram, table + 4 + 12 * i) for i in range(struct.unpack_from("<H", ram, table)[0])]
    return {bytes(ram[name:ram.index(0, name)]).decode("latin-1"): data for name, data in entries}


def watch(machine, ranges, code):
    """Anota em `code` as instruções dessas faixas que rodarem."""
    fetch, inside = machine.word, {at for start, end in ranges for at in range(start, end, 4)}

    def watched(address):
        if address in inside:
            code.add(address)
        return fetch(address)

    machine.word = watched


class Effects:
    def __init__(self, ram, watched=False, saved=False, more=()):
        """`watched`: anota em `code` as instruções da tarefa que rodaram. `more`: as texturas das outras tarefas."""
        self.ram, self.watched, self.saved, self.code, self.loads = ram, watched, saved, set(), Counter()
        found = [word(ram, at + 0xC) for at in (*CACHES, FLOOR_CACHE)] + [word(ram, GLOW), *more]
        found += [word(ram, SPARKS + SPARK_SIZE * i + 0x18) for i in range(word(ram, SPARK_COUNT))]
        self.table = VU_TABLE
        if saved:
            lumps = [LUMPS + LUMP_SIZE * i for i in range(word(ram, LUMP_COUNT))]
            self.table = next(word(ram, at + 0x10) for at in lumps if bytes(ram[at:at + 7]) == b"vu.lmp\0")
            engine = lump_entries(ram, b"engine.lmp")
            self.engine = [engine[bytes(ram[name:ram.index(0, name)]).decode()] for name in (NAMES[0], FLOOR_NAME, *NAMES[1:])]
            found += self.engine
        else:
            self.engine = [word(ram, ENGINE_TABLE + 4 + 12 * i + 4) for i in range(4)]
            found += [word(ram, ENGINE_TABLE + 4 + 12 * i + 4) for i in range(word(ram, ENGINE_TABLE))]
        self.textures = sorted({at for at in found if at})
        count = struct.unpack_from("<H", ram, self.table)[0]
        entries = [struct.unpack_from("<3I", ram, self.table + 4 + 12 * i) for i in range(count)]
        self.programs = [next((data, size) for name, data, size in entries if bytes(ram[name:name + len(wanted)]) == wanted)
                         for wanted in (b"vu1floor.bin\0", b"vu1map.bin\0", b"vu1swoosh.bin\0")]
        self.trails = [i for i in range(particles.TRAIL_COUNT) if value(ram, particles.TRAILS + particles.TRAIL_SIZE * i + 0x400, "h")]
        self.bolts = [i for i in range(BOLT_COUNT) if ram[BOLTS + BOLT_SIZE * i + 0x72C]]

    def bolt(self, i):
        """(os dados com os rastros zerados, os números deles)."""
        data = bytearray(self.ram[BOLTS + BOLT_SIZE * i:BOLTS + BOLT_SIZE * (i + 1)])
        trails = [(at - particles.TRAILS) // particles.TRAIL_SIZE if at else -1 for at in struct.unpack_from("<2I", data, 0x720)]
        struct.pack_into("<2I", data, 0x720, 0, 0)
        return data, trails

    def text(self):
        """Como read_particle_draw."""
        ram = self.ram
        out = [value(ram, FRAME_IMAGE, "i"), len(self.textures)]
        for at in self.textures:
            out += [value(ram.__class__(struct.pack("<I", at)), 0, "i"), *struct.unpack_from("<2h", ram, at)]
        out.append(value(ram, STAMP, "i"))
        for at in CACHES:
            out += [value(ram, at, "i"), value(ram, at + 0xC, "i")]
        out += [4, *self.engine]
        out += [*(v for program in self.programs for v in program), value(ram, GLOW, "i")]
        out += [ram[SPARKS + SPARK_SIZE * i:SPARKS + SPARK_SIZE * (i + 1)].hex() for i in range(word(ram, SPARK_COUNT))]
        count = word(ram, LINE_COUNT)
        out += [count, *([ram[LINES:LINES + LINE_SIZE * count].hex()] if count else [])]
        out += [ram[OFFSETS:OFFSETS + 512].hex(), value(ram, NODE, "i"), len(self.bolts)]
        for i in self.bolts:
            data, trails = self.bolt(i)
            out += [i, data.hex(), *trails]
        return " ".join(map(str, out))

    def hook(self, machine, note):
        load = machine.hooks[LOAD]

        def load_lump(name, *rest):
            if name not in (VU, FLOOR_VU, MAP_VU):  # o mesmo texto, em três lugares
                return load(name, *rest)
            note("pacote:vu.lmp")
            self.loads[name] += 1
            return self.table

        machine.hooks[LOAD] = load_lump
        if self.watched:
            watch(machine, CODE, self.code)

    def state(self):
        """Como print_particle_draw. Rastros e raios que começaram sem uso não vão no caso: ficam zerados."""
        ram, count = self.ram, word(self.ram, LINE_COUNT)
        trails = b"".join(ram[at:at + particles.TRAIL_SIZE] if i in self.trails else bytes(particles.TRAIL_SIZE)
                          for i, at in ((i, particles.TRAILS + particles.TRAIL_SIZE * i) for i in range(particles.TRAIL_COUNT)))
        out = ["efeitos", value(ram, STAMP, "i"), count, value(ram, NODE, "i"), fnv(ram[LINES:LINES + LINE_SIZE * count])]
        out += [f"{value(ram, at, 'i')},{word(ram, at + 0xC)}" for at in CACHES]
        out.append(fnv(trails))
        for i in range(BOLT_COUNT):
            data, trails = self.bolt(i) if i in self.bolts else (bytearray(BOLT_SIZE), (-1, -1))
            struct.pack_into("<2i", data, 0x720, *trails)
            out.append(fnv(data))
        return " ".join(map(str, out))
