"""A tarefa "drawFloorSprites" (FUN_0014be00) para test_port_game: as marcas e as ondas do chão.

A tarefa inteira é o código original, até o pacote pronto para a VU1. A textura e o programa da VU1 estão nos pacotes de
port_particle_draw, e este módulo os acrescenta lá.
"""
import struct

import port_particle_draw as effects
from port_hud_draw import value, word
from port_world import fnv

ON, SPRITES, FADING_TILE, DRAWN, KEEP, READY = 0x003F73E0, 0x003F73D8, 0x003F73DC, 0x003F73F0, 0x003F7360, 0x003FAAE0
ZBUF, CACHE, WAVES, WAVE_SIZE = 0x003F72A0, effects.FLOOR_CACHE, 0x00561910, 0x14
TILES, TILE_SIZE, TILE_COUNT, GRID, SIDE = 0x00561A50, 0x400, 64, 0x00571A50, 30
PLANES, CORNERS, HEIGHT, PROJECTION = 0x006BEF60, 0x006C1DC8, 0x006BC8F8, 0x006BC870
PROGRAM_NAME, LUMP_NAME, TEXTURE_NAME = 0x003CBBE8, 0x003CBC28, 0x003CBC38
TEXTURE, PROGRAM, PROGRAM_SIZE = effects.AREA + 0x200, effects.AREA + 0x900, 0x320
SEEDS, OFF, EMPTY = 24, 10, 11  # os casos em que a tarefa está desligada ou não há sprites
TIED, CHOSEN, ABOVE = 9, 21, 4  # blocos empatados; um já escolhido; e o volume acima da faixa de alturas do corte
CODE = ((0x0014BE00, 0x0014D334), (0x00177078, 0x00177090))
# Ramos que não rodam: completar um pacote que já sai alinhado em 16 bytes e fechar com uma tag nova o que já tem uma.
UNREACHABLE = ((0x0014BF80, 0x0014BF90), (0x0014BF98, 0x0014BFA0), (0x0014C124, 0x0014C130), (0x0014C138, 0x0014C140),
               (0x0014D01C, 0x0014D030), (0x0014D038, 0x0014D040), (0x0014D128, 0x0014D148))


