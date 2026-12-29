"""A tarefa "flashPlayerRun" (FUN_0032fb58) contra o código original, sobre filmes que o jogo abriu e iniciou, para test_port_flash."""
import random
import struct

import ee_interp
import port_flash_commands as commands
import port_flash_draw
import port_flash_files as files
import port_flash_scripts
import soft_doubles
from port_flash_frame import FRAMES, GP, MOVIE, STOPPED, Endless
from port_flash_load import COMPLAINT, LIST, LoadRun, complain
from port_flash_movies import RELEASE, word

TASK, START, STOP, CLOSE = 0x0032FB58, 0x0032F710, 0x0032F6C0, 0x0032FB00
POKE, RUN, BEGIN, HALT, FINISH = range(4, 9)  # depois das ações de port_flash_load
# Além das de port_flash_draw.RUN, as que no quadro inteiro vêm com as outras tarefas.
SHARED = ((0x003FA170, 4), (0x003FA934, 4), (0x003FA938, 4), (0x003FA19C, 4), (0x003F7880, 4), (0x003FA160, 4, (0,)), (MOVIE, 4, (0,)), (0x003FA158, 4, (0,)),
          (STOPPED, 4), (0x003F78BF, 1), (0x003F7D90, 1), (0x003F8534, 1), (0x003F7870, 4), (0x003F6E08, 4), (0x003F8054, 1), (0x003F7E90, 1),
          (0x003FAC48, 4), (FRAMES, 4), (0x003FAC4C, 4))
MODE, PLAYERS, ACTIVE, HERO, ORDER, SCREEN_OWNER, SHARED_SCREEN = 0x003FA818, 0x003FABF0, 0x003FA174, 0x003FA0FC, 0x003FB1C8, 0x003FA230, 0x003F798C
VIDEO, LOADING, SCROLL, PADS, PAD_SIZE = 0x003FAB40, 0x003FA234, 0x003FA1B4, 0x005ECA50, 0x38
PROPERTIES = 0x01FC9000  # de um sprite: seis números e o nome
ATEXIT = 0x00376BE0  # da biblioteca, nativa no port
CAPE_CLASS, MAIN_MENU, CHARACTER_SELECT = 0x003C6F48, 0x0014FA38, 0x00110150
# As teclas que a FUN_00329278 e a FUN_00329018 dão: as do primeiro e as do segundo jogador.
KEYS = (0x1C00, 0x1E00, 0x200, 0x400, 0xE600, 0xCA00, 0xF000, 0xC200, 0xC400, 0xF200, 0xE800, 0xE400,
        0x7000, 0x6400, 0x6800, 0x6C00, 0xA600, 0x8A00, 0xB000, 0x8200, 0x8400, 0xB200, 0xA800, 0xA400)
STICKS, BUTTONS = (0x101000, 0x204000, 0x408000, 0x802000), (0x800, 0x100, 0x80, 0x40, 0x10, 0x20)
SECRET = ((0x20, 0x80, 0x40, 0x400), (0x20, 0x80, 0x40, 8))  # no jogo e no menu principal
SEEDS = 12


class Keyed(files.File):
    """Filme com um botão que responde a todas as teclas, outros a algumas, e sprites com nome, um dentro do outro."""

    def button2(self, keys=None):
        rng = self.rng
        keys = keys or rng.sample(KEYS, rng.randrange(4))
        out = struct.pack("<HBH", self.new(files.BUTTON), 0, 1 if keys else 0) + self.records(True)
        for i, key in enumerate(keys):
            out += struct.pack("<2H", i + 1 < len(keys), key) + (b"\x96\x04\0\0ab\0\x96\x04\0\0cd\0\x1D" if i % 3 == 0 else b"") + self.script()
        return files.tag(files.BUTTON2, out)

    def script(self):
        """Só o que não repete: tocar, parar, ir a um quadro, voltar um, escrever uma variável."""
        rng, out = self.rng, b""
        for _ in range(rng.randrange(1, 4)):
            out += rng.choice((b"\x96\x04\0\0ab\0\x96\x04\0\0cd\0\x1D", b"\x06", b"\x07", b"\x04", b"\x05", b"\x81" + struct.pack("<2H", 2, rng.randrange(7)), b"\x8C\x03\0oi\0", b"\x83\x09\0\0_level7\0", b"\x8B\x05\0tela\0",
                               b"\x96" + struct.pack("<H", 7) + b"\0nota\0\0" + b"\x96" + struct.pack("<H", 4) + b"\0ab\0" + b"\x1D"))
        return out + b"\0"

    actions = script

    def put_named(self, depth, number, name):
        return files.tag(files.PLACE2, struct.pack("<BHH", 0x22, depth, number) + files.text(name))

    def show(self, depth, number):
        return files.tag(files.PLACE2, struct.pack("<BHH", 2, depth, number))


