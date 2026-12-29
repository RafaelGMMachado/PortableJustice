"""A tarefa "flashPlayerDraw" (FUN_0032fc70), que desenha os filmes Flash dos menus, para test_port_game."""
import random
import struct
from pathlib import Path

import ee_interp
import port_flash_commands
import port_models
import port_poses
from port_flash_movies import Movies, half, word
from port_particle_draw import watch

TASK, MOVIE, MOVIE_OPEN, SCROLL, SCROLL_ON, MODE = 0x0032FC70, 0x003FA164, 0x003FA160, 0x004C2200, 0x003FA1B4, 0x003FA818
MOVIES = (0x003FA158, 0x003FA15C, MOVIE_OPEN, MOVIE)  # o da pausa, o das legendas (hipótese), o dos menus e o que está na tela
FONT, GLOW = 0x003F7580, 0x003FAC20
FROM_WIDE, TO_WIDE = 0x00344A48, 0x00344878  # __floatdisf e __fixsfdi
STEP_CAPE, HERO_MATRIX = 0x00319DD0, 0x00259510
PLAYERS, PLAYER_SIZE = 0x006C2D60, 0xB8
EIGHT = tuple(range(0, 32, 4))
# Na ordem de kGlobals, em port/game/flash_draw.cpp: endereço, tamanho e onde estão os ponteiros.
GLOBALS = ((0x003FA0F8, 2), (0x003FA110, 4), (0x003FA114, 4), (0x003FA170, 4), (0x003FC018, 4), (0x003FC01C, 4), (0x003FC014, 4),
           (0x006D18A8, 16), (0x006D18B8, 24), (0x003AA4B0, 0x24), (0x003FAAF4, 4), (0x003FA220, 4), (0x003F72E0, 4), (0x006D54D0, 0x80), (SCROLL, 0x5C),
           (0x003F8038, 8), (0x003F8058, 4), (0x003F8064, 4), (0x003F8040, 8), (0x003F8048, 8), (0x003F8060, 4), (0x003F8068, 4),
           (0x003FB1C4, 2), (0x003FB1C6, 1), (0x0069DE10, 24), (0x0069DE50, 16),
           (0x004BFFC0, 64), (0x004C0000, 32), (0x004C0100, 32), (0x004C0030, 16), (0x003F6E20, 4),
           (0x004C0060, 32), (0x004C0080, 32), (0x004C00A0, 32), (0x004C00C0, 32), (0x004C00E0, 32),
           (0x003FA948, 4), (0x003A57E0, 0x200), (0x003FAF10, 4), (0x005760A0, 0x34))
# O estado que só a tarefa "flashPlayerRun" usa, na ordem de g_blocks, em port/game/flash_run.cpp. O botão responde em ANSWER.
ANSWER = 0x006D1878
RUN = ((0x003FAB5C, 4), (0x003FAB38, 4), (0x003FAB34, 4), (0x003F6ED4, 4), (0x003FBFF8, 8), (0x003FBFC0, 4), (ANSWER, 0x30, (0x2C,)), (0x003FA1F0, 2),
       (0x003FA100, 4), (0x003FA104, 4), (0x00572870, 16),
       (0x003FBF54, 4))  # e a hora em que o relógio partiu
ARRAYS = ((0x006D18D0, 128 * 0x44), (0x0069DDC0, 2 * 0x28), (0x004BFD80, 8 * 0x28))
BLENDS = [0x0069DDC0 + 0x28 * i for i in range(2)] + [0x004BFD80 + 0x28 * i for i in range(8)]
MODELS, ACCESSORIES, CAPES = (0x004C0060,), (0x004C00A0, 0x003F8040), 0x004C00E0
CAPE_SIZE, STREAM_BYTES = 0x3D4, 0x8000


