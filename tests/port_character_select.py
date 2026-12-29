"""A tarefa "characterSelectRunTask" (FUN_00110150), da tela de escolha de personagem, para test_port_game."""
import random
import struct

import ee_interp
from port_particle_draw import watch

TASK, NEW = 0x00110150, 0x0017C778
EXISTS, OPENED, SHOWN, CHOSEN, TURN, SPIN = 0x003FA934, 0x003FA938, 0x003F6E10, 0x003FA940, 0x003FA94C, 0x004C0020
PLAYERS = 0x003FABF0
MOVIE, REST = 0x003FA160, (0x003FA19C, 0x003FA1B4, 0x003F7880, 0x003F7C00, 0x003FAB48)
MOVIE_AT = 0x01DA3800  # do filme que a tarefa abre; livre nos casos inventados e nunca usado nos savestates
CODE = ((TASK, 0x00110318), (0x0032FCB8, 0x0032FE50))
UNREACHABLE = ((0x0032FD3C, 0x0032FD9C), (0x0032FDEC, 0x0032FDFC))  # o filme do menu principal, que não vem desta tarefa
OPENING = [f"0x{at:08X}" for at in range(0x0011018C, 0x001101AC, 4)]  # abrir o filme, que o quadro inteiro confere


def number(ram, address):
    return struct.unpack_from("<i", ram, address)[0]


class CharacterSelect:
    def __init__(self, ram, invented=None):
        """`invented`: o número do caso inventado."""
        self.ram, self.code, self.watched = ram, set(), invented is not None
        if invented is not None:
            rng = random.Random(invented)
            put = lambda at, form, *values: struct.pack_into("<" + form, ram, at, *values)
            put(EXISTS, "i", rng.random() < .9)
            put(OPENED, "i", rng.random() < .4)
            # Fora de "1 jogador", os dois giram, cada um com o seu controle.
            both = number(ram, PLAYERS) != 1
            put(EXISTS, "i", both or number(ram, EXISTS))
            put(CHOSEN, "2i", *(rng.choice((0, 1) if both else (0, 0, 1, 2, 3)) for _ in range(2)))
            put(SHOWN, "i", rng.choice((2, 4, 4) if both else (2, 4, 7, 8)))
            put(TURN, "i", rng.randrange(2))
            put(SPIN, "8H", *(rng.choice((0, 0xFFF0, rng.randrange(0x10000))) for _ in range(8)))
            put(MOVIE, "I", rng.choice((0, 0, 0x01234560)))
            for address in REST:
                put(address, "i", rng.choice((0, 0, 1, 5)))
            put(MOVIE_AT, "i", 0x5555)

    def text(self):
        ram = self.ram
        chosen = struct.unpack_from("<2i", ram, CHOSEN)
        return " ".join(map(str, [number(ram, EXISTS), number(ram, OPENED), number(ram, SHOWN), *chosen, number(ram, TURN),
                                  *struct.unpack_from("<8H", ram, SPIN), number(ram, MOVIE), MOVIE_AT, *(number(ram, at) for at in REST)]))

    def hook(self, machine):
        allocate = machine.hooks.get(0x0017C390)

        def new(size, *_):
            if size == 4:
                return MOVIE_AT
            assert allocate, "alocação sem dono"
            return allocate(size, 0, 0, 0)

        machine.hooks[NEW] = new
        if self.watched:
            watch(machine, CODE, self.code)

    def state(self):
        ram, movie = self.ram, number(self.ram, MOVIE)
        return " ".join(map(str, ["escolha", number(ram, OPENED), movie, number(ram, MOVIE_AT) if movie == MOVIE_AT else 0,
                                  *struct.unpack_from("<8H", ram, SPIN), *(number(ram, at) for at in REST[:4])]))


def spins(elf, count, gp):
    """Casos só do giro: o texto do comando "escolha", o que o original faz e as instruções que rodaram."""
    rng, text, want, code = random.Random(7), [count], [], set()
    edge = struct.unpack("<f", bytes.fromhex("0ad7233d"))[0]  # a zona morta, 0,04
    around = [struct.unpack("<f", struct.pack("<I", 0x3D23D70A + k))[0] for k in (-1, 0, 1)]
    for i in range(count):
        ram = bytearray(elf)
        case = CharacterSelect(ram, i)
        put = lambda at, form, *values: struct.pack_into("<" + form, ram, at, *values)
        put(EXISTS, "i", rng.random() < .9)
        put(OPENED, "i", 1)
        put(CHOSEN, "2i", rng.randrange(4), rng.randrange(4))
        players, pads = rng.choice((1, 1, 2, 2, 0)), [rng.randrange(2) for _ in range(4)]
        sticks = [rng.choice((0.0, edge, *around, 1.0, -1.0, rng.uniform(-1, 1), rng.uniform(-.1, .1))) * rng.choice((1, -1)) for _ in range(2)]
        put(PLAYERS, "i", players)
        put(0x003FB1C8, "4b", *pads)
        for k, value in enumerate(sticks):
            put(0x005ECA50 + 0x38 * k + 0x20, "f", value)
        text += [case.text(), players, *pads, *struct.unpack("<2i", struct.pack("<2f", *sticks))]
        machine = ee_interp.Machine(ram)
        watch(machine, CODE, code)
        machine.call(TASK, gp=gp)
        want.append(case.state())
    return " ".join(map(str, text)), want, code


def missing(elf, code):
    """As instruções da tarefa que não rodaram, fora as do menu principal e os `nop` de alinhamento."""
    return [f"0x{at:08X}" for start, end in CODE for at in range(start, end, 4)
            if at not in code and number(elf, at) and not any(a <= at < b for a, b in UNREACHABLE)]
