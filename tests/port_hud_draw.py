"""A tarefa "HUD Draw" (FUN_001694f0) para test_port_game: fontes, imagens, painéis, barras de vida, textos e avisos.

A tarefa inteira é o código original, até o pacote pronto para o GS. Falsos nos dois lados: a tabela de textos, o preço
dos poderes, o memory card e a janela "controle desligado". Nos savestates, tudo o mais é o que estava na memória.
"""
import struct

import ee_interp
import port_hud

GP = 0x003FECF0
CODE, TABLE, WINDOW = 0x01FC6000, 0x01FC6800, 0x01FC7000  # livre nos savestates
AREA, AREA_END = 0x01D40000, 0x01D80000
TEXT_TABLE, POWERS, FRAMES_NAME = 0x003F81D0, 0x003A5B20, 0x003D5668
FRAME_NAMES = (0x003D5678, 0x003D5688, 0x003D56A0, 0x003D56B0, 0x003D56C8, 0x003D56D8, 0x003D56E8, 0x003D56F8, 0x003D5708)
LUMP_COUNT, LUMPS, LUMP_SIZE = 0x003F7B28, 0x005ADA50, 0x28
PLAYERS, PLAYER_SIZE, SPARE_PADS = 0x006C2D60, 0xB8, 0x003FB1C8
FIELD, NEW_WINDOW, SAVING, MAKE_TEXTS, STRLEN = 0x004D5B80, 0x0016D020, 0x0031C4C0, 0x001AA2A0, 0x003751D8
MISSING_TEXT, SAVE_KEY, POWER_COUNT, POWER_NAME, POWER_TABLE = 0x003A6608, 0x003F79C8, 75, 0x100, 0x378
CLOSE_BUTTON = 0x00169160
HERO_POWERS = ("~~Punch", "~~Heat", "~~Cold", "~~Stance", "~~Charge", "~~Combat", "~~Health", "~~Energy", "~~Recovery", "")
DATA, POINTERS, POWER_ICONS = 0, 1, 2
FONTS = (0x003F7378, 0x003F7584, 0x003F7588)
SINGLE = 0x003F7934  # as imagens de painel não passam daqui; as outras têm posição própria
COVERED = {"texto", "moldura", "sem espaço", "barra do chefe", "chefe morreu", "inimigo 1", "inimigo 2", "painel", "anel",
           "pouca vida", "herói morto", "reserva", "pontos", "pontos piscando", "bônus", "menu de poderes", "menu abriu", "menu fechou",
           "poder caro", "poder sem imagem", "cinco poderes", "convite", "parceiro", "gravando", "aviso de gravação", "gravação sumindo",
           "janela nova", "sem janela nova", "janela a refazer", "dois sem controle", "janela conhecida", "janela perdida", "aviso adiado", "janela desenhada", "textos criados", "texto que falta",
           "quadro inteiro", "campo 0", "campo 1", "progressivo", "recarga zerada"}


def word(ram, address):
    return struct.unpack_from("<I", ram, address)[0]


def value(ram, address, kind):
    return struct.unpack_from("<" + kind, ram, address)[0]


def string(ram, address):
    return bytes(ram[address:ram.index(0, address)])


class Area:
    """Memória livre para o que o caso inventa."""

    def __init__(self, ram):
        self.ram, self.at = ram, AREA

    def put(self, data, align=16):
        at = self.at = (self.at + align - 1) // align * align
        assert at + len(data) <= AREA_END
        self.ram[at:at + len(data)] = data
        self.at += len(data)
        return at

    def image(self, width, height):
        return self.put(struct.pack("<2h", width, height))


def random_font(area, rng):
    """Fonte com 110 letras (as de 0x5B a 0x68 têm cor própria), pares de ajuste e letras acima de 0xFF."""
    count, glyphs, pairs = 110, [], []
    for number in range(count):
        first = -1
        if number and rng.random() < .3:
            first = len(pairs)
            pairs += [(rng.randrange(count), number, rng.randrange(-4, 5)) for _ in range(rng.randrange(1, 12))]
        left, top = rng.randrange(200), rng.randrange(100)
        glyphs.append(struct.pack("<H7h", 0x100 + number, left, left + rng.randrange(1, 20), top, top + rng.randrange(1, 20),
                                  rng.randrange(-4, 12), rng.randrange(3, 18), first))
    pairs.append((0xFFFF, 0xFFFF, 0))
    letters = [rng.randrange(count) if 32 < code and rng.random() < .9 else -1 for code in range(256)]
    letters[32], letters[45] = 0, 13
    for i in range(6):
        letters[rng.randrange(97, 123)] = 0x5B + rng.randrange(14)
    info = bytearray(0x220)
    struct.pack_into("<2H", info, 0, 256, rng.choice((64, 108, 256)))
    struct.pack_into("<2h", info, 0x216, 4, 4 + rng.randrange(8, 24))
    parts = [area.put(b"".join(glyphs)), area.put(b"".join(struct.pack("<2Hh", *p) for p in pairs)), area.put(info)]
    return area.put(struct.pack("<h6x3I256h", count, *parts, *letters))