def put_random_floor(ram, rng, number):
    """`number` nulo: o resto do quadro também roda, com o volume de desenho dele."""
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    chance = lambda p: rng.random() < p
    # Mais uma textura e mais um programa nos pacotes, na ordem alfabética que a busca exige.
    put(TEXTURE, "2h", 256, 256)
    rows = [struct.unpack_from("<3I", ram, effects.ENGINE_TABLE + 4 + 12 * i) for i in range(3)]
    rows.insert(1, (TEXTURE_NAME, TEXTURE, 0))
    put(effects.ENGINE_TABLE, "2H12I", 4, 0, *(v for row in rows for v in row))
    swoosh = struct.unpack_from("<3I", ram, effects.VU_TABLE + 4)
    put(effects.VU_TABLE, "2H6I", 2, 0, PROGRAM_NAME, PROGRAM, PROGRAM_SIZE - rng.randrange(16), *swoosh)
    put(ZBUF, "2Q", 0x0200008C, 0x10200008C)
    put(ON, "b", int(number != OFF))
    put(DRAWN, "I", rng.randrange(1 << 20))
    put(KEEP, "i", int(number is not None and number % 8 == 5))
    ready = chance(.6)
    put(READY, "i", int(ready))
    put(CACHE, "4I", word(ram, effects.STAMP) - int(chance(.5)), *((LUMP_NAME, TEXTURE_NAME) if ready else (0, 0)),
        effects.TEXTURES + 0x20 * 5)  # a guardada é outra: usar a errada aparece
    # Os blocos: marcas em qualquer lugar do mapa, e as alturas às vezes fora do volume.
    height = value(ram, HEIGHT, "f")
    ram[TILES:TILES + TILE_SIZE * TILE_COUNT] = bytes(TILE_SIZE * TILE_COUNT)
    ram[GRID:GRID + 4 * SIDE * SIDE] = bytes(4 * SIDE * SIDE)
    count = rng.choice((1, 5, 12)) if number is None else (TILE_COUNT, 40, 2, 20)[number % 4]
    cells = rng.sample(range(SIDE * SIDE), count)
    if count > 2:
        cells[:4] = 0, SIDE - 1, SIDE * (SIDE - 1), SIDE * SIDE - 1  # os quatro cantos do mapa
        cells = list(dict.fromkeys(cells))
    tiles = [TILES + TILE_SIZE * i for i in rng.sample(range(TILE_COUNT), len(cells))]
    total = 0
    for cell, at in zip(cells, tiles):
        put(GRID + 4 * cell, "I", at)
        put(at, "496h", *(rng.randrange(-0x8000, 0x8000) for _ in range(496)))
        n = rng.choice((0, 1, 2, 30, 31))
        for i in range(31):
            put(at + 32 * i + 6, "h", 0x80)
            put(at + 32 * i + 14, "h", 0)
        low = max(-0x8000, min(0x7000, int(height + rng.choice((-900, -480, -200, 0, 300)))))
        put(at + 0x3E0, "4I", 0x11000000, 0, 0, 0x1400079E)
        put(at + 0x3F4, "2h2i", low, low + rng.randrange(200), n, 0)
        total += n
    put(SPRITES, "i", 0 if number == EMPTY else max(total, 1))
    for i in range(16):
        out = 0 if chance(.4) else rng.choice(tiles) + 32 * rng.randrange(31) + 16
        size = rng.uniform(0, 40)
        put(WAVES + WAVE_SIZE * i, "b3xIhhff", rng.choice((1, 2, 2, 3)), out, rng.randrange(-0x8000, 0x8000), 0, size,
            size + rng.choice((-1, .1, .3, .7, 50)))
    put(FADING_TILE, "I", 0)
    if number is None:
        return
    # O volume de desenho: planos que cortam o mapa em lugares diferentes, ou que o deixam todo dentro.
    put(PROJECTION, "16f", *(rng.uniform(-900, 900) for _ in range(16)))
    for i in range(6):
        normal = [rng.uniform(-1, 1), rng.uniform(-1, 1), rng.choice((0.0, rng.uniform(-1, 1)))]
        if i == 5:
            normal = [0.0, 0.0, rng.choice((-1.0, 1.0))]
        middle = [rng.uniform(-3000, 3000), rng.uniform(-3000, 3000), height - 240]
        reach = 1e6 if number % 3 == 0 else 100.0 if i == 5 else rng.uniform(1000, 9000)
        put(PLANES + 16 * i, "4f", *normal, reach - sum(a * b for a, b in zip(normal, middle)))
        if number == ABOVE:  # nenhum grupo passa no corte, embora haja blocos mais altos que passariam sozinhos
            normal = [0.0, 0.0, 1.0]
            put(PLANES + 16 * i, "4f", *normal, -(height + 100))
        put(CORNERS + 3 * i, "3b", *(int(v >= 0) for v in normal))
    # O que some: um sprite marcado perde opacidade até sair do bloco.
    mode = number // 3 % 4
    chosen = [rng.choice(tiles[:2])] if mode == 1 else tiles[:3]
    for order, at in enumerate(chosen if mode else ()):
        n = rng.choice((1, 2, 5, 31)) if mode != 3 else 31
        marked = rng.choice((0, n // 2, n - 1))
        # Com 45 sumindo, nada muda; a partir de 46, o bloco com mais deles é o escolhido.
        fading = {1: rng.choice((1, 3)), 2: 0, 3: (20, 15, 10 + number % 2)[order]}[mode]
        if number in (TIED, CHOSEN):
            fading = ((16, 16, 14) if number == TIED else (10, 20, 17))[order]
        put(at + 0x3F8, "2i", n, fading)
        if mode == 1 and number % 2 or mode == 3:
            for i in range(marked, n):
                put(at + 32 * i + 14, "h", rng.choice((1, 2, -1)))
                put(at + 32 * i + 6, "h", rng.choice((3, 4, 7, 11)))
    if mode in (1, 2) or number == CHOSEN:
        put(FADING_TILE, "I", chosen[0])


def missing(elf, code):
    """As instruções da tarefa que não rodaram, fora as que não rodam nunca e os `nop` de alinhamento."""
    return [f"0x{at:08X}" for start, end in CODE for at in range(start, end, 4)
            if at not in code and word(elf, at) and not any(a <= at < b for a, b in UNREACHABLE)]


class Floor:
    def __init__(self, ram, watched=False):
        """`watched`: anota em `code` as instruções da tarefa que rodaram."""
        self.ram, self.watched, self.code, self.first = ram, watched, set(), word(ram, DRAWN)

    def drawn(self):
        """Quantas vezes o chão foi desenhado."""
        return word(self.ram, DRAWN) - self.first

    def cells(self):
        """(célula, endereço do bloco) de cada célula com sprites."""
        return [(i, at) for i, at in enumerate(struct.unpack_from(f"<{SIDE * SIDE}I", self.ram, GRID)) if at]

    def tile(self):
        at = word(self.ram, FADING_TILE)
        return (at - TILES) // TILE_SIZE if at else -1

    def waves(self):
        """(tipo, onde escreve nos blocos ou -1, ângulo, tamanho e fim em bits) de cada onda."""
        for i in range(16):
            kind, out, angle, size, end = struct.unpack_from("<b3xIhxxii", self.ram, WAVES + WAVE_SIZE * i)
            yield kind, out - TILES if out else -1, angle, size, end

    def text(self):
        """Como read_floor."""
        ram, cells = self.ram, self.cells()
        out = [struct.unpack_from("<b", ram, ON)[0], *(value(ram, at, "i") for at in (SPRITES, DRAWN, KEEP, READY))]
        out += [*struct.unpack_from("<4i", ram, ZBUF), value(ram, CACHE, "i"), value(ram, CACHE + 0xC, "i"), len(cells)]
        for cell, at in cells:
            out += [cell, (at - TILES) // TILE_SIZE, ram[at:at + TILE_SIZE].hex()]
        out += [self.tile(), *(v for wave in self.waves() for v in wave)]
        return " ".join(map(str, out))

    def hook(self, machine):
        if self.watched:
            effects.watch(machine, CODE, self.code)

    def state(self):
        """Como print_floor."""
        ram, cells = self.ram, self.cells()
        out = ["chao", *(value(ram, at, "i") for at in (SPRITES, DRAWN, READY)),
               f"{value(ram, CACHE, 'i')},{word(ram, CACHE + 0xC)}", len(cells),
               fnv(b"".join(ram[at:at + TILE_SIZE] for _, at in cells)), self.tile()]
        out += [f"{at},{size & 0xFFFFFFFF}" for _, at, _, size, _ in self.waves()]
        return " ".join(map(str, out))