class FlashDraw(Movies):
    def __init__(self, ram, draw, world, numbers, watched=False, invented=None):
        """`draw`: a HUD Draw, que entrega os blocos de memória. `numbers`: endereço do objeto -> número. Vem antes dos textos dos dois.
        `watched`: anota em `code` o que rodou. `invented`: o sorteio de um caso inventado."""
        self.invented, self.glow = invented, [word(ram, GLOW)] if word(ram, GLOW) else []
        super().__init__(ram, draw)
        self.models, self.watched, self.code = world.models, watched, set()
        self.numbers, self.actors, self.resources = numbers, [], set()
        self.matrix, self.shown = [0.0] * 12, word(ram, MOVIE) != 0
        port_flash_commands.add_state(self, alone=False)
        if word(ram, FONT):
            draw.add_font(word(ram, FONT))
        for at in MOVIES:
            self.movies(word(ram, at))
        if invented or self.shown and word(ram, SCROLL_ON):  # nos casos inventados, outra tarefa pode ligá-lo
            self.scroll()
        if self.shown and ram[MODE] in (1, 3):
            self.characters()

    def scroll(self):
        ram, line = self.ram, word(self.ram, SCROLL)
        while line:
            self.add(line, 0x10, (0, 4, 0xC))
            self.text_block(word(ram, line), 2), self.text_block(word(ram, line + 4), 2)
            line = word(ram, line + 0xC)
        self.draw.add_font(word(ram, SCROLL + 0x58))

    # --- os personagens --------------------------------------------------------------------------------------
    def characters(self):
        ram = self.ram
        for table in (MODELS if ram[MODE] == 1 else ()) + ACCESSORIES:
            for i in range(8 if table < 0x004D0000 and table != 0x003F8040 else 2):
                self.model(word(ram, table + 4 * i))
        if ram[MODE] == 1:
            for i in range(8):
                self.cape(word(ram, CAPES + 4 * i))
        else:
            for player in range(2):
                at = PLAYERS + PLAYER_SIZE * player
                actor = word(ram, at + 0x6C)
                if actor in self.numbers and all(a != actor for a, _ in self.actors):
                    self.actors.append((actor, player))
                    self.model(word(ram, actor + 0x77C))
                    self.cape(word(ram, actor + 0x49C))
        # As animações de outra tela são restos: a memória delas já é de outro.
        used = [BLENDS[2 + i] for i in range(8) if word(ram, MODELS[0] + 4 * i)] if ram[MODE] == 1 else BLENDS[word(ram, 0x003F8064) & 1:][:1]
        for at in used:
            self.animation(word(ram, at + 8))
        if self.models.states is None:
            self.models.states = port_poses.States(ram, self.slot_number)
        states = self.models.states
        states.owner_number = self.slot_number
        self.keys = [(at, word(ram, at + 0x14), word(ram, at)) for at in states.items]
        for _, owner, _ in self.keys:
            if owner and self.slot_number(owner) < 0 and not any(at <= owner < at + 0x28 for at in BLENDS):
                self.draw.add(owner, 0x20)
        self.draw.poses = [(at, 0, i) for at, i in self.models.poses.items()] + [(at, 1, i) for i, at in enumerate(states.items)]
        self.draw.poses += [(self.models.resources[i], 2, i) for i in self.resources]
        # A matriz de quem veste a capa, dada pelos métodos do herói no começo do caso.
        if self.invented:
            self.matrix = [self.invented.uniform(-2, 2) for _ in range(12)]
        for actor, _ in self.actors[:0 if self.invented else 1]:
            machine = ee_interp.Machine(bytearray(ram))
            machine.call(HERO_MATRIX, actor, 0x01DB0000, gp=0x003FECF0)
            self.matrix = struct.unpack_from("<12f", machine.ram, 0x01DB0000)

    @staticmethod
    def slot_number(at):
        number = (at - 8 - port_models.POOLS) // port_models.POOL_SIZE if at else -1
        return number if 0 <= number < port_models.POOL_COUNT else -1

    def animation(self, at):
        if at and self.models.resource(at) >= 0:
            self.resources.add(self.models.resource(at))
        elif at:
            ram = self.ram
            self.add(at, 0x50, (0xC, 0x10, 8, 0x34, 0x38))
            for k in (8, 0xC, 0x10):
                if word(ram, at + k):
                    self.draw.add(word(ram, at + k), STREAM_BYTES)
            if word(ram, at + 0x38):
                self.draw.add(word(ram, at + 0x38), 0x1000)

    def model(self, at):
        """O começo do arquivo: cabeçalho, encaixes, cápsulas e a lista de pontos, que é o que se lê daqui."""
        if at:
            ram, end = self.ram, at + 16 * half(self.ram, at + 0x5C) + 18 * 0x34
            if half(ram, at + 0x60):
                end = max(end, at + 16 * half(ram, at + 0x60) + 0x4000)
            self.draw.add(at, max(end, at + 16 * half(ram, at + 0x5E) + 0x400) - at)

    def cape(self, at):
        if at:
            ram = self.ram
            self.add(at, CAPE_SIZE, (0x39C, 0x3A0, 0x3A4, 0x3D0))
            self.add(word(ram, at + 0x39C), 0x30 * word(ram, at + 0x3A8))

    # --- o caso, o original e o estado -----------------------------------------------------------------------
    def text(self):
        """Como read_flash_draw."""
        ram = self.ram
        out = [bytes(ram[at:at + size]).hex() for at, size in (*GLOBALS, *ARRAYS)]
        signed = lambda at: struct.unpack_from("<i", ram, at)[0]
        blends = [(number, word(ram, at + 0x610)) for at, number in self.models.poses.items()] if self.draw.poses else []
        blends = [(number, owner) for number, owner in blends if owner and not 0 <= owner - port_models.POOLS < 0x30 * 64]
        out += [len(blends), *(v for pair in blends for v in pair)]
        keys = [(i, owner, stream) for i, (_, owner, stream) in enumerate(self.keys) if self.slot_number(owner) < 0] if self.draw.poses else []
        out += [len(keys), *(v for row in keys for v in row)]
        out += [signed(GLOW), len(self.actors)]
        for at, player in self.actors:
            out += [self.numbers[at], *(word(ram, at + k) for k in (0x49C, 0x77C, 0x780)), signed(at + 0x64), signed(at + 0x494),
                    player, signed(PLAYERS + PLAYER_SIZE * player)]
        run = [bytes(ram[at:at + size]).hex() for at, size, *_ in RUN]
        return " ".join(map(str, [*out, *struct.unpack("<12i", struct.pack("<12f", *self.matrix)), *run]))

    def hook(self, machine, note):
        hooks, signed = machine.hooks, lambda v: ee_interp.signed(v, 32)

        def step_cape(cape, motion, *_):
            data = bytes(machine.ram[motion:motion + 48]) if motion and motion < 0x70000000 else \
                bytes(machine.pad[motion - 0x70000000:][:48]) if motion else None
            note(",".join(map(str, [f"capa{cape}", *port_flash_commands.cape_sizes(machine.ram, cape), port_poses.pose_hash(data) if data else 0, *machine.fregs[12:15]])))

        def hero_matrix(actor, to, *_):
            note(f"heroi{self.numbers[actor]}")
            memory, at = self.draw.where(machine, to)
            struct.pack_into("<12f", memory, at, *self.matrix)

        hooks[STEP_CAPE], hooks[HERO_MATRIX] = step_cape, hero_matrix
        # Da libgcc, nativas no port e conferidas em wide_conversions; aqui, sem as contas em double, que levam tempo.
        def to_wide(*_):
            return int(ee_interp.float_of(machine.fregs[12]))

        def from_wide(*_):
            value = ee_interp.signed(machine.registers[4], 64)
            machine.fregs[0] = struct.unpack("<I", struct.pack("<f", value))[0]

        hooks[TO_WIDE], hooks[FROM_WIDE] = to_wide, from_wide
        self.hook_movies(machine, note)
        if self.watched:
            watch(machine, CODE, self.code)

    def state(self):
        """Como print_flash_draw."""
        ram = self.ram
        dump = lambda ranges: [bytes(ram[at:at + size]).hex() for at, size in ranges]
        actors = [f"{self.numbers[at]},{struct.unpack_from('<h', ram, at + 4)[0]},{word(ram, at + 0x494)}" for at, _ in self.actors]
        blocks = [f"{at},{port_poses.pose_hash(bytes(ram[at:at + size]))}" for at, size, _, compared in self.draw.merged() if compared]
        return "\n".join([" ".join(["filme", *dump(GLOBALS)]), " ".join(["vetores", *dump(ARRAYS), *actors]), " ".join(["blocos", *blocks]), " ".join(["corrida", *dump([block[:2] for block in RUN])])])