def wide(text):
    return text.encode("utf-16-le") + b"\0\0"


def put_random_draw(ram, rng, forced, names, focus=None, variant=0):
    """Estado inventado do desenho. `forced`: só a HUD roda e quase nada a esconde. `names`: os dos inimigos. `focus`:
    "aberta" (nada esconde a HUD); e mais: "poderes" (menus abertos e pouca energia) ou "controle" (o aviso cria a janela; `variant` diz
    como: 1 = a guardada sumiu, 2 = refazer, 3 = não dá para criar). Devolve o
    que é falso: textos, poderes, memory card, janela nova e o que o painel lê dos heróis."""
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    chance = lambda p: rng.random() < p
    area = Area(ram)
    size = lambda low, high: (rng.randrange(low, high), rng.randrange(low // 2 + 1, high // 2 + 2))
    fonts = [random_font(area, rng) for _ in range(2)]
    for at in FONTS:
        put(at, "I", rng.choice(fonts))
    put(0x003FAAFC, "I", fonts[0])
    for at in (0x003F7900, 0x003F7904, 0x003F7908, 0x003F790C, 0x003F7910, 0x003F7920, 0x003F7924, 0x003F78D8, 0x003F78DC,
               0x003F78E0, 0x003F78E4, 0x003F78E8, 0x003F78F0, 0x003F78F4, 0x003F78F8, 0x003F78FC, 0x003F7958, 0x003F795C,
               0x003F793C, 0x003F7940, 0x003A5598, 0x003A559C, 0x003A55A0):
        put(at, "I", area.image(*size(20, 200)))
    put(0x003A55A4, "I", 0)
    for at in (0x003F7914, 0x003F7918, 0x003F78EC):
        put(at, "I", area.image(*size(20, 60)) if chance(.85) else 0)
    # Quem está na tela.
    actors = [word(ram, PLAYERS + PLAYER_SIZE * i + 0x6C) for i in range(4)]
    pads = ram[SPARE_PADS:SPARE_PADS + 4]
    # Um jogador com o controle 2 ou 3 não tem painel no console: o jogo lê fora das tabelas dele.
    odd = max(pads) > 1 or not all(actors)
    put(0x003F7884, "i", int(odd or chance(.05)))
    put(0x003F7EC8, "b", int(odd or chance(.1)))
    if forced:
        put(0x003F6ED0, "i", int(chance(.05)))
        put(0x003F72B4, "i", 0)
        put(0x003F7870, "i", int(chance(.05)))
        put(0x003FAB24, "i", int(chance(.15)))
        put(0x003F6F38, "b", int(chance(.1)))
    put(0x003FABF0, "i", rng.choice((0, 1, 1)))
    put(0x003F7984, "b", rng.choice((0, 1)))
    put(0x003F7988, "i", rng.choice((0, 64, 126)))
    put(0x003FAD60, "i", 0)
    text = "".join(rng.choice("abcxyz MNO-59") for _ in range(rng.randrange(1, 60))) + rng.choice(("", "\u0120\u0101"))
    ram[0x00575C08:0x00575CD0] = wide(text).ljust(0xC8, b"\0")
    put(0x003F7930, "2h", *(rng.choice((0x20, 0x22, 0x7E, 0x80)) for _ in range(2)))
    put(0x003F7938, "2h", *(rng.choice((-4, 4)) for _ in range(2)))
    put(0x003FACB8, "2i", *(rng.choice((0, 1, 2, 3)) for _ in range(2)))
    for i in range(2):
        opening = rng.choice((0, 1, 2))
        put(0x003F7970 + i, "B", opening)
        put(0x003F7968 + i, "B", {0: rng.choice((0, 0x80, 0x80, 0x80)), 1: rng.choice((0, 0x40)), 2: rng.choice((0x80, 0x20))}[opening])
        put(0x003F7978 + 4 * i, "i", rng.choice((0, 1)))
    put(0x003F7960, "2i", 390, rng.choice((0, 300, 400)))
    put(0x003F7928, "f", rng.choice((0.0, 6.0, 90.0, 200.0, 354.0, 355.5, 360.0)))
    put(0x003FAD4C, "b", rng.choice((0, 2, 3)))
    put(0x003FAD52, "h", rng.choice((0, 0, 1, 3, 59, 61)))
    put(0x003FAD58, "i", int(chance(.2)))
    put(0x003FB010, "i", rng.choice((0, 0, 0, 1, -1)))
    ram[0x006CB7D0:0x006CB850] = rng.choice((b"", b"", b"Chefe")).ljust(0x80, b"\0")
    # Modo da imagem.
    put(0x003F7380, "i", rng.choice((9, 9, 0x11)))
    mode = rng.choice(("entrelaçado", "entrelaçado", "quadro inteiro", "progressivo"))
    put(0x003F7374, "b", int(mode != "progressivo"))
    put(0x003F7334, "i", int(mode == "quadro inteiro"))
    put(0x003F72BC, "2i", rng.choice((0, 8)), rng.choice((447, 223)))
    put(FIELD, "i", rng.getrandbits(8))
    put(0x003FAB1C, "i", 0)
    # Jogadores e heróis.
    for i in range(4):
        at, most = PLAYERS + PLAYER_SIZE * i, rng.choice((100.0, 2666.25))
        put(at, "i", rng.randrange(14))
        put(at + 6, "3b", rng.choice((0, 3, 50, 100)), rng.choice((0, 0, 2, 9)), rng.randrange(60))
        if forced:
            life = rng.choice((0.0, most / 10, most * .29, most / 2, most, most))
            put(at + 0xC, "f", life)
            put(at + 0x10, "2f", most, rng.choice((0.0, most / 3, most)))
            put(at + 0x44, "2f", rng.choice((0.0, 30.0, 30.0, 90.0)), 90.0)
            put(at + 0x70, "I", rng.choice((0, 0, 1)))
        else:
            put(at + 0x10, "2f", 200.0, 60.0)
            put(at + 0x44, "2f", 30.0, 90.0)
        slots = rng.choice((5, 5, 5, 4, 2, 0))
        put(at + 0x8C, "10i", *(v for j in range(5) for v in (rng.randrange(1, POWER_COUNT) if j < slots else rng.choice((0, -1)), 0)))
        if word(ram, at + 0x70):  # quem joga sem controle é um objeto
            partner = area.put(struct.pack("<2I", TABLE + 0x200, rng.randrange(3)))
            put(at + 0x70, "I", partner)
    put(TABLE + 0x200 + 0x30, "2I", 0, CODE + 0x30)
    for hero in range(14):
        full = rng.choice((0.0, 800.0, 3000.0))
        put(0x003A5CE0 + 0x78 * hero + 8, "2f", rng.choice((0.0, full / 3, full)), full)
        ram[0x003A5CE0 + 0x78 * hero + 0x14:0x003A5CE0 + 0x78 * hero + 0x78] = bytes(rng.choice((0, 1, 2, 3)) for _ in range(0x64))
        for j, name in enumerate(HERO_POWERS):
            put(0x003D51A8 + 40 * hero + 4 * j, "I", area.put(name.encode() + b"\0", 4))
    for row in range(2):
        for j in range(5):
            at = 0x00575AD8 + 0x18 * (5 * row + j)
            put(at, "2I16s", area.image(*size(20, 60)), area.image(*size(20, 60)) if chance(.7) else 0,
                (HERO_POWERS[j + 4 * row] if chance(.6) else HERO_POWERS[j + 4 * row].upper()).encode())
    put(0x004C0120, "B", rng.choice((0, 0, 4)))
    put(0x003F6E40, "i", int(chance(.1)))
    powers = []
    for number in range(1, POWER_COUNT):
        at = area.put(bytes(0x380), 8)
        put(at + POWER_NAME, "16s", rng.choice(HERO_POWERS[:9]).encode())
        put(at + POWER_TABLE, "I", TABLE + 0x80)
        put(POWERS + 4 * number, "I", at)
        powers.append(rng.choice((1.0, 10.0, 15.0, 25.0, 45.0)))
    put(TABLE + 0x80 + 0x20, "hhI", 8, 0, CODE + 0x20)
    # As molduras, no pacote do jogo, em ordem alfabética.
    entries = sorted((string(ram, at), at) for at in FRAME_NAMES)
    corner = rng.choice((8, 10, 16, 28))
    frames = struct.pack("<2H", len(entries), 0)
    for name, at in entries:
        frames += struct.pack("<3I", at, area.image(*((corner, corner) if b"center" not in name else (rng.choice((8, 12, 64)),) * 2)), 0)
    count = word(ram, LUMP_COUNT)
    assert count < 64
    put(LUMPS + LUMP_SIZE * count, "16sI i", string(ram, FRAMES_NAME), area.put(frames), 0)
    put(LUMP_COUNT, "I", count + 1)
    # Controle desligado: quem falta e a janela.
    put(0x003FAC53, "B", int(chance(.1)))
    put(0x003F75B8, "i", 7)
    put(0x003F7890, "B", 1)
    put(0x003FAB40, "i", rng.choice((0, 1)))
    put(0x003F6E08, "i", int(chance(.1)))
    put(0x003FA174, "i", rng.choice((-1, 0, 1)))
    put(0x003FA230, "i", 5)
    listed = [value(ram, word(ram, word(ram, 0x003F7AE0)) + 12 * i, "i") for i in range(word(ram, word(ram, 0x003F7AE0) + 4))]
    keys = [*listed[:2], 77]
    put(0x003F7990, "i", rng.choice(keys))
    if forced and not odd:
        put(0x003F798C, "b", rng.choice((0, 0, 0, 1, 1)))
        for i in range(2):
            put(0x005ECA50 + 0x38 * i + 4, "i", rng.choice((0, 0, 15)))
        if chance(.6):  # o modo de tela que deixa criar a janela
            put(0x003F6E08, "i", 0)
    if focus:
        for at in (0x003F6ED0, 0x003F72B4, 0x003FAFE4, 0x003F7870, 0x003FAB24):
            put(at, "i", 0)
        put(word(ram, port_hud.CAMERA_POINTER) + 0x34, "i", 3 if focus == "controle" else 1)  # só com 1 há barra do chefe
        put(0x003F78BF, "b", 0)
        put(0x003F7884, "i", 0)
        for i in range(2):
            put(PLAYERS + PLAYER_SIZE * i + 0x70, "I", 0)
        if focus == "aberta":  # um dos dois joga sem controle
            put(0x003FABF0, "i", 1)
            put(PLAYERS + PLAYER_SIZE * rng.randrange(2) + 0x70, "I", area.put(struct.pack("<2I", TABLE + 0x200, rng.randrange(3))))
    if focus == "poderes":
        put(0x003F7968, "2B", 0x80, 0x80)
        put(0x003F7970, "2B", 0, 0)
        put(0x004C0120, "B", 0)
        put(0x003F6E40, "i", 0)
        for i in range(2):
            put(PLAYERS + PLAYER_SIZE * i + 0x44, "f", 30.0)
        if variant % 2:  # todos no nível 2 e com o preço igual à energia, que ainda paga
            powers = [15.0] * len(powers)
            for hero in range(14):
                at = 0x003A5CE0 + 0x78 * hero + 0x14
                ram[at:at + 0x64] = bytes([2]) * 0x64
    if focus == "controle":
        put(0x003F6ECC, "i", 0)
        put(0x003F7EC8, "b", 0)
        put(0x003FAC53, "B", 0)
        put(0x003F6E08, "i", 0)
        put(0x003F6F38, "b", 0)
        put(0x005ECA50 + 4, "i", 0)
        put(0x003F798C, "b", int(variant in (1, 2)))
        put(0x003F7990, "i", 77)  # nenhuma janela da lista tem esta chave
        put(0x003F6E08, "i", int(variant == 2))  # com o aviso já dado, o jogo pede para refazê-lo
    # Textos: o do memory card, os dos inimigos e os que faltam.
    texts = {}
    for name in ("gschksv", *names):
        if chance(.8):
            sentence = " ".join("".join(rng.choice("abcdeXYZ") for _ in range(rng.randrange(1, 9))) for _ in range(rng.randrange(1, 14)))
            texts[name] = area.put(wide(sentence[:100] + rng.choice(("", "\nfim"))), 4)
    ram[MISSING_TEXT:MISSING_TEXT + 0x24] = wide("SEM TEXTO -").ljust(0x24, b"\0")
    fake = area.put(bytes(4))
    put(fake, "I", TABLE)
    put(TEXT_TABLE, "I", fake if chance(.7) else 0)
    heroes = []
    for i, at in enumerate(actors):
        if at:  # os objetos falsos têm 0x100 bytes; estes dois campos caem em espaço livre de outro deles
            put(at + 0x3CC, "i", rng.choice((0, 0, 1)))
            put(at + 0x3D8, "h", rng.choice((-1, 0, 1, 50)))
            heroes.append(at)
    return {"texts": texts, "table": fake, "powers": powers, "saving": rng.choice((0, 0, 1, 4, 100)), "create": int(chance(.8) and not (focus == "controle" and variant == 3)),
            "key": rng.choice(keys), "buttons": rng.choice((0, 1)), "heroes": heroes, "icons": [word(ram, v + 4) if v else 0 for v in (word(ram, PLAYERS + PLAYER_SIZE * i + 0x70) for i in range(4))]}


def put_boss(ram, enemies, rng):
    """O chefe na tela, sem nome pronto: a barra perto do valor certo e perdendo pouco, ou já vazia e sumindo."""
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    width, most = value(ram, word(ram, 0x003F7904), "h"), 2000.0
    left = 320 - width // 2 - 7
    dead = rng.random() < .5
    enemies[0][1:] = [0, 0.0 if dead else most, most, 0.0 if dead else most / width * rng.choice((.6, 2.0, 3.2))]
    put(port_hud.ENEMIES + 0x50, "Q", 0)
    put(port_hud.BOSS_POINTER, "I", port_hud.BOSS)
    put(port_hud.NOTICE_POINTER, "I", port_hud.NOTICE)
    end = left if dead else left + width
    ram[port_hud.NOTICE:port_hud.NOTICE + port_hud.NOTICE_SIZE] = bytes(port_hud.NOTICE_SIZE)
    put(port_hud.NOTICE + 0x44, "2f2i3f", end, end, end, 0, 1.0, 1.0, 1.0)
    put(port_hud.NOTICE + 0x60, "3i", 0x80, 0x80, 0x80)
    put(port_hud.NOTICE + 0x6C, "i", 30)
    put(port_hud.NOTICE + 0x78, "i", 1)
    ram[0x006CB7D0:0x006CB850] = bytes(0x80)
    put(TEXT_TABLE, "I", 0)


class HudDraw:
    def __init__(self, ram, listing, numbers, fakes=None):
        """`listing`: as globais que o lado nativo lê (nome, tamanho, tipo). `numbers`: endereço do objeto -> número.
        `fakes` nulo = savestate: os textos, os poderes e os ícones saem dos métodos do jogo."""
        self.ram, self.listing, self.numbers, self.ran = ram, listing, numbers, set()
        self.saved = fakes is None
        self.fakes = self.read_fakes() if self.saved else fakes
        self.powers = [word(ram, POWERS + 4 * i) for i in range(POWER_COUNT)]
        self.blocks, self.poses, self.joined = {}, [], None
        self.saving = self.fakes["saving"]
        self.created = False
        struct.pack_into("<I", ram, WINDOW + 0x64C, TABLE + 0x100)
        struct.pack_into("<i", ram, WINDOW + 0x52C, self.fakes["key"])
        struct.pack_into("<i", ram, WINDOW + 0xDE4, self.fakes["buttons"])
        for method in (15, 19):
            struct.pack_into("<2I", ram, TABLE + 0x100 + 8 * method, 0, CODE + 0x100 + 0x10 * method)
        struct.pack_into("<2I", ram, TABLE + 0x18, 0, CODE)
        if self.saved:  # todos os poderes passam a ter o preço falso
            for at in self.powers[1:]:
                struct.pack_into("<I", ram, at + POWER_TABLE, TABLE + 0x80)
            struct.pack_into("<hhI", ram, TABLE + 0x80 + 0x20, 8, 0, CODE + 0x20)
            struct.pack_into("<I", ram, self.fakes["table"], TABLE)
        self.collect()

    def read_fakes(self):
        ram = self.ram
        machine = ee_interp.Machine(bytearray(ram))

        def method(this, slot, *arguments):
            entry = word(ram, this) + slot
            return machine.call(word(ram, entry + 4), this + value(ram, entry, "h"), *arguments, gp=GP) & 0xFFFFFFFF

        table, texts, heroes, icons = word(ram, TEXT_TABLE), {}, [], [0] * 4
        keys = [SAVE_KEY]
        link = word(ram, 0x003FBB98)
        if link:
            keys.append(word(ram, word(ram, link + 0xC) + 0x2C))
        for key in keys:
            text = method(table, 0x18, key, 0)
            if text:
                texts[string(ram, key).decode()] = text
        for i in range(word(ram, 0x003F85F8)):
            actor, partner = struct.unpack_from("<2I", ram, PLAYERS + PLAYER_SIZE * i + 0x6C)
            if actor:
                heroes.append(actor)
            if partner:
                icons[i] = method(partner, 0x30)
        return {"texts": texts, "table": table, "powers": [10.0 * (i % 9 + 1) for i in range(1, POWER_COUNT)], "saving": 3,
                "create": 1, "key": 77, "buttons": 1, "heroes": heroes, "icons": icons}

    def add(self, at, size, pointers=(), compared=False):
        """Um pedaço da memória do console, com a posição dos ponteiros; `compared`: conferido no fim de cada quadro."""
        if at and size:
            before = self.blocks.get(at, (0, frozenset(), False))
            self.blocks[at] = (max(size, before[0]), before[1] | frozenset(pointers), compared or before[2])
        return at

    def merged(self):
        """Os pedaços que se sobrepõem viram um só: [(endereço, tamanho, ponteiros, conferido)]."""
        if self.joined is None:
            self.joined = []
            for at, (size, pointers, compared) in sorted(self.blocks.items()):
                pointers = {at + k for k in pointers}
                if self.joined and at < self.joined[-1][1]:
                    last = self.joined[-1]
                    last[1], last[2], last[3] = max(last[1], at + size), last[2] | pointers, last[3] or compared
                else:
                    self.joined.append([at, at + size, pointers, compared])
            self.joined = [(at, end - at, sorted(p - at for p in pointers), compared) for at, end, pointers, compared in self.joined]
        return self.joined

    def add_image(self, at):
        self.add(at, 4)

    def add_font(self, at):
        ram = self.ram
        if not at or at in self.blocks:
            return
        count, glyphs, pairs, info = value(ram, at, "h"), *struct.unpack_from("<3I", ram, at + 8)
        self.add(at, 0x214, (8, 0xC, 0x10))
        self.add(glyphs, 16 * count)
        last = 0
        for number in range(count):
            pair = value(ram, glyphs + 16 * number + 0xE, "h")
            while pair >= 0 and value(ram, pairs + 6 * pair + 2, "H") == number:
                pair += 1
            last = max(last, pair)
        self.add(pairs, 6 * last + 6)
        self.add(info, 0x21A)

    def collect(self):
        """Tudo o que as globais apontam."""
        ram = self.ram
        for name, size, kind in self.listing:
            start = int(name[2:], 16)
            if kind == POWER_ICONS:
                for at in range(start, start + size, 0x18):
                    self.add_image(word(ram, at)), self.add_image(word(ram, at + 4))
            if kind != POINTERS:
                continue
            for at in range(start, start + size, 4):
                target = word(ram, at)
                if start in (*FONTS, 0x003F7580, 0x003FAAFC):
                    self.add_font(target)
                elif start == 0x003D51A8:
                    self.add(target, len(string(ram, target)) + 1 if target else 0)
                else:
                    self.add_image(target)
        self.frames = next(word(ram, at + 0x10) for at in (LUMPS + LUMP_SIZE * i for i in range(word(ram, LUMP_COUNT)))
                           if string(ram, at) == string(ram, FRAMES_NAME))
        count = value(ram, self.frames, "H")
        self.add(self.frames, 4 + 12 * count, [4 + 12 * i + k for i in range(count) for k in (0, 4)])
        for i in range(count):
            name, image = struct.unpack_from("<2I", ram, self.frames + 4 + 12 * i)
            self.add(name, len(string(ram, name)) + 1)
            self.add_image(image)
        for at in self.fakes["texts"].values():
            end = at
            while value(ram, end, "H"):
                end += 2
            self.add(at, end + 2 - at)

    def text(self):
        """O que read_hud_draw lê."""
        ram, out = self.ram, [len(self.poses), *(v for pose in self.poses for v in pose), len(self.merged())]
        signed = lambda v: ee_interp.signed(v, 32)
        for at, size, pointers, compared in self.merged():
            out += [at, size, int(compared), bytes(ram[at:at + size]).hex(), len(pointers), *pointers]
        out += [bytes(ram[int(name[2:], 16):int(name[2:], 16) + size]).hex() for name, size, _ in self.listing]
        out += [self.frames, POWER_COUNT, bytes(0x20).hex(), 0]
        for at, base in zip(self.powers[1:], self.fakes["powers"]):
            out += [bytes(ram[at + POWER_NAME:at + POWER_NAME + 0x20]).hex(), struct.unpack("<i", struct.pack("<f", base))[0]]
        out += [len(self.fakes["texts"]), *(v for pair in self.fakes["texts"].items() for v in pair)]
        out += [int(word(ram, TEXT_TABLE) != 0), self.fakes["saving"], self.fakes["create"], self.fakes["key"], self.fakes["buttons"]]
        heroes = self.fakes["heroes"]
        out += [len(heroes), *(v for at in heroes for v in (self.numbers[at], value(ram, at + 0x3CC, "i"), value(ram, at + 0x3D8, "h")))]
        out += map(signed, self.fakes["icons"])
        return " ".join(map(str, out))

    def hook(self, machine, log):
        ram, hooks = self.ram, machine.hooks
        self.events = []

        def note(event):
            self.events.append(event)
            log(event)

        def find(_, key, *rest):
            name = string(ram, key).decode()
            note(f"texto:{name}")
            return self.fakes["texts"].get(name, 0)

        def cost(this, level, player, *_):
            number = self.powers.index(this - 8)
            note(f"poder{number}:{ee_interp.signed(level, 32)},{player}")
            product = self.fakes["powers"][number - 1] * ee_interp.signed(level, 32)
            machine.fregs[0] = struct.unpack("<I", struct.pack("<f", product))[0]

        def saving(command, *_):
            note(f"cartao{command}")
            left, self.saving = self.saving, max(self.saving - 1, 0)
            return max(left, 0)

        def make_texts(*_):
            note("textos")
            machine.set_word(TEXT_TABLE, self.fakes["table"])

        def create(title, text, style, *_):
            note(f"janela-nova:{string(ram, title).decode()},{string(ram, text).decode()},{style}")
            return WINDOW if self.fakes["create"] else 0

        hooks[CODE], hooks[CODE + 0x20], hooks[SAVING], hooks[MAKE_TEXTS], hooks[NEW_WINDOW] = find, cost, saving, make_texts, create
        hooks[CODE + 0x100 + 0x10 * 15] = lambda _, a, *r: note(f"pronta{a}")
        hooks[CODE + 0x100 + 0x10 * 19] = lambda _, a, b, *r: note(f"mostra{a},{b}")
        hooks[STRLEN] = lambda at, *_: len(string(*self.where(machine, at)))
        hooks[CODE + 0x30] = lambda this, *_: word(ram, this + 4)

    @staticmethod
    def where(machine, address):
        return (machine.pad, address - 0x70000000) if address >= 0x70000000 else (machine.ram, address)

    def snapshot(self):
        ram, self.events = self.ram, []
        players = []
        for i in range(2):
            at = PLAYERS + PLAYER_SIZE * i
            life, most, reserve = struct.unpack_from("<3f", ram, at + 0xC)
            actor = word(ram, at + 0x6C)
            hero = value(ram, at, "i")
            players.append({"life": life, "most": most, "reserve": reserve, "points": value(ram, at + 6, "b"), "flash": value(ram, at + 7, "b"),
                            "boost": value(ram, actor + 0x3CC, "i") if actor else 0, "extra": value(ram, actor + 0x3D8, "h") if actor else 0,
                            "slots": sum(value(ram, at + 0x8C + 8 * j, "i") > 0 for j in range(5)), "energy": value(ram, at + 0x44, "f"),
                            "recharge": struct.unpack_from("<2f", ram, 0x003A5CE0 + 0x78 * hero + 8) if 0 <= hero < 14 else (0, 1)})
        notice = word(ram, 0x003F79B0)
        alphas = struct.unpack_from("<2i", ram, notice + 0x64) if notice else (0, 0)
        links = [word(ram, a) for a in (0x003FAD40, 0x003FAD48)]
        return {"players": players, "alphas": alphas, "links": links, "menu": bytes(ram[0x003F7968:0x003F796A]),
                "phase": bytes(ram[0x003F7970:0x003F7972]), "boss": word(ram, 0x003FBB98), "invite": value(ram, 0x003F7982, "h"),
                "shown": value(ram, 0x003FAD52, "h"), "tries": value(ram, 0x003FAD4C, "b"), "pending": value(ram, 0x003F798C, "b"), "scene": ram[0x003F7D52],
                "visible": not any(word(ram, a) for a in (0x003F7884, 0x003F6ED0, 0x003F72B4, 0x003FAFE4)) and not ram[0x003F78BF]
                and word(ram, word(ram, 0x003FABF8) + 0x34) in (1, 2, 3, 7),
                "fade": value(ram, notice + 0x6C, "i") if notice else 0, "marker": value(ram, 0x003F75B8, "i"),
                "unplugged": value(ram, 0x003F85F8, "i") > 1 and not any(value(ram, 0x005ECA50 + 0x38 * i + 4, "i") for i in range(2)),
                "cursor": word(ram, 0x003FAA68) - word(ram, 0x003FAA64), "capacity": value(ram, 0x003F7318, "i"),
                "cheap": value(ram, 0x004C0120, "B") & 4 or word(ram, 0x003F6E40)}

    def note(self, before, packets, methods, alone):
        """O que o desenho fez no quadro. `packets`: as imagens dos pacotes enviados; `methods`: os das
        janelas que rodaram."""
        if not alone:
            return
        ram, after = self.ram, self.snapshot_after()
        add = lambda name, condition: self.ran.add(name) if condition else None
        drew = lambda *at: any(word(ram, a) in packets for a in at if word(ram, a))
        add("texto", any(word(ram, word(ram, a) + 0x10) in packets for a in FONTS))
        frame = [word(ram, self.frames + 8 + 12 * i) for i in range(value(ram, self.frames, "H"))]
        framed = any(at in packets for at in frame)
        add("moldura", framed)
        add("convite", framed and before["invite"] > 0)
        add("sem espaço", before["capacity"] - (before["cursor"] >> 3) < 3000 and before["visible"] and not drew(0x003F7920, 0x003F7924))
        add("barra do chefe", drew(0x003F7904))
        boss = word(ram, before["boss"] + 0xC) if before["boss"] else 0
        add("chefe morreu", boss and drew(0x003F7904) and value(ram, word(ram, 0x003F79B0) + 0x6C, "i") < before["fade"])
        add("janela a refazer", before["pending"] and before["marker"] != 0 and after["marker"] == 0)
        enemy = drew(0x003F790C)
        add("inimigo 1", enemy and drew(0x003F7914))
        add("inimigo 2", enemy and drew(0x003F7918))
        for i, player in enumerate(before["players"]):
            if not drew(0x003F7920 + 4 * i):
                continue
            alive = player["life"] > 0
            add("painel", True)
            add("anel", alive and drew(0x003F78EC))
            add("recarga zerada", alive and drew(0x003F78EC) and player["recharge"][1] == 0)
            add("pouca vida", alive and player["life"] < player["most"] * .3)
            add("herói morto", not alive)
            add("reserva", player["life"] < player["reserve"] and player["extra"] > 0 and drew(0x003F78DC))
            add("pontos", alive and player["points"] > 0 and not player["boost"] and drew(0x003F78E4))
            add("pontos piscando", alive and player["points"] > 0 and player["flash"] and not player["boost"])
            add("bônus", alive and player["boost"] and drew(0x003F78E8))
            if before["menu"][i] and drew(0x003F793C):
                add("menu de poderes", True)
                add("cinco poderes", player["slots"] == 5 and drew(0x003F7940))
                for event in self.events:
                    if event.startswith("poder"):
                        number, rest = event[5:].split(":")
                        level, who = map(int, rest.split(","))
                        if who == i and not before["cheap"] and self.fakes["powers"][int(number) - 1] * level > player["energy"]:
                            add("poder caro", True)
                            name = string(ram, self.powers[int(number)] + POWER_NAME).lower()
                            for j in range(player["slots"]):
                                at = 0x00575AD8 + 0x18 * (5 * i + j)
                                if string(ram, at + 8).lower() == name:
                                    add("poder sem imagem", not word(ram, at + 4))
                                    break
            add("menu abriu", before["phase"][i] == 1 and after["phase"][i] == 0)
            add("menu fechou", before["phase"][i] == 2 and after["phase"][i] == 0)
        add("parceiro", drew(0x003A5598, 0x003A559C, 0x003A55A0))
        saving = drew(0x003F78F8)
        add("gravando", saving)
        add("aviso de gravação", saving and any(e == "texto:gschksv" for e in self.events))
        add("gravação sumindo", saving and before["shown"] < 60 and after["shown"] < before["shown"])
        created = [e for e in self.events if e.startswith("janela-nova")]
        add("janela nova", created and self.fakes["create"])
        add("dois sem controle", before["unplugged"] and created)
        add("sem janela nova", created and not self.fakes["create"])
        add("janela conhecida", before["scene"] and before["pending"] and after["pending"] and after["marker"] == 7)
        add("janela perdida", before["pending"] and not after["pending"])
        add("aviso adiado", not created and not before["pending"] and after["pending"])
        add("janela desenhada", 11 in methods)
        add("textos criados", "textos" in self.events)
        add("texto que falta", any(e.startswith("texto:") and e[6:] not in self.fakes["texts"] for e in self.events))
        if packets:
            interlaced, whole = value(ram, 0x003F7374, "b"), word(ram, 0x003F7334)
            add("quadro inteiro", whole)
            add("progressivo", not interlaced)
            add(f"campo {word(ram, FIELD) & 1}", interlaced and not whole)

    def snapshot_after(self):
        return {"phase": bytes(self.ram[0x003F7970:0x003F7972]), "shown": value(self.ram, 0x003FAD52, "h"),
                "pending": value(self.ram, 0x003F798C, "b"), "marker": value(self.ram, 0x003F75B8, "i")}

    def state(self):
        """Como print_hud_draw."""
        ram = self.ram
        fields = ["desenho", *(bytes(ram[int(name[2:], 16):int(name[2:], 16) + size]).hex() for name, size, _ in self.listing)]
        window = bytearray(ram[WINDOW:WINDOW + 0xDEC])
        action = word(window, 0xC04) == CLOSE_BUTTON
        for at in (0x64C, 0xC04):
            window[at:at + 4] = bytes(4)
        total = 0x811C9DC5
        for byte in window:
            total = (total ^ byte) * 0x01000193 & 0xFFFFFFFF
        return " ".join([*fields, str(int(action)), str(total)])