def film(seed):
    rng = random.Random(seed)
    file, frames = Keyed(rng), 4
    if seed % 12 == 11:  # vazio
        return files.pack(files.tag(files.SHOW) + files.tag(files.END), 1, 30)
    body = file.things([files.BITMAP, files.SHAPE, *rng.choices((files.SHAPE2, files.EDIT, files.BUTTON2, files.SPRITE), k=4)])
    if seed % 6 == 5:  # sem nenhum botão que responda
        return files.pack(body + files.tag(files.SHOW) + files.tag(files.END), 1, 30)
    few = len(file.items) + 1
    body += file.button2(KEYS[seed % 3::3]) + file.button2(KEYS)
    last = lambda kind: max((item for item in file.items if file.kinds[item] == kind), default=999)
    button, inside = last(files.BUTTON), [last(files.SPRITE), last(files.EDIT)]
    for level in range(2):  # sprites com botão, texto e o sprite anterior dentro
        inner = file.put_named(1, inside[0], f"dentro{level}") + file.show(2, button) + file.show(3, inside[1]) + files.tag(files.SHOW)
        inner += files.tag(files.SCRIPT, b"\x83\x0D\0falta\0_level\0\x8B\x05\0tela\0\x8C\x03\0oi\0\x96\x04\0\0ab\0\x96\x04\0\0cd\0\x1D" + file.script()) + files.tag(files.SHOW) + files.tag(files.LABEL, files.text("oi")) + files.tag(files.SHOW)
        body += files.tag(files.SPRITE, struct.pack("<2H", number := file.new(files.SPRITE), 3) + inner + files.tag(files.END))
        inside[0] = number
    # Quem responde primeiro a uma tecla é o de baixo: um sprite, o botão de poucas teclas e, no fim, o de todas.
    first = file.put_named(1, inside[0], "tela") + file.show(2, few) + file.show(3, button) + file.show(4, inside[1])
    first += file.put_named(5, file.pick(files.SPRITE), "outro") + file.put_named(6, inside[0], "mais") + file.put_named(11, inside[0], "quarto") + file.show(7, inside[0]) + file.show(8, 999)
    first += file.show(9, inside[1])
    # Um botão cujo desenho é um sprite, que anda enquanto o botão aparece.
    body += files.tag(files.BUTTON2, struct.pack("<HBH", moving := file.new(files.BUTTON), 0, 0)
                      + struct.pack("<B2H", 1, inside[0], 1) + file.matrix() + file.colour_change(True)
                      + struct.pack("<B2H", 8, file.pick(files.SHAPE), 2) + file.matrix() + file.colour_change(True) + b"\0")
    first += file.show(10, moving) + (files.tag(files.LABEL, files.text("main_menu")) if seed % 4 != 2 else b"")
    body += first + files.tag(files.SHOW)
    for i in range(frames - 1):
        body += files.tag(files.REMOVE, struct.pack("<2H", inside[0], 6)) if i == 1 else b""
        body += (files.tag(files.SCRIPT, file.script()) if rng.random() < .5 else b"") + files.tag(files.SHOW)
    return files.pack(body + files.tag(files.END), frames, rng.choice((30, 25, 10)))