# As funções que só esta tarefa usa, e as dos textos que ela divide com a HUD Draw.
FUNCTIONS = """0032fc70 00118980 0032f5e0 0032a618 00332ab8 00328aa0 00329640 00327c50 00327c80 003297d0 00327dd0 0033b300 0033b488 00327af8
003296c0 00327cc0 0032a780 0033d030 0019c268 0019c1f0 003276b0 0033d068 0033cd30 0033f598 00327928 0032a688 0032a710 00332828 00335298
003285b0 00335240 0033d008 00335160 0033f5b8 0033b238 0033f8d0 0033ccc8 0033cb80 0033f9d0 00329810 00326fb8 003280d8 00330aa0 0033fbc0
00327f90 00328038 0033f940 00327e28 00327e88 00327ee8 00327f48 0033ebb0 00148758 00148788 0014f2e8 0014eaa0 0014f668 0014f4b0 0014ed48
0014f040 0014dcb0 001a6b40 0010f958 00172c30 00172ac0 00106c80 00143570 0017e048 001a6818 00180d48 0017d9b0 00180e30 00180e10 00180d78
00180de0 00181338 00107ef8 001085e0 00104f40 001430c8 00142708 001c8d90 00143018 00112eb0 00180f88 0017e2c0 0017e1f0 00112d58 00112e40
00112f30 00112f88 001481d0"""


