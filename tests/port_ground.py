"""Altura do terreno (FUN_001b5ec0) para test_port_game: a grade de colisão de um mapa, inventada ou de um savestate."""
import struct

import ee_interp

SEARCH, HEIGHT, POINT = 0x003F8578, 0x001B5EC0, 0x01FC4000
CELL, PIECE = 160, 0x24
CELLS, LISTS, PIECES, MAPS = 0x01B00000, 0x01B01000, 0x01B10000, 0x01B20000


def word(ram, address):
    return struct.unpack_from("<I", ram, address)[0]


def put_random_ground(ram, rng, map_at, centre):
    """Peças em volta de `centre`, giradas, espelhadas ou desligadas, com alturas sorteadas."""
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    width, height, count = rng.randrange(2, 7), rng.randrange(2, 7), rng.randrange(6, 14)
    corner = [int(centre[k] // CELL) - rng.randrange(1, 4) for k in range(2)]
    lists = [[] for _ in range(width * height)]
    for i in range(count):
        size, at = [rng.randrange(30, 60) for _ in range(2)], MAPS + 0x2000 * i
        low = [-(v // 2) for v in size]
        heights = [rng.randrange(-400, 400) << 4 | rng.randrange(16) for _ in range(size[0] * size[1])]
        put(at + 0x40, "4i2h", *low, *size, min(heights) >> 4, max(heights) >> 4)
        put(at + 0x54, f"{len(heights)}h", *heights)
        x, y = (int(centre[k] + rng.uniform(-200, 200)) for k in range(2))
        box = [max(-32768, min(32767, v)) for v in (x - 170, y - 170, x + 170, y + 170)]
        cosine, sine = rng.choice(((32767, 0), (0, -32767), (23170, 23170), (-30000, 13170)))
        put(PIECES + PIECE * i, "4hiIHH3i2h", *box, 0, at, rng.choice((0, 0, 1, 1, 2)), 0, x, y,
            int(centre[2]) + rng.randrange(-90, 90), cosine, sine)
        for cy in range(height):
            for cx in range(width):
                if rng.random() < 0.8:
                    lists[cy * width + cx].append(i)
    at = LISTS
    for i, members in enumerate(lists):
        put(CELLS + 4 * i, "I", at)
        put(at, f"{len(members) + 1}h", *members, -1)
        at += 2 * (len(members) + 1)
    put(map_at + 8, "4iI", *corner, width, height, CELLS)
    put(map_at + 0x20, "I", PIECES)
    put(SEARCH, "i", rng.randrange(1, 1000))


class Ground:
    def __init__(self, ram, map_at):
        self.ram, self.map, self.ran = ram, map_at, set()
        self.box = struct.unpack_from("<4i", ram, map_at + 8)
        cells, self.pieces_at = word(ram, map_at + 0x18), word(ram, map_at + 0x20)
        self.lists = []
        for i in range(self.box[2] * self.box[3]):
            at, members = word(ram, cells + 4 * i), []
            while (number := struct.unpack_from("<h", ram, at)[0]) != -1:
                members.append(number)
                at += 2
            self.lists.append(members)
        self.pieces = max((n for members in self.lists for n in members), default=-1) + 1
        self.used = sorted({n for members in self.lists for n in members})
        self.maps = sorted({word(ram, self.piece(n) + 0xC) for n in self.used} - {0})

    def piece(self, number):
        return self.pieces_at + PIECE * number

    def text(self):
        """O que read_ground lê."""
        ram = self.ram
        out = [struct.unpack_from("<i", ram, SEARCH)[0], *self.box, len(self.maps)]
        for at in self.maps:
            size = 0x14 + 2 * word(ram, at + 0x48) * word(ram, at + 0x4C)
            out += [size, ram[at + 0x40:at + 0x40 + size].hex()]
        numbers, used = {at: i for i, at in enumerate(self.maps)}, set(self.used)
        out.append(self.pieces)
        for i in range(self.pieces):
            data = ram[self.piece(i):self.piece(i) + PIECE]
            out += [data.hex(), numbers.get(word(data, 0xC), -1) if i in used else -1]
        return out + [v for members in self.lists for v in (len(members), *members)]

    def state(self):
        """Como print_ground."""
        value = 0x811C9DC5
        for i in range(self.pieces):
            value = (value ^ word(self.ram, self.piece(i) + 8)) * 0x01000193 & 0xFFFFFFFF
        return f"chao {struct.unpack_from('<i', self.ram, SEARCH)[0]} {value}"

    def points(self, rng, count):
        """(x, y, z, raio): dentro das peças, perto delas, na borda da grade e em qualquer lugar dela."""
        out = []
        for _ in range(count):
            if self.used and rng.random() < 0.85:
                low_x, low_y, high_x, high_y = struct.unpack_from("<4h", self.ram, self.piece(rng.choice(self.used)))
                x, y = rng.uniform(low_x - 20, high_x + 20), rng.uniform(low_y - 20, high_y + 20)
            else:
                x, y = (CELL * (self.box[k] + rng.uniform(-1, self.box[k + 2] + 1)) for k in range(2))
            if rng.random() < 0.15:  # a busca começa fora da grade e entra nela
                edge = CELL * (self.box[0] + rng.choice((0, self.box[2]))) + rng.uniform(-6, 6)
                x, y = (edge, y) if rng.random() < 0.5 else (x, CELL * (self.box[1] + rng.choice((0, self.box[3]))) + rng.uniform(-6, 6))
            out.append((x, y, rng.uniform(-500, 500), rng.choice((4.0, 6.0, 12.0))))
        return out

    def heights(self, machine, points, gp):
        """As do código original, em bits."""
        for x, y, z, radius in points:
            struct.pack_into("<3f", self.ram, POINT, x, y, z)
            machine.call(HEIGHT, self.map, POINT, gp=gp, floats=struct.unpack("<I", struct.pack("<f", radius)))
            yield machine.f0

    def hook(self, machine):
        """Roda o original e anota se havia chão no ponto."""
        def run(*arguments):
            registers, floats = machine.registers, machine.fregs
            del machine.hooks[HEIGHT]
            try:
                machine.call(HEIGHT, *arguments, gp=registers[28] & 0xFFFFFFFF, stack=registers[29] & 0xFFFFFFFF,
                             floats=floats[12:13])
            finally:
                machine.hooks[HEIGHT] = run
            floats[0] = machine.f0
            self.ran.add("sem chão" if ee_interp.float_of(machine.f0) == -1000000 else "chão")
        machine.hooks[HEIGHT] = run