class TaskRun(LoadRun):
    limit = 3_000_000
    stays_stopped = True

    def __init__(self, films, seed=None, ram=None):
        """`seed`: um caso inventado, com o estado do jogo sorteado; sem ele, o estado de um savestate."""
        invented, ram = ram is None, ram or ee_interp.load_elf()
        self.rng, self.invented = random.Random(seed), invented
        if invented:
            state = port_flash_scripts.Film(ram, random.Random(seed), 0)
            commands.put_state(state)
            commands.put_settings(state)
            self.put_game(state, seed)
        super().__init__(films, ram)
        struct.pack_into("<7I", ram, PROPERTIES, *(PROPERTIES + 0x20 + 4 * i if invented and (i + seed // 2) % 2 else 0 for i in range(6)), PROPERTIES + 0x38 if seed != 3 else 0)
        struct.pack_into("<6f8s", ram, PROPERTIES + 0x20, 10.0, 20.0, 50.0, 75.0, 0.0, 100.0, b"nome\0")
        self.add(PROPERTIES, 0x40, range(0, 0x1C, 4))
        self.name = PROPERTIES + 0x38
        for block in (*port_flash_draw.RUN, *SHARED):
            self.add(*block)
        for i in range(8):
            cape = word(ram, commands.CAPES + 4 * i)
            if invented and cape:
                self.add(cape, 0x3E0, (0x39C, 0x3A0, 0x3A4, 0x3D0))
        self.scroll()

    def put_game(self, state, seed):
        """O que as saídas de cada tela desfazem: capas, texto rolante, tarefas da lista e o som de fechar."""
        ram, write, rng = state.ram, state.write, state.rng
        write(CAPE_CLASS + 0x10, "2I", 0, 0x00112D00)
        for i in range(8):
            write(commands.CAPES + 4 * i, "I", state.put(self.cape_data(rng, state)) if rng.random() < .5 else 0)
            write(commands.CHOICES + 0x60 + 4 * i, "i", rng.randrange(15)), write(0x004C0060 + 4 * i, "I", 0)
        lines = 0
        for k in range(3):
            texts = [state.string("linha", True) if (k + n) % 3 != 1 else 0 for n in range(2)]
            lines = state.put(struct.pack("<2IiI", *texts, k, lines))
        write(commands.TASKS, "IiIiIiIi", CHARACTER_SELECT, 5, 0x003D2410, 1, MAIN_MENU, 9, 0x003D2410, 0)
        write(commands.TASK_COUNT, "i", 2), write(0x003F733C, "i", rng.randrange(-1, 2))
        write(0x004C2200, "I5f", lines, 100.0, 40.0, 0.0, 0.0, 12.5), write(0x004C2200 + 0x34, "2i", 1, 1), write(0x004C2200 + 0x48, "2i", 120, 400)
        write(0x004C2200 + 0x2C, "i", 0), write(0x004C2200 + 0x3C, "i", 0)
        write(word(ram, commands.SOUND_LIST) + 4, "I", state.put(b"gen_texttip_dac.anm\0"))  # no lugar de "som_a": a busca pede ordem
        ram[commands.EPISODES:commands.EPISODES + 4] = (b"e01\0", b"\0\0\0\0")[seed % 2]
        for at in (0x003FA160, 0x003FA158):
            write(at, "I", LIST)

    @staticmethod
    def cape_data(rng, state):
        data = bytearray(0x3E0)
        struct.pack_into("<2f", data, 0x3B4, rng.uniform(1, 9), 0.0)
        struct.pack_into("<I", data, 0x39C, state.put(bytes(0x30))), struct.pack_into("<I", data, 0x3D0, CAPE_CLASS)
        return bytes(data)

    def scroll(self):
        line = word(self.ram, 0x004C2200)
        while line and self.invented:
            self.add(line, 0x10, (0, 4, 0xC))
            self.text_block(word(self.ram, line), 2), self.text_block(word(self.ram, line + 4), 2)
            line = word(self.ram, line + 0xC)

    # --- as chamadas -------------------------------------------------------------------------------------------
    def poke(self, at, value, size=4):
        return POKE, at, size, value & 0xFFFFFFFF

    def pads(self, first=(0, 0, 0), second=(0, 0, 0), connected=1):
        """Apertado, segurado e direcional de cada controle; a tecla secreta pede o L1 apertado."""
        for i, (pressed, held, combo) in enumerate((first, second)):
            at = PADS + PAD_SIZE * i
            for k, value in ((4, connected), (0xC, pressed), (0x10, held), (0x14, combo)):
                yield self.poke(at + k, value)

    def turn(self, time=2, count=1):
        """Quadros da tarefa, com o relógio andando `time` em cada um."""
        for _ in range(count):
            yield self.poke(FRAMES, word(self.ram, FRAMES) + time)
            yield RUN, 0, 0, 0

    def setting(self, mode, players=1, active=0, hero=0, owner=0, shared=0):
        for at, value, size in ((MODE, mode, 1), (PLAYERS, players, 4), (ACTIVE, active, 4), (HERO, hero, 4), (SCREEN_OWNER, owner, 4), (SHARED_SCREEN, shared, 1),
                                (VIDEO, 0, 4), (LOADING, 0, 4), (STOPPED, 0, 4), (SCROLL, 0, 4)):
            yield self.poke(at, value, size)

    def life(self, name, seed):
        """Abrir, iniciar, apertar cada tecla em cada modo, os quadros sem tecla, as sequências secretas e a saída da tela."""
        first, second, last = self.open(name), self.open(name, "_level1"), self.drop()  # os textos entram antes de o original rodar
        return self.calls(first, second, last, seed)

    def calls(self, first, second, last, seed):
        rng = self.rng
        yield from self.setting(rng.choice((0, 1, 3)))
        yield first
        if seed % 3 == 1:
            yield second
        yield from self.unusual(seed)
        yield BEGIN, rng.choice((0, 0, 1)), rng.choice((0, 0, 1)), 0
        yield from self.turn(5, 3)
        order = self.poke(ORDER, 0x0100 if seed % 2 else 0x0001, 2)
        yield order
        kinds = [(mode, players, hero, owner, shared) for mode in (0, 1, 2, 3) for players in (1, 2) for hero in (0, 1) for owner, shared in ((0, 1), (1, 0))]
        rng.shuffle(kinds)
        for mode, players, hero, owner, shared in kinds[:6]:
            yield from self.setting(mode, players, rng.choice((0, 0, 0, 1)), hero, owner, shared)
            for k in rng.sample(range(11), 5):
                one = (8, 0, 0) if k == 10 else (0, 0, STICKS[k]) if k < 4 else (0, BUTTONS[k - 4], 0)
                other = (0, 0, 0)
                yield from self.pads(*rng.choice(((one, other), (other, one))))
                yield from self.turn(rng.choice((0, 1, 2, 30)))
                if k == 10:  # e o select solto
                    yield from self.pads()
                    yield from self.turn()
        yield HALT, 0, 0, 0
        yield from self.turn()
        yield BEGIN, 0, 1, 0
        yield from self.turn(5, 2)
        yield BEGIN, 0, 0, 0  # de novo, com os filhos já criados
        for players, hero in ((1, 0), (1, 1), (2, 0)):  # o select apertado e solto, de cada herói
            yield from self.setting(rng.choice((1, 3)), players, 0, hero)
            for pressed in ((8, 0), (8, 0), (0, 0), (0, 8), (0, 8), (0, 0)):
                yield from self.pads(*((value, 0, 0) for value in (pressed if players == 2 else (sum(pressed), 0))))
                yield from self.turn()
        # O menu espera o primeiro START; as sequências; um vídeo por cima, parado ou não.
        yield from self.setting(0, 1, -1)
        for held in (0, 0x40):
            yield from self.pads((0, held, 0))
            yield from self.turn()
        yield from self.secrets(seed)
        for word_at in (0, 0x800):
            yield self.poke(VIDEO, 1)
            yield from self.pads((0, word_at, 0))
            yield from self.turn()
        yield self.poke(VIDEO, 0)
        yield self.poke(SCROLL, 1)
        for y, waiting, done, timer in ((0xC2000000, 1, 0, 0), (0x43000000, 1, 0, 0), (0xC2000000, 0, 0, 0), (0x43000000, 1, 1, 600), (0x43000000, 1, 1, 3), (0x43000000, 0, 1, 3)):
            yield self.poke(0x004C2204, y)
            yield self.poke(0x004C2234, waiting)
            yield self.poke(0x004C223C, done)
            yield self.poke(0x004C222C, timer)
            yield from self.turn()
        yield self.poke(0x004C2238, 0)
        yield from self.turn()
        yield self.poke(0x004C2238, 1)
        yield from self.leave(first, second, last, seed)

    def unusual(self, seed):
        """O que os filmes do jogo não têm e o código aceita: um sprite do arquivo já com propriedades, nome e retângulo, e um filme
        que faz parte de um sprite (é o que o faz avançar os filhos)."""
        root, *others = [sprite for sprite, _ in self.sprites_of(0)]
        if seed % 2 and others:
            for at, value in ((root + 0x4C, word(self.ram, others[0] + 0xBC)), (root + 0xC0, self.name)):
                yield 3, at, value, 1
            for i, other in enumerate(others):
                yield 3, other + 0x94, PROPERTIES, 1
                yield 3, other + 0xC0, self.name + (7 if i == 1 else 0), 1  # o segundo tem um nome vazio
                yield self.poke(word(self.ram, other + 0xBC) + 0x28, 1)
        if seed % 4 == 1:  # não recomeça depois do último quadro
            yield self.poke(root + 0x68, 0)
        if seed % 4 == 3 and others:
            yield 3, root + 0x94, PROPERTIES, 1

    def secrets(self, seed):
        for mode, keys, players in ((3, SECRET[0], 1 + seed % 2), (0, SECRET[1], 1)):
            yield from self.setting(mode, players, 0, seed % 2)
            yield from self.pads()  # soltar tudo zera a contagem
            yield from self.turn(1)
            # A sequência certa; cada tecla fora da vez; e um botão que não é dela.
            for key in (*keys, keys[1], keys[2], keys[3], keys[0], keys[0], keys[0], keys[1], keys[1], keys[0], keys[1], keys[2], keys[2], 0x800):
                yield self.poke(VIDEO, 0)  # a do menu principal toca um vídeo
                for k, value in ((0, 0), (8, 0), (0xC, 0x200 | key), (0x10, key), (0x14, 0)):
                    yield self.poke(PADS + k, value)
                    yield self.poke(PADS + PAD_SIZE + k, value if seed % 4 > 1 else 0)
                yield from self.turn(1)
        yield from self.setting(2, 2, 0, seed % 2)
        for connected, held in ((1, 4), (0, 4), (1, 0)):
            yield from self.pads((held, 0, 0), (held, 0, 0), connected)
            yield from self.turn()

    def again(self, first):
        """A saída anterior soltou o filme: abre e inicia outro."""
        for at in (MOVIE, 0x003FA160, 0x003FA158):
            yield 3, at, LIST, 1
        if not word(self.ram, LIST):
            yield first
            yield BEGIN, 0, 0, 0

    def leave(self, first, second, last, seed):
        """Carregar um jogo salvo e sair da tela de cada modo."""
        rng = self.rng
        yield from self.pads()
        for slot, mode in ((seed % 2, 0), (1, 3)):
            yield from self.again(first)
            yield from self.setting(mode)
            yield self.poke(0x003FAFE8, slot)
            yield self.poke(0x003FA228, rng.randrange(6))
            yield self.poke(LOADING, 1)
            yield from self.turn(1, 6)
        yield from self.again(first)
        yield from self.setting(3)
        yield self.poke(0x003F8054, seed & 1, 1)
        for _ in range(2):
            yield self.poke(STOPPED, 1)
            yield from self.turn()
        for choice in range(4):  # a pausa
            yield from self.again(first)
            yield from self.setting(2)
            yield self.poke(STOPPED, 1)
            for at, values in ((0x003FA1B8, (-1, -2, 0)), (0x003FA198, (0, 1)), (0x003FA224, (-1, 2)), (0x003FA210, (0, 1)), (0x003FA1B0, (0, 1)), (0x003FA1A8, (0, 1))):
                yield self.poke(at, rng.choice(values))
            yield from self.turn()
        for choice in range(3):  # o menu principal e a escolha de personagem
            yield from self.again(first)
            yield from self.setting((seed + choice) % 2)
            for at, value in ((0x003FAB38, rng.randrange(2)), (0x003FAB34, rng.randrange(2)), (0x003FA1A8, rng.randrange(2)), (0x003FA1B8, rng.choice((-1, 0))), (STOPPED, 1)):
                yield self.poke(at, value)
            if choice == 2:  # a tela existe sem ter sido aberta pelo menu
                yield 3, 0x003FA160, 0, 1
            yield from self.turn(1, 2)  # na segunda vez, não há mais tela
        yield from self.again(first)
        yield from self.setting(1)
        yield from self.turn(3, 3)
        for song in [word(self.ram, word(self.ram, LIST))] if word(self.ram, LIST) else ():  # um filme sem animação
            root = word(self.ram, song + 8)
            yield 3, song + 8, 0, 1
            yield from self.turn()
            yield HALT, 0, 0, 0
            yield 3, song + 8, root, 1
        if seed % 2 and word(self.ram, LIST):  # o outro nível passa a ser de um sprite do primeiro
            yield second
            before = node = word(self.ram, LIST)
            while word(self.ram, node + 0x48):
                before, node = node, word(self.ram, node + 0x48)
            if node != before:
                yield 3, root + 0x90, word(self.ram, node), 1
                yield 3, before + 0x48, 0, 1
        yield HALT, 0, 0, 0
        yield FINISH, 0, 0, 0
        yield last
        # A lista vazia: um quadro, parar, fechar e a saída.
        yield 3, LIST, 0, 1
        yield from self.setting(0)
        yield from self.turn()
        yield HALT, 0, 0, 0
        yield FINISH, 0, 0, 0
        yield 3, 0x003FA160, LIST, 1
        yield self.poke(STOPPED, 1)
        yield from self.turn()

    def start(self, machine, call):
        kind, a, b, c = call
        if kind < POKE:
            return super().start(machine, call)
        if kind == POKE:
            size = min(b, 4)
            self.ram[a:a + size] = (c & (1 << 8 * size) - 1).to_bytes(size, "little")
            return 0
        soft_doubles.install(machine)
        machine.hooks[COMPLAINT] = complain
        if kind == RUN:
            machine.call(TASK, gp=GP)
        elif kind == BEGIN:
            machine.call(START, LIST, a, b, gp=GP)
        else:
            machine.call(STOP if kind == HALT else CLOSE, LIST, gp=GP)
        return 0

    def hook_loading(self, machine, note):
        super().hook_loading(machine, note)
        signed = lambda v: ee_interp.signed(v, 32)

        def at_exit(function, *_):
            assert function == 0x00327840, "outra função pediu para rodar no fim do programa"
            return 0

        machine.hooks[0x0019A260] = lambda kind, *_: note(f"salva{signed(kind)}")
        machine.hooks[0x0019BA58] = lambda *_: note("recarrega")
        machine.hooks[0x00165D68] = lambda *_: note("ao-menu")
        machine.hooks[0x001A6068] = lambda *_: note("tela")
        machine.hooks[0x0015F3A0] = lambda index, *_: note(f"texto{signed(index)}")
        machine.hooks[ATEXIT] = at_exit
        for at in range(0x00119140, 0x001191E0, 4):  # as linhas do texto rolante são da memória dos filmes
            code = word(self.ram, at)
            if code >> 26 == 3 and (code & 0x3FFFFFF) << 2 in (0x0017C7E8, 0x0017C808):
                struct.pack_into("<I", self.ram, at, 0x0C000000 | RELEASE >> 2)


FUNCTIONS = """0032fb58 0032f280 00332b38 003329d0 00329278 00329018 0032eab8 003351f8 00335238 00327868 00327810 00327840 0033d0e8 003289e8 00327798
0033d0c8 00332770 00328f20 001188c8 0032f790 00332118 00330de8 00330d90 0014fe18 0019a258 0032fe50 0032fa88 0014fe68 0014fd50 00119140 00110808 001c0380
001c0278 001a5ff8 003301d8 0032f710 0032f6c0 0032fb00 00331928 0033cee0 00331868 0032eea8 003350c0 003312e0 00328408 003322e0 00331390 00331328 00330f98
0033b0f8 00326a30 00331630"""
CODE = port_flash_draw.ranges(FUNCTIONS)
UNREACHABLE = (
    (0x001A6010, 0x001A601C), (0x001A6028, 0x001A6048),  # esperar a segunda tela fechar, que só a volta ao menu pede
    (0x00327840, 0x00327864),  # o que o jogo faria ao terminar o programa
    (0x003278D4, 0x003278E0),  # a FUN_00332b38 sai antes se não há tecla
    (0x0033D0E8, 0x0033D134),  # a tecla de um sprite: o método que diz se um objeto recebe teclas (22) só vale para os botões
    (0x00328A24, 0x00328A28), (0x00328F54, 0x00328F58),  # um lugar da tela sem objeto
    (0x00328A80, 0x00328A84),  # uma resposta sem ações: o botão devolve nulo
    (0x0032EEBC, 0x0032EEC0), (0x0032EECC, 0x0032EEDC),  # iniciar uma lista sem o nível 0
    (0x003318A8, 0x003318AC), (0x003319DC, 0x003319E0), (0x003319E8, 0x003319EC), (0x00331A2C, 0x00331A48),  # criar um sprite falha
    (0x00332B80, 0x00332B90),  # um estado que ninguém liga
)


def missing(elf, code):
    """As instruções da tarefa que não rodaram, fora os `nop` de alinhamento."""
    return port_flash_draw.missing(elf, code, CODE, UNREACHABLE)
