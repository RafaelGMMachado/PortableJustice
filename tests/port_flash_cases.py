"""Filmes, retratos e personagens inventados para a tarefa "flashPlayerDraw" (tests/port_flash_draw.py)."""
import math
import random
import struct

import port_flash_draw as flash
import port_flash_movies as movies
import port_flash_scripts
import port_hud_draw
import port_models
import port_particle_draw

AREA, AREA_END = 0x01DC0000, 0x01F00000
SEEDS = 120
KINDS = ("formas", "textos", "botoes", "rolante", "retratos", "personagens")
PLAYERS_SHOWN, ACTORS = 0x003FABF0, flash.PLAYERS
WORDS = ("Liga", "da", "Justiça", "a", "Mongul", "iniciar jogo", "1 2 3", "opções-de-som", "x", "Superman e Batman", "pressione START", "")


class Area(port_hud_draw.Area):
    def __init__(self, ram):
        self.ram, self.at = ram, AREA

    def put(self, data, align=16):
        at = self.at = (self.at + align - 1) // align * align
        assert at + len(data) <= AREA_END, "o filme inventado não cabe"
        self.ram[at:at + len(data)] = data
        self.at += len(data)
        return at


class Scripts(port_flash_scripts.Film):
    """Os quadros dos filmes: comandos e scripts, sem os que podem não acabar."""
    simple = True

    def __init__(self, movie):
        super().__init__(movie.ram, random.Random(movie.number), 0)
        self.movie = movie
        self.items = [self.made(movie.shape), self.made(movie.empty)]

    def made(self, build, *arguments):
        """Algo do filme, com o sorteio dos scripts."""
        movie = self.movie
        movie.rng, before = self.rng, movie.rng
        result = build(*arguments)
        movie.rng = before
        return result

    def put(self, data):
        return self.movie.area.put(data)

    def text(self, number, name):
        at = self.made(self.movie.text)
        self.write(at + 4, "H", number)
        self.write(at + 0x90, "I", self.string(name) if name else 0)
        return at


