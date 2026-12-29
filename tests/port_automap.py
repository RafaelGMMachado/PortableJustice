"""A tarefa "gameDrawAutoMap" (FUN_00160408) para test_port_game: o mapa da fase, com as setas dos atores e as marcas.

A tarefa inteira é o código original, até os pacotes prontos para a VU1 e o GS. As texturas e o programa da VU1 estão nos
pacotes de port_particle_draw, e este módulo os acrescenta lá. A pergunta ao script da fase é falsa nos dois lados.
"""
import struct

import ee_interp
import port_particle_draw as effects
from port_hud_draw import value, word
from port_models import text_at
from port_world import fnv

ZOOM, BUTTON, MODE, CURRENT = 0x003F7608, 0x003F7610, 0x003FABA8, (0x003FAC78, 0x003FAC7C, 0x003FAC80, 0x003FAC84, 0x003FAC88)
ORIGIN, WIDTH, HEIGHT, MARK_COUNT, FAR, DRAWN = 0x003FAE08, 0x003FAE10, 0x003FAE14, 0x003FAE18, 0x003FAE1C, 0x003F7C44
MARKS, MARK_SIZE, CELLS, ROW, SIDE = 0x005B6A80, 0x1C, 0x005B6BD0, 0x1B0, 216
VARIABLES, VARIABLE_BYTES, SOUNDS, SOUND_SIZE, NEXT_SOUND = 0x00682340, 0x10C8, 0x00696A10, 0x50, 0x003F7F78
LIMITS, SCENE_PLAYER, HIDDEN, NO_MAP, EXCLUDED = 0x006978A0, 0x003FABC8, 0x003F78BF, 0x003F6ED0, 0x003F7D88
BUTTONS, PAUSED, PLAYERS, LUMP_COUNT = 0x003FAD08, 0x003F7870, 0x006C2D60, effects.LUMP_COUNT
SCREEN, REFERENCE, MARGIN, PAD_ORDER = 0x003FAFE4, 0x006BC900, 0x003F7F30, 0x003FAF90
FX, SOUND_NAMES, PROGRAM_NAME = 0x003F7618, (0x003C9C38, 0x003CDD00, 0x003CDD30, 0x003CDD18), 0x003D0800
SCRIPT, COMPARE, TO_DOUBLE, COPY = 0x00171D90, 0x00345528, 0x00345A88, 0x00374A44
TIMER = 0x10000000  # do console: a tarefa só mede com ele o tempo gasto
REACH, REACH_FIELD, MARKED, HERO = 5, 0x90, 0x1D0, 0x368  # o método do raio; campos do objeto
AREA = effects.AREA + 0x1000
ICONS, CHART, FX_TABLE, FX_SOUNDS, SCRIPT_AREA, CONDITIONS, PLAYING, PROGRAM = (AREA + i for i in (
    0, 0x100, 0x200, 0x300, 0x400, 0x500, 0x800, 0x2000))
PROGRAM_SIZE = 0x4A0
SEEDS = 72  # os oito últimos têm um motivo cada: ver CROSSED e os seguintes
CROSSED, BAD_VIEW, WIDE, CROWD, WEST, EDGE, NORTH = 65, 66, 67, 68, 69, 70, 71
CODE = ((0x00160408, 0x00160430), (0x0015F950, 0x0016030C), (0x00177AC8, 0x00178F48), (0x00178F48, 0x00179158),
        (0x00179158, 0x00179450), (0x00179450, 0x00179788), (0x00179800, 0x00179850), (0x00179850, 0x00179858),
        (0x00179858, 0x00179898), (0x00182890, 0x00182C38), (0x0015F6C8, 0x0015F950), (0x001A43F8, 0x001A4640),
        (0x0010A650, 0x0010A658), (0x00148358, 0x001483D0), (0x0019D2D8, 0x0019D3C0))