def ranges(functions):
    table = Path(__file__).resolve().parents[1] / "decomp" / "src" / "functions.tsv"
    names = {f"FUN_{name}" for name in functions.split()}  # na tabela, algumas são func_ e com maiúsculas
    rows = [line.split("\t") for line in table.read_text(encoding="utf-8").splitlines()]
    found = {name: (int(row[1], 16), int(row[2], 16)) for row in rows if (name := f"FUN_{row[0][-8:].lower()}") in names}
    assert found.keys() == names, names - found.keys()
    return tuple(sorted(found.values()))


CODE = ranges(FUNCTIONS)
# O que esta tarefa não alcança: (início, fim).
UNREACHABLE = (
    (0x0014EC6C, 0x0014EC7C), (0x0014EEF4, 0x0014EF04), (0x0014F420, 0x0014F430), (0x0014F5DC, 0x0014F5EC),
    (0x0014F794, 0x0014F7A4),  # quebra de linha dentro do texto: a FUN_0033ebb0 já entrega linha por linha
    (0x0014EC10, 0x0014EC14), (0x0014ECB4, 0x0014ECB8), (0x0014EE98, 0x0014EE9C), (0x0014EF3C, 0x0014EF40),  # texto de 100000 letras
    (0x00172B50, 0x00172B54),  # sqrtf da biblioteca, só para número negativo
    (0x00112FAC, 0x00112FC8),  # capa com 2^31 pontos
    (0x0032A798, 0x0032A7A0),  # a FUN_0032a618 sempre deixa os dois ponteiros diferentes
    (0x0033FB30, 0x0033FB34),  # recorte ligado sem retângulo: é um campo da própria forma
    (0x0033FCA4, 0x0033FCA8), (0x0033FCC4, 0x0033FCE4),  # outro tipo de pacote: a mesma função acaba de escrever o tipo 1
    # Parâmetros que ela sempre passa iguais: sem peças escondidas, com animação e sem os retornos opcionais.
    (0x00107F28, 0x00107F38), (0x0017D9CC, 0x0017DA14), (0x0017E0E8, 0x0017E0F4), (0x0017E264, 0x0017E270), (0x0017E294, 0x0017E2A0),
    (0x0017E39C, 0x0017E3C8), (0x00180D50, 0x00180D58), (0x00180DB4, 0x00180DE0), (0x0018104C, 0x00181050), (0x00181058, 0x00181068),
    (0x00181164, 0x00181170), (0x001811EC, 0x00181204), (0x0018120C, 0x00181268), (0x00181390, 0x001813B4),
    (0x001A6C30, 0x001A6C3C), (0x001A6C78, 0x001A6CA4),  # tela de 720 linhas: a FUN_0031c488 devolve sempre 448
    # Cor nula: a FUN_00328aa0 sempre passa uma.
    (0x003270CC, 0x00327108), (0x0032772C, 0x00327730), (0x00328038, 0x003280C0), (0x003280E4, 0x003280F8), (0x00328180, 0x0032818C),
    # Testes repetidos do compilador: a mesma condição já foi vista logo antes.
    (0x00328CC0, 0x00328CC4), (0x00328D28, 0x00328D2C), (0x00332998, 0x0033299C), (0x0033CC50, 0x0033CC54), (0x0033EF14, 0x0033EF18), (0x0033F14C, 0x0033F150),
    (0x0033F16C, 0x0033F170),
)


def missing(elf, code, places=CODE, unreachable=UNREACHABLE):
    """As instruções da tarefa que não rodaram, fora os `nop` de alinhamento."""
    return [f"0x{at:08X}" for start, end in places for at in range(start, end, 4)
            if at not in code and word(elf, at) and not any(a <= at < b for a, b in unreachable)]


def wide_conversions(elf, count, gp):
    """As conversões entre float e inteiro de 64 bits: o texto do comando "conversoes" e o que o original dá."""
    rng, text, want = random.Random(11), [count], []
    machine = ee_interp.Machine(bytearray(elf))
    for i in range(count):
        size = rng.randrange(64)
        integer = rng.getrandbits(size) if size else 0
        if i % 4 == 0 and size > 26:  # perto do meio entre dois floats
            integer = (rng.getrandbits(24) | 1 << 23) << size - 24 | (1 << size - 25) + rng.choice((-1, 0, 0, 1))
        integer = max(-1 << 63, min((1 << 63) - 1, integer * rng.choice((1, -1))))
        number = struct.unpack("<i", struct.pack("<f", rng.choice((rng.uniform(-300, 300), rng.uniform(-1, 1), float(integer), 0.0, 255.0, 256.0))))[0]
        text += [ee_interp.signed(integer, 32), ee_interp.signed(integer >> 32, 32), number]
        machine.call(FROM_WIDE, integer, gp=gp, wide=True)
        bits = machine.f0
        machine.call(TO_WIDE, gp=gp, floats=(number & 0xFFFFFFFF,))
        want.append(f"{bits} {machine.v0}")
    return " ".join(map(str, text)), want