class Movie:
    def __init__(self, ram, rng, kind, number=0):
        self.ram, self.rng, self.kind, self.number, self.area = ram, rng, kind, number, Area(ram)
        self.still = False  # o próximo sprite fica no lugar, para o texto dele cair na tela
        self.fonts = [port_hud_draw.random_font(self.area, rng) for _ in range(2)]
        for at in (0x003F7580, *(port_hud_draw.FONTS[1:] if kind else ())):
            self.write(at, "I", rng.choice(self.fonts))
        self.scripts, self.made = Scripts(self), []

    def write(self, at, form, *values):
        struct.pack_into("<" + form, self.ram, at, *values)

    def chance(self, p):
        return self.rng.random() < p

    def float(self, value):
        return self.area.put(struct.pack("<f", value), 4)

    def matrix(self):
        rng, turn = self.rng, self.rng.choice((0, 0, 0, rng_angle(self.rng)))
        a, b = rng.choice((1.0, 1.0, rng.uniform(-1.5, 1.5))), rng.choice((1.0, 1.0, rng.uniform(.2, 1.5)))
        c, s = math.cos(turn), math.sin(turn)
        return struct.pack("<6f", a * c, a * s, -b * s, b * c, rng.uniform(-60, 300), rng.uniform(-40, 200))

    def colour(self):
        rng = self.rng
        scale = [rng.choice((1.0, 1.0, rng.uniform(-.2, 1.4))) for _ in range(4)]
        add = [rng.choice((0.0, 0.0, 0.0, rng.uniform(-200, 200))) for _ in range(4)]
        if self.chance(.2):  # um a menos que zero, que tem de virar zero
            k = rng.randrange(4)
            scale[k], add[k] = 0.0, -1.0
        return self.area.put(struct.pack("<8fi", *scale, *add, rng.randrange(3)))

    # --- a árvore do filme -----------------------------------------------------------------------------------
    def sprite(self, depth, things=None, held=False, clipped=False):
        """`held`: preso por todos os campos, ou por nenhum. `clipped`: com o recorte dele valendo para as máscaras."""
        rng, area = self.rng, self.area
        at = area.put(bytes(0xC8))
        if held:
            full = self.number // len(KINDS) % 2
            fields = [self.float(value) if full else 0 for value in (10.0, 20.0, .5, 2.0, .5, 360.0 if self.number // len(KINDS) % 4 == 3 else 30.0)]
            self.write(at + 0x94, "I", area.put(struct.pack("<7I", *fields, self.words(False) if full else 0)))
        elif not self.still and self.chance(.3):  # onde o sprite está preso: posição, escala, transparência e giro
            fields = [self.float(rng.uniform(-50, 200)) if self.chance(.5) else 0 for _ in range(2)]
            fields += [self.float(rng.uniform(.3, 2)) if self.chance(.5) else 0 for _ in range(2)]
            fields += [self.float(rng.uniform(0, 1)) if self.chance(.6) else 0]
            fields += [self.float(rng.choice((-400.0, -90.0, 0.0, 45.0, 359.9, 360.0, 800.0, rng.uniform(-700, 700)))) if self.chance(.6) else 0]
            self.write(at + 0x94, "I", area.put(struct.pack("<7I", *fields, self.words(False) if self.chance(.5) else 0)))
        if clipped or self.chance(.35):
            x, y = rng.uniform(0, 300), rng.uniform(0, 200)
            self.write(at + 0x4C, "I", area.put(struct.pack("<24x4fi", x, x + rng.uniform(1, 300), y, y + rng.uniform(1, 200), 1 if clipped else rng.choice((0, 1, 1)))))
        # O relógio: a maioria parada; as outras passam de quadro.
        frames = rng.choice((1, 1, 2, 5))
        self.write(at + 0x54, "4H", frames, 0, rng.randrange(frames + 1), rng.randrange(frames + 1))
        self.write(at + 0x60, "i", rng.choice((0, 1, 1)))
        self.write(at + 0x78, "2I", rng.randrange(40, 100), rng.choice((0, 20, 1000)))
        self.write(at + 0xB0, "2i", rng.choice((0, 0, 1)), int(self.still or self.chance(.93)))
        inside, children = len(self.made), []
        self.nodes(at, things if things is not None else [self.thing(depth) for _ in range(rng.randrange(0, 6))])
        for start, size in ((0x88, 0x10), (0xB8, 8)):  # os filhos, que o reinício reinicia, e o que ele solta
            if self.chance(.3):
                items = [area.put(bytes(size)) for _ in range(rng.randrange(1, 3))]
                self.write(at + start, "I", items[0])
                for item, after in zip(items, (*items[1:], 0)):
                    if size == 0x10:
                        child = self.sprite(9, [])
                        thing = self.scripts.made(self.holder, child)
                        children.append((self.scripts.rng.choice(port_flash_scripts.NAMES), thing, child))
                        self.write(item, "2I", child, thing)
                        self.write(child + 0xC0, "I", self.scripts.string(children[-1][0]))
                    else:
                        self.write(item, "I", area.put(b"\1\0\0\0") if self.chance(.7) else 0)
                    self.write(item + size - 4, "I", after)
        for child in self.made[inside:] if depth else self.made:
            if not struct.unpack_from("<I", self.ram, child + 0x84)[0]:
                self.write(child + 0x84, "I", at)
        self.scripts.frames(at, [(None, self.scripts.commands(children) if self.scripts.chance(.7) else 0) for _ in range(frames)])
        self.made.append(at)
        return at

    def nodes(self, sprite, things):
        """Os nós saem de blocos de quatro; os que sobram ficam na lista dos livres."""
        rng, size, per = self.rng, 0x28, 4
        slabs = [self.area.put(bytes(size * per)) for _ in range(len(things) // per + rng.randrange(1, 3))]
        heads = [self.area.put(bytes(8)) for _ in slabs]
        for head, slab, after in zip(heads, slabs, (*heads[1:], 0)):
            self.write(head, "2I", after, slab)
        cells = [slab + size * i for slab in slabs for i in range(per)]
        nodes, free = cells[:len(things)], cells[len(things):]
        for cell, after in zip(free, (*free[1:], 0)):
            self.write(cell, "I", after)
        self.write(sprite + 4, "2I2i", heads[0], free[0] if free else 0, per, size)
        self.write(sprite + 0x1C, "2i", len(heads), len(things))
        self.write(sprite, "I", nodes[0] if nodes else 0)
        for i, (node, thing) in enumerate(zip(nodes, things)):
            self.write(node, "IH2xQH2x", thing, i + 1 if self.chance(.9) else 0, rng.getrandbits(rng.choice((16, 16, 63, 64, 64))), rng.choice((*range(8), 9, 9)))
            self.write(node + 0x14, "4I", self.area.put(self.matrix()) if not self.still and self.chance(.8) else 0, self.colour() if self.chance(.6) else 0,
                       nodes[i - 1] if i else 0, nodes[i + 1] if i + 1 < len(nodes) else 0)

    def thing(self, depth):
        rng = self.rng
        if self.chance(.08):
            return 0
        kind = rng.choice({"formas": "ffffmmos", "textos": "tttttf", "botoes": "bbbbfts"}.get(self.kind, "fftbsv"))
        if depth >= 2 and kind in "bs":
            kind = "f"
        return {"f": self.shape, "m": lambda: self.shape(True), "o": self.morph, "t": self.text, "v": self.empty,
                "b": lambda: self.button(depth), "s": lambda: self.nested(depth)}[kind]()

    def start(self, kind, table, size=0x90, mask=False):
        rng = self.rng
        at = self.area.put(bytes(size))
        self.write(at, "i", kind)
        self.write(at + 0x10, "i", int(mask))
        x, y = rng.uniform(-20, 200), rng.uniform(-20, 200)
        self.write(at + 0x18, "4fi", x, x + rng.uniform(0, 300), y, y + rng.uniform(0, 200), rng.choice((0, 0, 1)))
        self.write(at + 0x2C, "I", table)
        return at

    def morph(self):
        """Uma forma do tipo 1: a posição entre os dois desenhos sai da cor do nó."""
        at = self.shape()
        self.write(at, "i", 1)
        return at

    def empty(self, mask=False):
        return self.start(4, self.rng.choice((0x003C7990, 0x003C7BA0)), mask=mask or self.chance(.3))

    def nested(self, depth):
        at = self.start(3, movies.SPRITE)
        self.hold(at, self.sprite(depth + 1))
        return at

    def hold(self, at, sprite):
        self.write(at + 0x30, "I", sprite)
        self.write(sprite + 0xBC, "I", at)

    def holder(self, sprite):
        at = self.start(3, movies.SPRITE)
        self.hold(at, sprite)
        return at

    def shape(self, mask=False):
        rng, area = self.rng, self.area
        at, parts = self.start(0, movies.SHAPE, mask=mask), []
        x, y = rng.uniform(-20, 200), rng.uniform(-20, 200)
        self.write(at + 0x80, "4f", x, x + rng.uniform(0, 300), y, y + rng.uniform(0, 200))
        for _ in range(rng.randrange(0, 4)):
            part = area.put(bytes(0x44))
            parts.append(part)
            ram_matrix = self.matrix()
            self.ram[part + 0x1C:part + 0x1C + 24] = ram_matrix
            if self.chance(.5):
                width, height = rng.randrange(1, 257), rng.randrange(1, 257)
                self.write(part, "i", 0x40)
                self.write(part + 0x18, "I", area.put(struct.pack("<48x2f2h", width, height, 16 * width, 16 * height) + bytes(4)))
                continue
            groups = [area.put(bytes(12)) for _ in range(rng.randrange(0, 4))]
            self.write(part + 0x3C, "I", groups[0] if groups else 0)
            for group, after in zip(groups, (*groups[1:], 0)):
                count = rng.randrange(0 if group != groups[0] else 1, 5)
                colour = rng.choice((0xFF000000, 0xFE000000, 0x80000000, 0)) | rng.getrandbits(24)
                data = b"".join(struct.pack("<2f8xq8x", rng.uniform(-300, 700), rng.uniform(-300, 600), colour) for _ in range(3 * count))
                self.write(group, "i2I", count, area.put(data or bytes(0x20)), after)
        if parts:
            self.write(at + 0x78, "I", parts[0])
            for part, after in zip(parts, (*parts[1:], 0)):
                self.write(part + 0x40, "I", after)
        return at

    def pressed(self):
        """Um botão que acaba de mudar de estado, com um sprite preso, um texto e uma forma: os três recomeçam."""
        at, area = self.start(8, movies.BUTTON), self.area
        records = [area.put(bytes(0x30)) for _ in range(4)]
        inner = self.start(8, movies.BUTTON)  # o de dentro só perde o que guardava
        self.write(inner + 0x50, "2q3i", *(self.rng.getrandbits(63) for _ in range(2)), 4, 4, 4)
        things = self.start(3, movies.SPRITE), self.text(), self.shape(), inner
        self.write(things[0] + 0x30, "I", self.sprite(9, [self.shape()], held=True))
        self.write(at + 0x38, "I", records[0])
        self.write(at + 0x60, "3i", 1, 1, 2)
        for record, thing, after in zip(records, things, (*records[1:], 0)):
            self.write(record, "2I", 7, thing)
            self.ram[record + 0x10:record + 0x28] = self.matrix()
            self.write(record + 0x28, "2I", self.colour(), after)
        return at

    def button(self, depth):
        rng, area = self.rng, self.area
        at, records = self.start(8, movies.BUTTON), [area.put(bytes(0x30)) for _ in range(rng.randrange(0, 5))]
        self.write(at + 0x38, "I", records[0] if records else 0)
        state = rng.choice((1, 2, 4))
        self.write(at + 0x60, "3i", state, rng.choice((1, 2, 4)), state if self.chance(.5) else 8)
        for record, after in zip(records, (*records[1:], 0)):
            self.write(record, "2I", rng.choice((7, 7, 1, 2, 4, 0)), self.thing(depth + 1))
            self.ram[record + 0x10:record + 0x28] = self.matrix()
            self.write(record + 0x28, "2I", self.colour(), after)
        return at

    def words(self, wide, lines=None):
        """Um texto terminado em zero; as letras são do Latin-1."""
        rng = self.rng
        text = rng.choice(("\n", "\n", "\n\n")).join(" ".join(rng.choice(WORDS) for _ in range(rng.randrange(1, 5)))
                                                   for _ in range(lines or rng.choice((1, 1, 2, 3))))
        return self.area.put(text.encode("utf-16-le") + b"\0\0" if wide else text.encode("latin-1") + b"\0", 4)

    def plain_text(self, number):
        """Um texto à vista, com cada alinhamento, tamanho de letra, quebra na largura e fim de linha."""
        side, wide, wrap, lines, narrow = number % 3, number // 3 % 2, number // 6 % 2, 1 + number // 12 % 2, number // 24 % 2
        at = self.text()
        self.write(at + 0x28, "i", 0)
        self.write(at + 0x50, "2f", 200.0, 0.5)
        self.write(at + 0x58, "I", 0x20 * wrap)
        self.write(at + 0x60, "2bB", 0, 0, side)
        self.write(at + 0x6C, "i", (0 if wide and lines == 1 else 40) if narrow else 100 if number >= 48 else 200)
        self.write(at + 0x7C, "f", -1.0)
        letters = ("\n" * (1 + narrow)).join(["Superman e opções-de-som 1 2 3"] * lines)
        text = self.area.put(letters.encode("utf-16-le") + b"\0\0" if wide else letters.encode("latin-1") + b"\0", 4)
        self.write(at + 0x98, "3I", 0 if wide else text, 0, text if wide else 0)
        return at

    def text(self):
        rng = self.rng
        at = self.start(5, movies.TEXT, 0xA8)
        self.write(at + 0x18, "4fi", *rng.choice(((100.0, 500.0, 50.0, 400.0), (0.0, 640.0, 0.0, 448.0), (200.0, 300.0, 100.0, 180.0), (-20.0, 300.0, 0.0, 100.0),
                                                 (10.0, 700.0, 0.0, 100.0), (10.0, 300.0, -40.0, 100.0), (10.0, 300.0, 0.0, 500.0), (700.0, 90.0, 0.0, 90.0),
                                                 (0.0, -90.0, 0.0, 90.0), (10.0, 90.0, 500.0, 90.0), (10.0, 90.0, 0.0, -90.0))),
                   rng.choice((0, 1, 1)))
        self.write(at + 0x34, "f", rng.uniform(20, 400))
        self.write(at + 0x40, "6f", 1.0, 0.0, 0.0, 1.0, rng.uniform(-50, 300), rng.uniform(-.5, 3))
        self.write(at + 0x58, "IH", rng.choice((0, 0x20, 0x40, 0x60, 0x20)) | rng.choice((0, 0x100)), rng.choice((300, 320, 420, 18)))
        self.write(at + 0x60, "2bB", rng.choice((0, 0, 1, -2)), rng.choice((0, 0, 5, -5)), rng.choice((0, 1, 2)))
        self.write(at + 0x6C, "i", rng.choice((40, 60, 150, 300, 2000)))
        self.write(at + 0x74, "3f", rng.uniform(8, 40), 0.0, rng.choice((-1.0, 0.0, 30.0, 200.0)))
        self.write(at + 0x80, "2q", *(rng.choice((0xFFFFFFFF, rng.getrandbits(32))) for _ in range(2)))
        form = rng.choice(("largo", "largo", "estreito", "estreito", "nenhum", "vazio", "dois"))
        empty = lambda: self.area.put(bytes(4))
        source = [self.words(False) if self.chance(.5) else rng.choice((0, empty())), self.words(True) if self.chance(.3) else rng.choice((0, 0, empty()))]
        narrow = {"estreito": self.words(False), "dois": self.words(False), "vazio": empty()}.get(form, 0)
        self.write(at + 0x94, "4I", source[0], narrow, source[1], {"largo": self.words(True), "dois": self.words(True), "vazio": empty()}.get(form, 0))
        return at

    def movie(self, count):
        rng, area = self.rng, self.area
        items = [area.put(bytes(0x50)) for _ in range(count)]
        for i, item in enumerate(items):
            things = None
            if self.kind == "textos" and i == 0:
                edges = ((10.0, 700.0, 0.0, 440.0), (10.0, 600.0, 500.0, 440.0), (10.0, 600.0, 0.0, 500.0), (700.0, 600.0, 0.0, 440.0), (10.0, 600.0, 0.0, 440.0))
                outside = self.plain_text(self.number // len(KINDS))
                self.write(outside + 0x18, "4fi", *edges[self.number // len(KINDS) % 5], 1)
                things = [outside, *(self.plain_text(self.number // len(KINDS) * 3 + k) for k in range(3))]
                self.still = True
            elif self.kind == "botoes" and i == 0:
                things = [self.pressed(), self.button(0)]
            elif self.kind == "formas" and i == 0 and self.number % 4 == 0:
                things = [self.shape(), self.shape(True), self.morph(), self.shape()]
            elif self.kind == "formas" and i == 0 and self.number % 4 == 2:
                things = [self.shape(True), self.shape(), self.empty(True), self.shape(), self.shape()]
            clipped = self.kind == "formas" and i == 0 and self.number % 8 == 0
            root = self.sprite(0, things, clipped=clipped)
            level = area.put(struct.pack("<8x2I", root, root))
            self.write(item, "I", level)
            self.ram[item + 0x24:item + 0x2B] = f"_level{i}".encode()
            for sprite in self.made:
                self.write(sprite + 0x8C, "I", level)
            self.made.clear()
            self.still = False
            self.write(item + 0x48, "2I", items[i + 1] if i + 1 < count else 0, items[i - 1] if i else 0)
        return area.put(struct.pack("<I", items[0] if items else 0))

    def scroll(self, number):
        rng, at, lines = self.rng, flash.SCROLL, []
        for i in range(rng.randrange(3, 12)):
            text = [self.words(True, rng.choice((1, 1, 2))) for _ in range(2)]
            kind = 0 if i < 3 else rng.choice((0, 1, 1, 2))  # título, texto ou nenhum dos dois
            if i == 2 and self.chance(.3):
                kind = 1
            title, body = ((text[0], text[1] if self.chance(.3) else 0), (0, text[1]), (0, self.area.put(bytes(4))))[kind]
            if i > 2 and number % 8 == 3:  # longe da tela, uma linha pode não ter texto nenhum
                title = body = 0
            lines.append(self.area.put(struct.pack("<2If", title, body, 5.0 if not title and not body else rng.choice((0.0, 20.0, 60.0, 400.0))) + bytes(4)))
        for line, after in zip(lines, (*lines[1:], 0)):
            self.write(line + 0xC, "I", after)
        size = rng.uniform(12, 25)
        self.write(at, "I6f6i", lines[0], -9000.0 if number % 8 == 3 else rng.choice((rng.uniform(-300, 400), rng.uniform(0, 200), -2000.0)), 0.0, rng.uniform(0, 20), size, size + 3, size + 5,
                   320, rng.choice((150, 260)), 21, 500, 0, rng.choice((1, 2)))
        self.write(at + 0x34, "3i4i2II", rng.choice((0, 0, 1)), int(number % 32 != 9), int(number % 32 == 27), 190, 450, 195, 386,
                   rng.getrandbits(32), rng.getrandbits(32), rng.choice(self.fonts))
        # A ordem no console é x, largura, alto e baixo.
        self.write(at + 0x40, "4i", *rng.choice(((190, 450, 195, 386), (0, 640, 0, 448))))
        if number % 8 == 5:  # o título, alto, começa acima da tela
            self.write(at + 4, "f", rng.uniform(-150, -10)), self.write(at + 0x48, "i", 0), self.write(lines[0] + 8, "f", 400.0)

    # --- os personagens --------------------------------------------------------------------------------------
    def model(self, capsules=False):
        """Encaixes, cápsulas e pontos; o resto do arquivo é do desenho, que é fronteira."""
        rng = self.rng
        data = bytearray(0x80)
        struct.pack_into("<QH", data, 0x40, rng.choice((rng.getrandbits(64), rng.getrandbits(31) | (1 << 64) - (1 << 31))), 0x100 if capsules else rng.choice((0, 2)))
        place = lambda: len(data) // 16

        def close():
            data.extend(bytes(-len(data) % 16))

        struct.pack_into("<H", data, 0x5C, place())
        for _ in range(18):
            turn = [rng.uniform(-1, 1) for _ in range(9)]
            data.extend(struct.pack("<i12f", rng.randrange(-1, 26), *turn, *(rng.uniform(-30, 30) for _ in range(3))))
        close()
        struct.pack_into("<H", data, 0x5E, place())
        points = rng.choice((3, 50, 99))
        if capsules:
            for i in range(rng.randrange(0, 5)):
                data.extend(struct.pack("<8h", i, *(rng.randrange(points + 2) for _ in range(2)), *(rng.randrange(1, 30) for _ in range(5))))
        data.extend(struct.pack("<h14x", -1))
        # Os pontos, em grupos; um pedaço de 45 pode continuar no seguinte.
        groups, starts, body, left = rng.randrange(1, 4) if points > 3 else 1, [], bytearray(), points
        for number in range(groups):
            take = left if number == groups - 1 else rng.randint(1, left)
            left -= take
            body.extend(bytes(4))
            sizes = [45] * (take // 45) + ([take % 45] if take % 45 else [])
            for i, size in enumerate(sizes):
                body.extend(struct.pack("<iH2x", int(i > 0) * 7, size) + bytes(4))
                for _ in range(size):
                    body.extend(struct.pack("<4h", *(rng.randrange(-900, 900) for _ in range(3)), rng.randrange(1, 256)))
                body.extend(bytes(4))
            body.extend(bytes(4 + (-len(body) - 4) % 8))  # um zero encerra o grupo
            starts.append(len(body) // 8)
            if not left:
                break
        if groups > 1 or rng.random() < .5:
            struct.pack_into("<H", data, 0x30, place())
            table = b"".join(struct.pack("<bBH", rng.choice((-1, 0, 1, 5, 31)), 0, start) for start in starts)
            data.extend(struct.pack("<b", len(starts)) + table)
            close()
        struct.pack_into("<H", data, 0x60, place())
        data.extend(struct.pack("<2i8x", 0, points) + body + bytes(16))
        if not capsules and rng.random() < .1:
            struct.pack_into("<H", data, 0x30, 0), struct.pack_into("<H", data, 0x60, 0)  # sem pontos
        return self.area.put(bytes(data))

    def animation(self, at, frames):
        """Uma animação em andamento, das que os objetos do cenário também usam."""
        rng = self.rng
        ram = self.ram
        ram[at:at + 0x28] = bytes(0x28)
        found, resource = [], port_models.RESOURCES
        while ram[resource] and resource < port_models.NAMES_END:
            if struct.unpack_from("<I", ram, resource + 0x134)[0] == resource + 0x100 + port_models.SOUND_LIST:
                found.append(resource + 0x100)
            resource += port_models.RESOURCE_SIZE
        self.write(at + 4, "2b", int(bool(found) and self.chance(.95)), 1)
        self.write(at + 8, "I", rng.choice(found))
        self.write(at + 0x10, "5f2h", 1.0, 0.0, 1.0, 0.0, rng.choice((0.0, float(rng.randrange(20)))), rng.choice((1, 1, 0x41)), 0)

    def cape(self):
        rng = self.rng
        samples = rng.choice((2, 5, 25))
        at = self.area.put(bytes(rng.getrandbits(8) for _ in range(0x300)) + bytes(0xD4))
        self.write(at + 0x300, "24f", *(rng.uniform(-1, 1) for _ in range(24)))
        self.write(at + 0x39C, "4I", self.area.put(bytes(0x30 * samples)), rng.getrandbits(24), rng.getrandbits(24), samples)
        self.write(at + 0x3B0, "I", rng.choice((0, 3)))
        self.write(at + 0x3CC, "2I", rng.choice((0, 1)), 0x003C6F48)
        return at

    def portraits(self, addresses, number):
        rng = self.rng
        player = number // len(KINDS) % 2
        shown = number % 47 != 4
        self.write(0x003F8058, "i", int(shown or self.chance(.5)))
        self.write(0x003F8038, "2i", int(shown), int(shown))
        self.write(0x003F8064, "i", player)
        self.write(0x003F8060, "2h", rng.randrange(-32768, 32768), rng.randrange(-32768, 32768))
        for i in range(2):
            self.animation(0x0069DDC0 + 0x28 * i, 60)
            self.write(0x0069DE10 + 12 * i, "3f", *(rng.uniform(-1, 1) for _ in range(3)))
            self.write(0x0069DE50 + 8 * i, "Q", rng.getrandbits(64))
            kind = (3, 6, 3, 2)[number // (2 * len(KINDS)) % 4]
            self.write(0x003F8040 + 4 * i, "I", self.model() if self.chance(.85) else 0)
            self.write(0x003F8048 + 4 * i, "I", rng.getrandbits(24))
            self.write(ACTORS + flash.PLAYER_SIZE * i, "i", kind)
            actor = struct.unpack_from("<I", self.ram, ACTORS + flash.PLAYER_SIZE * i + 0x6C)[0]
            assert actor in addresses
            self.write(actor + 0x64, "f", rng.random())
            self.write(actor + 0x494, "f", rng.random())
            self.write(actor + 0x49C, "I", self.cape() if self.chance(.8) else 0)
            self.write(actor + 0x77C, "2I", self.model(self.chance(.8)), rng.getrandbits(24))

    def characters(self, number):
        rng = self.rng
        self.write(PLAYERS_SHOWN, "i", 1 + number // len(KINDS) // 3 % 2)
        self.write(0x003FA934, "i", int(number % 48 != 5))
        self.write(0x003F8058, "i", int(number % 48 != 11))
        self.write(0x003FA948, "i", rng.choice((0, 1, 1, 3)))
        self.write(0x003F6E20, "2h", rng.choice((0, 0x1000, -0x2000)), rng.choice((0, 0x1000)))
        self.write(0x003F6E10, "i", (4, 7, 8)[number // len(KINDS) % 3])
        full = number // len(KINDS) % 3 == 2
        self.write(0x003FA940, "2i", *((3, 3) if full else (rng.randrange(4), rng.randrange(4))))
        for i in range(8):
            line, column = i // 4, i % 4
            self.animation(0x004BFD80 + 0x28 * i, 60)
            self.write(0x004BFFC0 + 8 * i, "Q", rng.getrandbits(64))
            self.write(0x004C0000 + 4 * i, "i", rng.choice((3, 3, 2, 6)))
            near = struct.unpack_from("<h", self.ram, 0x003F6E20 + 2 * line)[0]
            self.write(0x004C0020 + 2 * i, "h", near + 100 if column == 0 else rng.choice((near + rng.randrange(-600, 600), rng.randrange(-30000, 30000))))
            self.write(0x004C0030 + 2 * i, "h", 500 if column == 0 else rng.choice((0, 500, -500)))
            model = self.model(self.chance(.8)) if (full or self.chance(.85)) and column < 3 else 0
            extra = self.model() if self.chance(.5) else 0
            self.write(0x004C0060 + 4 * i, "I", model)
            self.write(0x004C0080 + 4 * i, "I", rng.getrandbits(24))
            self.write(0x004C00A0 + 4 * i, "I", extra)
            self.write(0x004C00C0 + 4 * i, "I", rng.getrandbits(24))
            self.write(0x004C00E0 + 4 * i, "I", self.cape() if self.chance(.4) else 0)
            self.write(0x004C0100 + 4 * i, "i", rng.randrange(2))


def rng_angle(rng):
    return rng.uniform(-math.pi, math.pi)


def put_random_flash(ram, rng, addresses, number=None):
    """`number`: o caso é só desta tarefa. Sem ele, o filme entra junto com o resto e não há personagens."""
    kind = KINDS[number % len(KINDS)] if number is not None else None
    movie = Movie(ram, rng, kind, number or 0)
    write = movie.write
    holders = [movie.movie(rng.choice((1, 1, 2, 3)) if number is not None else 1) for _ in range(1 if number is None else 2)]
    word = lambda at: struct.unpack_from("<I", ram, at)[0]
    write(0x003FA158, "I", holders[0])
    write(0x003FA15C, "I", 0)
    for at in (flash.MOVIE_OPEN, flash.MOVIE):
        if word(at) or number is not None or at == flash.MOVIE and movie.chance(.5):
            write(at, "I", holders[-1] if number is None or number % 50 != 7 or at != flash.MOVIE else 0)
    write(0x003FA170, "I", 100)
    movie.scroll(number or 0)
    write(0x003F7F30, "i", rng.choice((0, 0, 1))) if number is not None else None
    write(0x003FA1A8, "i", rng.choice((0, 0, 1))) if number is not None else None
    write(0x003F7380, "i", 0x11 if number // len(KINDS) >= 16 else 0) if number is not None else None
    write(0x003F8068, "f", rng.uniform(0, 500))
    write(0x003FAC20, "I", movie.area.image(32, 32))
    write(0x003FB1C4, "H", rng.getrandbits(16))
    ram[0x003FB1C6] = rng.getrandbits(8)
    ram[flash.MODE] = 0
    if number is None:
        return
    write(0x003FAB40, "i", int(number % 53 == 8))
    write(flash.SCROLL_ON, "i", int(kind == "rolante" or movie.chance(.1)))
    # A câmera olha para +y, para os personagens e o brilho deles caírem na tela.
    write(port_particle_draw.VIEW, "12f", *(0.01 if i == 5 else 0.0 for i in range(12)))
    write(port_particle_draw.PROJECTION, "16f", 700.0, 0.0, 0.0, 0.0, 0.0, 0.0, 3000.0, 1.0, 0.0, -400.0, 0.0, 0.0, 0.0, 0.0, 90000.0, 400.0)
    if kind in ("retratos", "personagens"):
        ram[flash.MODE] = 3 if kind == "retratos" else 1
        write(0x003F7B04, "i", rng.choice((0, 0, 0, 1)))  # com outra luz já guardada, esta não entra
        if kind == "retratos":
            movie.portraits(addresses, number)
        else:
            movie.characters(number)