# Não rodam nunca a partir da tarefa.
UNREACHABLE = (
    (0x0015FC74, 0x0015FC78),  # divisão por zero, com o divisor 3
    (0x00177BC4, 0x00177BCC), (0x00177BD0, 0x00177BD4),  # tela com mais de 640 colunas
    (0x00177F64, 0x00177F88), (0x0017861C, 0x00178640), (0x0017883C, 0x0017885C),  # o alinhamento sai sempre o mesmo
    (0x001781DC, 0x001781E0), (0x001781F8, 0x001781FC), (0x00178348, 0x0017834C), (0x00178364, 0x00178368),  # escala 0
    (0x00178528, 0x00178548), (0x00178E60, 0x00178E80),  # o fim do pacote que não começou por uma tag de DMA
    (0x00179690, 0x0017969C),  # raiz de número negativo
    (0x001796E4, 0x001796EC), (0x001796F0, 0x001796F4),  # arredondar um número negativo, que ali não aparece
    (0x00179864, 0x0017986C),  # sem mapa: a tarefa já saiu
    (0x001829DC, 0x001829E0),  # nó da grade sem objeto
    (0x001A4434, 0x001A443C),  # som que não existe
    (0x001A453C, 0x001A4594),  # som com dono: os do botão não têm
)


def put_random_automap(ram, rng, number, addresses, camera_at):
    """`number` nulo: o resto do quadro também roda, e a câmera, os jogadores e o botão ficam como estão."""
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    chance = lambda p: rng.random() < p
    only = number is not None
    # Texturas, programa e sons, nos pacotes que o port também monta.
    for i in range(4):
        put(ICONS + 0x20 * i, "2h", *(rng.choice((8, 16, 32, 33)) for _ in range(2)))
    put(CHART, "2h", 64, 64)
    rows = [struct.unpack_from("<3I", ram, effects.VU_TABLE + 4 + 12 * i) for i in range(2)]
    rows.insert(1, (PROGRAM_NAME, PROGRAM, PROGRAM_SIZE - rng.randrange(16)))
    put(effects.VU_TABLE, "2H9I", 3, 0, *(v for row in rows for v in row))
    put(FX_TABLE, "2H", 4, 0)
    for i, name in enumerate(SOUND_NAMES):
        put(FX_TABLE + 4 + 12 * i, "3I", name, FX_SOUNDS + 0x40 * i, 0)
        ram[FX_SOUNDS + 0x40 * i + 0x3C] = rng.choice((0, 3, 3, 101, 102, 255))
    count = word(ram, LUMP_COUNT)
    assert count < 64
    put(effects.LUMPS + effects.LUMP_SIZE * count, "16s2I", b"fx.lmp", FX_TABLE, 0)
    put(LUMP_COUNT, "I", count + 1)
    full, busy = number is not None and number % 8 == 5, rng.choice((0, 2, 6))
    for i in range(32):
        at = SOUNDS + SOUND_SIZE * i
        ram[at:at + SOUND_SIZE] = bytes(rng.randrange(256) for _ in range(SOUND_SIZE))
        alive = full or rng.randrange(8) < busy
        ram[PLAYING + 0x40 * i + 0x3C] = rng.choice((0, 3, 7, 101)) if not full else 0
        put(at + 4, "2bH2I", int(alive), rng.choice((1, 1, 1, 0)), rng.randrange(4), PLAYING + 0x40 * i if alive else 0, 0)
        put(at + 0x28, "I", 0)
        put(at + 0x4C, "I", 0)
        put(at + 0x30, "2I", 0, 0)
    if number == EDGE:  # exatamente o limite de sons do grupo 3
        for i in range(32):
            alive = i < ee_interp.signed(ram[LIMITS + 3], 8)
            ram[PLAYING + 0x40 * i + 0x3C] = 3
            put(SOUNDS + SOUND_SIZE * i + 4, "b", int(alive))
            put(SOUNDS + SOUND_SIZE * i + 8, "I", PLAYING + 0x40 * i if alive else 0)
        for i in range(4):
            ram[FX_SOUNDS + 0x40 * i + 0x3C] = 3
    put(NEXT_SOUND, "H", rng.choice((0, 5, 126, 127)))
    # O mapa: células, marcas e o que já foi revelado.
    chart = word(ram, 0x003F7368)
    if chart:
        put(chart + 0x6C, "I", CHART if not only or number != 14 else 0)
        put(chart + 0x80, "i", int(not only or number != 15))
    width, height = rng.choice(((80, 70), (30, 40), (120, 31), (61, 90)))
    start = [float(side // 2 + rng.randrange(-9, 9)) for side in (width, height)]
    if only and (number % 8 != 7 or number == NORTH):  # com o primeiro objeto, que a câmera segue, dentro do mapa
        if number == EDGE:  # a duas linhas do fim: o que o jogador revela não pode passar dele
            start[1] = height - 2.0
        start = [v - float(round(value(ram, addresses[0] + 0x38 + 4 * k, "f") * .0083)) for k, v in enumerate(start)]
    put(ORIGIN, "2f", *start)
    put(WIDTH, "2i", width, height)
    put(FAR, "i", int(only and number % 5 == 2))
    put(DRAWN, "i", rng.randrange(1000))
    ram[CELLS:CELLS + ROW * SIDE] = bytes(ROW * SIDE)
    for y in range(height):
        ram[CELLS + ROW * y:CELLS + ROW * y + 2 * width] = bytes(rng.choices((0, 1, 7, 0x3F, 0x80, 0xF0, 0xF5, rng.randrange(256)), k=2 * width))
    ram[VARIABLES:VARIABLES + VARIABLE_BYTES] = bytes(VARIABLE_BYTES)
    put(VARIABLES, "7sB6sB", b"aberta", 1, b"porta", 0)
    names = [b"Aberta", b"porta", b"NOVA", b"aberta"]
    for i, name in enumerate(names):
        put(CONDITIONS + 0x20 * i, "16s", name)
    marks = rng.choice((0, 3, 12)) if not only else 12 if number % 4 else 2
    put(MARK_COUNT, "i", marks)
    origin = struct.unpack_from("<2f", ram, ORIGIN)
    for i in range(marks):
        cell = (rng.uniform(1, width - 2), rng.uniform(1, height - 2)) if i or not only else (-.3, -.3)  # a célula 0, por baixo
        put(MARKS + MARK_SIZE * i, "2fI2i", *((c - o) / .0083 for c, o in zip(cell, origin)), ICONS + 0x20 * rng.randrange(4), 1, 0)
        put(MARKS + MARK_SIZE * i + 0x14, "2I", CONDITIONS + 0x20 * rng.randrange(4) if chance(.4) else 0, rng.randrange(1, 9) if chance(.4) else 0)
    # Tamanho e escala: já no lugar, ou no meio da troca.
    mode = rng.randrange(3) if not only else (0, 1, 1, 0, 2)[number % 5]
    put(MODE, "i", mode)
    put(ZOOM, "f", rng.choice((0.5, 1.0, 1.0, 1.5, 2.0, 0.502, 1.99)))
    goal = [struct.unpack_from("<f", ram, at)[0] for at in (0x003CE800 + 4 * mode, 0x003CE7E8 + 8 * mode, 0x003CE7EC + 8 * mode,
                                                              0x003CE830 + 8 * mode, 0x003CE834 + 8 * mode)]
    now = goal if chance(.4) else [.9, 320.0, 240.0, 320.0, 240.0] if chance(.5) else [.5, 320.0, 400.0, 120.0, 100.0]
    if only and number % 7 == 3:
        now = [.1, 320.0, 240.0, 320.0, 240.0]  # tão pequeno que as setas não são desenhadas
    elif only and number % 7 == 5:
        now = [.7, 290.0, 300.0, 250.0, 200.0]
    if only and number >= 48:
        mode, now = 1, [.5, 320.0, 400.0, 120.0, 100.0]
        put(MODE, "i", mode)
    if number == WIDE:  # a tela inteira, até a borda, e o centro já quase no lugar
        mode, now = 0, [.9, 320.1, 240.1, 320.0, 240.0]
        put(MODE, "i", mode)
    for at, v in zip(CURRENT, now):
        put(at, "f", v + rng.choice((0, 0, .001)))
    put(BUTTON, "2i", int(full or number == EDGE or chance(.5)), int(chance(.3)))
    if number == WIDE:
        put(BUTTON, "2i", 0, 0)
    # Os atores: raio, dono e a marca dos inimigos.
    for i, at in enumerate(addresses):
        put(at + REACH_FIELD, "f", rng.choice((0.0, 20.0, 150.0)))
        put(at + MARKED, "2I", rng.choice((0x80000000, 0x80000000, 0x7FFFFFFF)), rng.getrandbits(32))
        put(at + HERO, "i", i % 2 if only else rng.randrange(4))


def controls(rng, data, number):
    """O botão do mapa apertado em boa parte dos casos, com o direcional direito em pé: é ele que amplia."""
    out = []
    for i, (_, buffer) in enumerate(data):
        buttons = 0xFFFF if number % 8 == 5 or number in (WIDE, EDGE) else rng.choice((0xFFFF, 0xFFFF, 0, 0))  # no buffer, 0 = apertado
        up = rng.choice((0, 255, 128, 0, 255))
        if number % 16 == 9:  # até o limite de afastar e o de aproximar
            buttons, up = 0, 255 if number % 32 == 9 else 0
        if number == CROSSED:  # cada jogador com o controle do outro, e só um dos dois afasta
            buttons, up = 0, 128 if i else 255
        out.append((1, bytes([0, 0x79, buttons >> 8, buttons & 0xFF, buffer[4], up, *buffer[6:]])))
    return out


def settle(ram, rng, number, camera_at):
    """O que os outros sorteios do quadro também escrevem, nos casos que são só do mapa: quem para a tarefa no meio, a câmera
    e os jogadores. Os casos de 14 a 26 são os que param; do 48 em diante nada para, e passam por todos os heróis."""
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    put(PAUSED, "i", int(number == 16))
    put(NO_MAP, "i", int(number == 17))
    ram[0x003F6F38] = int(number == 18)
    ram[HIDDEN] = int(number == 19)
    put(SCENE_PLAYER, "i", -1 if number == 20 else 0)
    put(BUTTONS, "2i", *(rng.choice((0xFFFF, 0xF0F0, 0x10)) for _ in range(2)))
    put(SCREEN, "i", int(number == 21))
    centre = [value(ram, REFERENCE + 4 * k, "f") for k in range(2)]
    put(camera_at + 0x18, "2f", *(v + (0 if number % 3 == 1 else rng.uniform(-200, 200)) for v in centre))
    if number % 16 == 9 or number == CROSSED:
        put(ZOOM, "f", 1.0 if number == CROSSED else .502 if number % 32 == 9 else 1.99)
        put(BUTTONS, "2i", 0xFFFF, 0 if number == CROSSED else 0xFFFF)
    if number == CROSSED:
        put(PAD_ORDER, "2b", 0, 1)
    if number == WIDE:
        put(MARGIN, "i", 0)
        put(BUTTONS, "2i", 0, 0)
    if number == 27:  # a câmera segue quem não existe
        put(PLAYERS + 0xB8 + 0x6C, "I", 0)
    if number == 25:  # além da grade dos objetos
        put(camera_at + 0x18, "2f", 17500.0, 0.0)
    put(camera_at + 0x34, "i", (1, 2, 3, 7)[number % 4] if number not in (22, BAD_VIEW) else 5)
    put(camera_at + 0x64, "h", rng.randrange(-0x8000, 0x8000))
    ram[camera_at + 0xF1] = 0xFF if number == 23 else number % 2
    for i in range(2):  # de um tipo por caso, para passar por todas as cores; e um deles pode estar sem vida
        put(PLAYERS + 0xB8 * i, "i", (number + 7 * i) % 15)
        put(PLAYERS + 0xB8 * i + 0xC, "f", -1.0 if (number < 48 and number % 6 == 4 or number == EDGE) and not number % 2 and i or number == 24 else 50.0)


def place(case, rng, number):
    """Muda objetos de lugar em alguns casos, antes de o caso ir para a RAM. Devolve como `around`."""
    near = [ee_interp.float_of(v) for v in case.reference]
    if number % 6 == 4:  # o jogador sem vida pisca com o bit 5 do contador, e só com ele
        case.frame = 40 if number % 12 == 4 else 70
    if number == CROWD:  # mais objetos do que cabem na lista da tarefa
        for one in case.objects:
            one[3] &= ~0x988
        case.excluded = 0
        case.lists, old = {}, case.lists
        for (table, cell), members in old.items():
            case.lists.setdefault((3 if table == 4 else table, cell), []).extend(members)
    if number in (WEST, NORTH):  # a área procurada sai da grade; numa célula de fora há objetos que não valem
        axis = int(number == NORTH)
        near[axis] = 15300.0 if axis else -15300.0
        case.reference = [ee_interp.bits_of(v) for v in near]
        moved = {}
        column, row = (int((v + 15360) // 256) for v in near[:2])
        for i in range(2, min(len(case.objects), 12)):
            one = case.objects[i]
            one[:3] = moved[i + 1] = [ee_interp.bits_of(v + rng.uniform(0, 200)) for v in near]
            one[3] = one[3] & ~0x980008 | 0x80000
            for members in case.lists.values():
                if i + 1 in members:
                    members.remove(i + 1)
            # A grade 4 vem logo depois da 3.
            case.lists.setdefault((4, 120 + column) if axis else (3, row * 120 - 2), []).append(i + 1)
        case.lists = {where: members for where, members in case.lists.items() if members}
        return moved
    return around(case, rng) if number % 3 == 1 else {}


def around(case, rng):
    """Põe parte dos inimigos em volta da borda da área que a tarefa procura, dentro e fora, nas quatro direções.
    Devolve onde pôs cada um: o sorteio da câmera, que vem depois, muda todos de lugar."""
    centre, moved = [ee_interp.float_of(v) for v in case.reference], {}
    for i in range(2, min(len(case.objects), 26)):
        one, place = case.objects[i], centre[:]
        axis, side = i % 3, rng.choice((-1, 1))
        place[axis] += side * (960 + rng.uniform(-60, 140))
        place[(axis + 1) % 3] += rng.uniform(-300, 300)
        one[:3] = moved[i + 1] = [ee_interp.bits_of(v) for v in place]
        one[3] = one[3] & ~0x980008 | 0x80000
        for members in case.lists.values():
            if i + 1 in members:
                members.remove(i + 1)
        cell = int((place[1] + 15360) // 256) * 120 + int((place[0] + 15360) // 256)
        case.lists.setdefault((3, cell), []).append(i + 1)
    case.lists = {place: members for place, members in case.lists.items() if members}
    return moved


def missing(elf, code):
    """As instruções da tarefa que não rodaram, fora as que não rodam nunca e os `nop` de alinhamento."""
    return [f"0x{at:08X}" for start, end in CODE for at in range(start, end, 4)
            if at not in code and word(elf, at) and not any(a <= at < b for a, b in UNREACHABLE)]


class AutoMap:
    def __init__(self, ram, addresses, reaches=None, watched=False):
        """`reaches`: o raio (bits) de cada objeto; nulo = os dos casos inventados. `watched`: anota em `code` o que rodou."""
        self.ram, self.addresses, self.watched, self.code = ram, addresses, watched, set()
        self.reaches = reaches or [word(ram, at + REACH_FIELD) for at in addresses]
        self.first, self.rows = value(ram, DRAWN, "i"), max(0, min(value(ram, HEIGHT, "i") + 8, SIDE))
        entries = effects.lump_entries(ram, b"fx.lmp")
        self.sounds = [entries[text_at(ram, name)] for name in SOUND_NAMES]
        chart = word(ram, 0x003F7368)
        self.chart = (word(ram, chart + 0x6C), value(ram, chart + 0x80, "i")) if chart else (0, 0)
        self.marks = [MARKS + MARK_SIZE * i for i in range(value(ram, MARK_COUNT, "i"))]
        self.textures = [at for at in (self.chart[0], *(word(ram, at + 8) for at in self.marks)) if at]

    def drawn(self):
        """Quantas vezes o mapa foi desenhado."""
        return value(self.ram, DRAWN, "i") - self.first

    def cells(self):
        return self.ram[CELLS:CELLS + ROW * self.rows]

    def text(self):
        """Como read_automap."""
        ram = self.ram
        out = [len(self.addresses)]
        for number, (at, reach) in enumerate(zip(self.addresses, self.reaches), 1):
            out += [number, value(ram, at + 4, "h"), word(ram, at + 0xC), reach, *struct.unpack_from("<2I", ram, at + MARKED), value(ram, at + HERO, "i")]
        out += [word(ram, ZOOM), *struct.unpack_from("<2i", ram, BUTTON), value(ram, MODE, "i"), *(word(ram, at) for at in CURRENT)]
        out += [*struct.unpack_from("<2I", ram, ORIGIN), value(ram, WIDTH, "i"), value(ram, HEIGHT, "i"), value(ram, FAR, "i"), value(ram, DRAWN, "i")]
        out += [*self.chart, self.rows, *([self.cells().hex()] if self.rows else []), len(self.marks)]
        for at in self.marks:
            condition = word(ram, at + 0x14)
            out += [*struct.unpack_from("<3I", ram, at), word(ram, at + 0x18), text_at(ram, condition) if condition else "-"]
        out += [VARIABLE_BYTES, ram[VARIABLES:VARIABLES + VARIABLE_BYTES].hex(), value(ram, NEXT_SOUND, "H")]
        for i in range(32):
            at = SOUNDS + SOUND_SIZE * i
            sound = word(ram, at + 8) if ram[at + 4] else 0
            out += [ram[at:at + SOUND_SIZE].hex(), sound, ram[sound + 0x3C] if sound else 0]
        out += [v for at in self.sounds for v in (at, ram[at + 0x3C])]
        return " ".join(map(str, out))

    def hook(self, machine, note):
        hooks, before = machine.hooks, machine.hooks[TO_DOUBLE]
        machine.set_word(SCRIPT_AREA, SCRIPT_AREA + 0x10)
        machine.set_word(SCRIPT_AREA + 0x10, SCRIPT_AREA + 0x20)
        machine.set_word(SCRIPT_AREA + 0x20 + 0x20, 0)
        machine.set_word(SCRIPT_AREA + 0x20 + 0x24, SCRIPT_AREA + 0x80)
        hooks[SCRIPT] = lambda *_: SCRIPT_AREA

        def answer(_, question, *rest):
            note(f"script{ee_interp.signed(question, 32)}")
            return question & 1

        hooks[SCRIPT_AREA + 0x80] = answer

        def to_double(*arguments):
            self.converted = ee_interp.float_of(machine.fregs[12])
            return before(*arguments)

        def compare(*_):
            other = struct.unpack("<d", struct.pack("<Q", machine.registers[5] & (1 << 64) - 1))[0]
            return (self.converted > other) - (self.converted < other)

        def copy(to, source, size, *_):
            self.ram[to:to + size] = self.ram[source:source + size]
            return to

        hooks[TO_DOUBLE], hooks[COMPARE], hooks[COPY] = to_double, compare, copy
        where, stopped = machine.where, bytearray(16)
        machine.where = lambda at, size: (stopped, 0) if at == TIMER else where(at, size)
        if self.watched:
            effects.watch(machine, CODE, self.code)

    def state(self):
        """Como print_automap."""
        ram = self.ram
        out = ["mapa", word(ram, ZOOM), *struct.unpack_from("<2i", ram, BUTTON), value(ram, MODE, "i"), *(word(ram, at) for at in CURRENT)]
        out += [value(ram, DRAWN, "i"), fnv(self.cells()), fnv(ram[VARIABLES:VARIABLES + VARIABLE_BYTES]), value(ram, NEXT_SOUND, "H")]
        for i in range(32):
            data = bytearray(ram[SOUNDS + SOUND_SIZE * i:SOUNDS + SOUND_SIZE * (i + 1)])
            struct.pack_into("<I", data, 0xC, int(word(data, 0xC) != 0))
            out.append(fnv(data))
        return " ".join(map(str, out))
