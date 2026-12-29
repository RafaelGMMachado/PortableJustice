"""Arquivos de filme Flash inventados, com todas as marcas que o leitor do jogo conhece (FUN_0032e748), para port_flash_load.

As marcas que nenhum filme do disco usa só aparecem aqui: formas em transição, textos fixos, sons, botões antigos, tabelas de
JPEG, o PlaceObject antigo e o rótulo de um objeto."""
import math
import random
import struct

WORDS = ("oi", "placar", "", "gs1", "gs12345", "cr", "crab", "crabs1234567", "um\rtexto", "a", "nome comprido de verdade")
NUMBERS = (0.0, 1.5, -2.25, 1e10, 0.1)
(END, SHOW, SHAPE, PLACE, REMOVE, BUTTON, JPEG, TEXT, SCRIPT, STREAM, STREAM_BLOCK, SHAPE2, BUTTON_COLOUR, PLACE2, REMOVE2, SHAPE3, TEXT2,
 BUTTON2, EDIT, SPRITE, NAMED, LABEL, STREAM2, MORPH, BITMAP) = (0, 1, 2, 4, 5, 7, 8, 11, 12, 18, 19, 22, 23, 26, 28, 32, 33, 34, 37, 39, 40, 43, 45, 46, 49)
IGNORED = (3, 6, 9, 10, 13, 14, 15, 17, 20, 21, 24, 35, 36, 48, 59, 700)


class Bits:
    def __init__(self):
        self.bits = []

    def put(self, value, count):
        self.bits += [value >> i & 1 for i in range(count - 1, -1, -1)]
        return self

    def signed(self, count_bits, *values):
        """A largura comum e os valores com sinal."""
        width = max([0, *(v.bit_length() + 1 if v >= 0 else (-v - 1).bit_length() + 1 for v in values if v)])
        self.put(width, count_bits)
        for value in values:
            self.put(value, width)
        return self

    def data(self):
        bits = self.bits + [0] * (-len(self.bits) % 8)
        return bytes(int("".join(map(str, bits[i:i + 8])), 2) for i in range(0, len(bits), 8))


def tag(code, body=b"", long=False):
    if long or len(body) >= 0x3F:
        return struct.pack("<HI", code << 6 | 0x3F, len(body)) + body
    return struct.pack("<H", code << 6 | len(body)) + body


def text(value):
    return value.encode("latin-1") + b"\0"


def rect(*values):
    return Bits().signed(5, *values).data()


def star(rng, corners, x, y, size, clockwise):
    """Um polígono que não se cruza."""
    turn, out = rng.random(), []
    for i in range(corners):
        angle, far = 2 * math.pi * (i + turn + rng.random() * .7) / corners, size * rng.uniform(.4, 1)
        out.append((int(x + far * math.cos(angle)), int(y + far * math.sin(angle))))
    return out[::-1] if clockwise else out


class File:
    def __init__(self, rng):
        self.rng, self.items, self.kinds = rng, [], {}

    def chance(self, share):
        return self.rng.random() < share

    def colour(self, alpha):
        return bytes(self.rng.choice((0, 255, self.rng.randrange(256))) for _ in range(4 if alpha else 3))

    def new(self, kind):
        self.items.append(len(self.items) + 1)
        self.kinds[self.items[-1]] = kind
        return self.items[-1]

    def pick(self, *kinds):
        found = [item for item in self.items if not kinds or self.kinds[item] in kinds]
        return self.rng.choice(found) if found and self.chance(.95) else 999  # um número que ninguém tem

    def matrix(self):
        rng, bits = self.rng, Bits()
        for _ in range(2):
            if self.chance(.5):
                bits.put(1, 1).signed(5, rng.randrange(-90000, 90000), rng.choice((0, 65536, rng.randrange(-9000, 9000))))
            else:
                bits.put(0, 1)
        return bits.signed(5, rng.choice((0, rng.randrange(-9000, 9000))), rng.choice((0, rng.randrange(-9000, 9000)))).data()

    def colour_change(self, alpha):
        rng, bits, add, multiply = self.rng, Bits(), self.chance(.6), self.chance(.6)
        bits.put(add, 1).put(multiply, 1)
        values = [rng.randrange(-256, 257) for _ in range((3 + alpha) * (add + multiply))]
        return bits.signed(4, *values).data()

    # --- formas ----------------------------------------------------------------------------------------------
    def styles(self, alpha, fills, lines, pairs=False):
        """As listas de preenchimentos e de linhas; `pairs`: as de uma forma em transição, com tudo em dobro."""
        rng = self.rng

        def count(n):
            return b"\xFF" + struct.pack("<H", n) if self.chance(.1) else bytes([n])

        out = count(fills)
        for _ in range(fills):
            kind = rng.choice((0, 0, 0, 0x10, 0x12, 0x40, 0x41))
            twice = 2 if pairs else 1
            if kind & 0x10:
                stops = rng.randrange(0, 4)
                out += bytes([kind]) + b"".join(self.matrix() for _ in range(twice)) + bytes([stops]) + rng.randbytes(stops * (10 if pairs else 4 + alpha))
            elif kind & 0x40:
                out += bytes([kind]) + struct.pack("<H", rng.choice((0xFFFF, self.pick(BITMAP), self.pick(BITMAP)))) + b"".join(self.matrix() for _ in range(twice))
            else:
                out += bytes([kind]) + self.colour(alpha) + (self.colour(alpha) if pairs else b"")
        out += count(lines)
        for _ in range(lines):
            out += struct.pack("<H", rng.randrange(400)) * (2 if pairs else 1) + (
                bytes(8) if pairs and self.chance(.3) else self.colour(alpha) + (self.colour(alpha) if pairs else b""))
        return out

    def outline(self, bits, points, widths, style):
        """Um contorno: vai ao primeiro canto, troca de estilo e volta a ele. `style`: os dois preenchimentos e a linha, ou None."""
        rng, (x, y) = self.rng, points[0]
        flags = 1
        if style:
            flags |= 2 * (style[0] is not None) | 4 * (style[1] is not None) | 8 * (style[2] is not None)
        bits.put(0, 1).put(flags, 5).signed(5, x, y)
        for value, width in zip(style or (), (widths[0], widths[0], widths[1])):
            if value is not None:
                bits.put(value, width)
        for to_x, to_y in [*points[1:], points[0]]:
            if style and len(points) < 100 and rng.random() < .03:  # outro estilo no meio do contorno
                bits.put(0, 1).put(0x0E, 5)
                for k in (0, 0, 1):
                    bits.put(rng.randrange(widths[2 + k] + 1), widths[k])
            dx, dy = to_x - x, to_y - y
            width = max(v.bit_length() + 1 for v in (dx, dy, 1))
            if rng.random() < .15 and len(points) < 8:  # uma curva quase reta
                half = dx // 2, dy // 2
                rest = dx - half[0], dy - half[1]
                bits.put(1, 1).put(0, 1).put(width - 2, 4)
                for value in (*half, *rest):
                    bits.put(value, width)
            else:
                bits.put(1, 1).put(1, 1).put(width - 2, 4)
                if dx and dy:
                    bits.put(1, 1).put(dx, width).put(dy, width)
                else:
                    bits.put(0, 1).put(not dx, 1).put(dy if not dx else dx, width)
            x, y = to_x, to_y

    def shape(self, kind):
        rng, alpha = self.rng, kind == SHAPE3
        fills, lines = rng.choice((0, 1, 1, 2, 3)), rng.choice((0, 0, 1, 2))
        head = self.styles(alpha, fills, lines)
        widths = fills.bit_length(), lines.bit_length(), fills, lines
        bits, parts = Bits().put(widths[0], 4).put(widths[1], 4), []
        if self.chance(.1):  # uma reta antes de ir a algum lugar
            bits.put(1, 1).put(1, 1).put(8, 4).put(0, 2).put(300, 10)
        for part in range(rng.choice((1, 1, 2, 3))):
            parts.append(bits)
            corners = rng.choice((1, 2, 3, 3, 4, 5, 8, 14, rng.choice((14, 60, 124, 130))))
            clockwise, fill, line = self.chance(.5), rng.randrange(fills + 1), rng.randrange(lines + 1)
            style = [fill, 0] if self.chance(.5) else [0, fill]
            style = None if self.chance(.1) else (*(None if v == 0 and self.chance(.3) else v for v in style), line if lines and self.chance(.6) else None)
            x, y = 6000 * part, rng.randrange(-2000, 2000)
            self.outline(bits, star(rng, corners, x, y, 2000, clockwise), widths, style)
            for hole in range(rng.choice((0, 0, 1, 2)) if 4 < corners < 60 else 2 if corners > 60 else 0):
                self.outline(bits, star(rng, rng.choice((3, 4)), x + 330 * hole - 160, y, 150, not clockwise), widths, None)
            if self.chance(.15):  # um passo parado, que faz o leitor ignorar a troca de estilo
                bits.put(0, 1).put(0x0F if fills and lines else 1, 5).put(0, 5)
                if fills and lines:
                    bits.put(1, widths[0]).put(1, widths[0]).put(1, widths[1])
            if self.chance(.2):  # listas novas no meio da forma
                fills, lines = rng.choice((1, 2)), rng.choice((0, 1))
                bits.put(0, 1).put(0x10, 5)
                middle = self.styles(alpha, fills, lines)
                widths = fills.bit_length(), lines.bit_length(), fills, lines
                after = Bits().put(widths[0], 4).put(widths[1], 4)
                # Os bits recomeçam depois das listas, que ficam num byte inteiro.
                bits.after = middle
                bits = after
        parts.append(bits)
        bits.put(0, 6)
        body, last = b"", None
        for part in parts:
            if part is not last:
                body += part.data() + getattr(part, "after", b"")
                last = part
        return tag(kind, struct.pack("<H", self.new(kind)) + rect(-2000, 14000, -4000, 4000) + head + body)

    def morph(self):
        rng, number, sides = self.rng, self.new(MORPH), []
        fills, lines, corners = rng.choice((0, 1, 2)), rng.choice((0, 1, 2)), rng.choice((3, 4, 6))
        widths = fills.bit_length(), lines.bit_length(), fills, lines
        for side in range(2):
            bits = Bits().put(widths[0] if not side else 0, 4).put(widths[1] if not side else 0, 4)
            for part in range(1 + (corners != 3)):  # um contorno com linha não conta, e sem nenhum que conte o jogo pede memória negativa
                style = (rng.randrange(fills + 1), None if self.chance(.5) else rng.randrange(fills + 1), rng.randrange(lines + 1)) if part and not side else None
                self.outline(bits, star(rng, corners, 5000 * part, 0, 2000, False), widths, style)
            sides.append(bits.put(0, 6).data())
        middle = self.styles(True, fills, lines, True) + sides[0]
        out = struct.pack("<H", number) + rect(-9, 90, -90, 9) + rect(0, 0, 0, 1000)
        return tag(MORPH, out + struct.pack("<I", len(middle) + (0 if self.chance(.9) else 3)) + middle + sides[1])

    # --- o resto ---------------------------------------------------------------------------------------------
    def bitmap(self):
        rng, skip = self.rng, self.rng.choice((0, 1, 5))
        header = struct.pack("<2h4H5i", rng.choice((8, 64, 128)), rng.choice((8, 32)), *(rng.getrandbits(16) for _ in range(4)),
                             rng.choice((0, 0x20, 0x20, 0x20)), *(rng.getrandbits(31) for _ in range(4)))
        return tag(BITMAP, struct.pack("<HB", self.new(BITMAP), skip) + bytes(skip) + (header + rng.randbytes(rng.randrange(40, 200))), self.chance(.5))

    def fixed_text(self, kind):
        rng, alpha = self.rng, kind == TEXT2
        glyph_bits, advance_bits = rng.choice((1, 7, 8)), rng.choice((0, 9, 12))
        out = struct.pack("<H", self.new(TEXT)) + rect(0, 5000, 0, 900) + self.matrix() + bytes([glyph_bits, advance_bits])
        for _ in range(rng.randrange(5)):
            count, flags = rng.choice((0, 1, 5, 20)), 0x80 | rng.randrange(16)
            if self.chance(.7):
                out += bytes([flags])
                out += struct.pack("<H", 1) if flags & 8 else b""
                out += self.colour(alpha) if flags & 4 else b""
                out += struct.pack("<H", rng.randrange(9000)) if flags & 1 else b""
                out += struct.pack("<H", rng.randrange(900)) if flags & 2 else b""
                out += struct.pack("<H", rng.randrange(1000)) if flags & 8 else b""
                out += bytes([count])
            else:
                count = count or 1
                out += bytes([count])
            bits = Bits()
            for _ in range(count):
                bits.put(rng.getrandbits(glyph_bits), glyph_bits).put(rng.getrandbits(advance_bits) if advance_bits else 0, advance_bits)
            out += bits.data()
        return tag(kind, out + (b"\0" if self.chance(.8) else b""))

    def edit(self):
        rng = self.rng
        flags = sum(bit for bit in (1, 2, 4, 0x80, 0x2000) if self.chance(.6)) | rng.choice((0, 0x20, 0x800, 0x1000))
        out = struct.pack("<H", self.new(EDIT)) + rect(-40, 5000, -40, 900) + struct.pack("<H", flags)
        out += struct.pack("<2H", 1, rng.choice((0, 240, 310, 480))) if flags & 1 else b""
        out += self.colour(True) if flags & 4 else b""
        out += struct.pack("<H", rng.randrange(99)) if flags & 2 else b""
        out += struct.pack("<B4H", rng.randrange(4), *(rng.randrange(400) for _ in range(4))) if flags & 0x2000 else b""
        out += text(rng.choice(WORDS)) + (text(rng.choice(WORDS)) if flags & 0x80 else b"")
        return tag(EDIT, out)

    def actions(self):
        rng, out = self.rng, b""
        for _ in range(rng.randrange(6)):
            code = rng.choice((0x04, 0x07, 0x1C, 0x81, 0x83, 0x8A, 0x8B, 0x8C, 0x8D, 0x96, 0x96, 0x96, 0x99, 0x9A, 0x9D, 0x9F, 0x88))
            body = {0x81: lambda: struct.pack("<H", rng.randrange(9)), 0x83: lambda: text(rng.choice(WORDS)) + text(rng.choice(WORDS)),
                    0x8A: lambda: struct.pack("<HB", 3, rng.randrange(256)), 0x8B: lambda: text(rng.choice(WORDS)), 0x8C: lambda: text(rng.choice(WORDS)),
                    0x8D: lambda: rng.randbytes(1), 0x9A: lambda: rng.randbytes(1), 0x9F: lambda: rng.randbytes(1), 0x99: lambda: rng.randbytes(2),
                    0x9D: lambda: rng.randbytes(2), 0x88: lambda: rng.randbytes(7),
                    0x96: lambda: rng.choice((b"\0" + text(rng.choice(WORDS)), b"\1" + struct.pack("<f", rng.choice(NUMBERS)), b"\7" + rng.randbytes(4)))}
            out += bytes([code]) + (struct.pack("<H", len(data := body[code]())) + data if code & 0x80 else b"")
        return out + b"\0"

    def records(self, colour):
        out = b""
        for _ in range(self.rng.randrange(4)):
            out += struct.pack("<B2H", self.rng.randrange(1, 16), self.pick(), self.rng.randrange(1, 9)) + self.matrix()
            out += self.colour_change(True) if colour else b""
        return out + b"\0"

    def button(self):
        return tag(BUTTON, struct.pack("<H", self.new(BUTTON)) + self.records(False) + self.actions())

    def button2(self):
        number, groups = self.new(BUTTON), self.rng.randrange(4)
        out = struct.pack("<HBH", number, self.rng.randrange(2), 1 if groups else 0) + self.records(True)
        for i in range(groups):
            out += struct.pack("<2H", i + 1 < groups, self.rng.choice((1, 8, 0x200))) + self.actions()
        return tag(BUTTON2, out)

    def place(self):
        out = struct.pack("<2H", self.pick(), self.rng.randrange(1, 20)) + self.matrix()
        return tag(PLACE, out + (self.colour_change(False) if self.chance(.6) else b""))

    def place2(self):
        rng, flags = self.rng, self.rng.randrange(1, 0x80)
        out = struct.pack("<BH", flags, rng.randrange(1, 20)) + (struct.pack("<H", self.pick()) if flags & 2 else b"")
        out += (self.matrix() if flags & 4 else b"") + (self.colour_change(True) if flags & 8 else b"")
        out += struct.pack("<H", rng.randrange(99)) if flags & 0x10 else b""
        out += struct.pack("<H", rng.randrange(1, 30)) if flags & 0x40 else b""
        return tag(PLACE2, out + (text(rng.choice(WORDS)) if flags & 0x20 else b""))

    def sound(self):
        """O começo de um som e um bloco dele: sem compressão, ADPCM ou MP3."""
        rng, form = self.rng, self.rng.choice((0, 1, 1, 1, 2, 2, 3))
        stereo, wide = rng.randrange(2), rng.randrange(2)
        samples = rng.choice((0, 5, 300, 4100))
        out = tag(rng.choice((STREAM, STREAM2)), struct.pack("<BBH", 0, form << 4 | rng.randrange(4) << 2 | wide << 1 | stereo, samples))
        if form == 2:
            body = struct.pack("<2H", rng.choice((0, 1152)), rng.randrange(9))
            for _ in range(rng.randrange(1, 4)):
                version, rate = rng.choice((3, 3, 2, 0, 1)), rng.choice((1, 2, 5, 0, 15))
                head = bytes([rng.choice((255, 255, 255, 0)), 0xE0 | version << 3 | rng.choice((1, 1, 1, 2)) << 1 | 1,
                              rate << 4 | rng.choice((0, 1, 2, 3)) << 2 | rng.randrange(2) << 1, rng.choice((0, 0xC0))])
                body += head + rng.randbytes(rng.choice((20, 200, 413)))
            return out + tag(STREAM_BLOCK, body)
        return out + tag(STREAM_BLOCK, rng.choice((rng.randbytes(1), b"\x77", b"\xEF", b"\x7F\x80", rng.randbytes(97))) * (samples * 3 + 40), True)

    def order(self):
        """Um comando de um quadro."""
        rng = self.rng
        kind = rng.choice((PLACE, PLACE2, PLACE2, PLACE2, REMOVE, REMOVE2, SCRIPT, LABEL, NAMED, 0))
        return {PLACE: self.place, PLACE2: self.place2, REMOVE: lambda: tag(REMOVE, struct.pack("<2H", self.pick(), rng.randrange(1, 20))),
                REMOVE2: lambda: tag(REMOVE2, struct.pack("<H", rng.randrange(1, 20))), SCRIPT: lambda: tag(SCRIPT, self.actions()),
                LABEL: lambda: tag(LABEL, text(rng.choice(WORDS))), NAMED: lambda: tag(NAMED, struct.pack("<H", self.pick()) + text("objeto")),
                0: lambda: tag(rng.choice(IGNORED), rng.randbytes(rng.choice((0, 3, 70))))}[kind]()

    def frames(self, count):
        return b"".join(b"".join(self.order() for _ in range(self.rng.randrange(5))) + tag(SHOW) for _ in range(count))

    def sprite(self):
        count = self.rng.choice((0, 1, 2, 4))
        if not count:  # um sprite sem quadros o jogo pula
            return tag(SPRITE, struct.pack("<2H", 500, 0))
        body = self.frames(count)  # antes de ter número: um sprite não se contém
        return tag(SPRITE, struct.pack("<2H", self.new(SPRITE), count) + body + tag(END))

    def things(self, kinds):
        make = {SHAPE: lambda: self.shape(SHAPE), SHAPE2: lambda: self.shape(SHAPE2), SHAPE3: lambda: self.shape(SHAPE3), MORPH: self.morph,
                BITMAP: self.bitmap, TEXT: lambda: self.fixed_text(TEXT), TEXT2: lambda: self.fixed_text(TEXT2), EDIT: self.edit, BUTTON: self.button,
                BUTTON2: self.button2, SPRITE: self.sprite, STREAM: self.sound, JPEG: lambda: tag(JPEG, self.rng.randbytes(self.rng.choice((1, 30, 90)))),
                BUTTON_COLOUR: lambda: tag(BUTTON_COLOUR, struct.pack("<H", b) + self.colour_change(False)) if (b := self.pick(BUTTON)) != 999 else b""}
        return b"".join(make[kind]() for kind in kinds)


def pack(body, frames, rate=30, version=6, sign=b"FWS"):
    body = rect(0, 12800, 0, 9600) + bytes([0, rate]) + struct.pack("<H", frames) + body
    return sign + bytes([version]) + struct.pack("<I", len(body) + 8) + body


def make(seed):
    rng = random.Random(seed)
    file, frames = File(rng), rng.randrange(1, 5)
    kinds = [BITMAP, SHAPE, *rng.choices((SHAPE, SHAPE2, SHAPE3, MORPH, BITMAP, TEXT, TEXT2, EDIT, EDIT, BUTTON, BUTTON2, SPRITE, STREAM, JPEG), k=9),
             BUTTON_COLOUR, SPRITE]
    return pack(file.things(kinds) + file.frames(frames) + tag(END), frames, rng.choice((30, 25, 1, 0)))


BROKEN = {"assinatura": pack(b"", 1, sign=b"CWS"), "curto": b"FWS\6" + struct.pack("<I", 20) + bytes(16), "letra2": pack(b"", 1, sign=b"FXS"), "letra3": pack(b"", 1, sign=b"FWT")}


def sounds():
    """ADPCM em todos os formatos, do silêncio ao estouro, e MP3 em todas as versões."""
    out = b""
    for form in range(4):
        for body, count in ((b"\x77", 300), (b"\x80", 300), (b"\x3F\xFF\xFF", 300), (b"\xBF\xFF", 300), (b"\xFF", 300), (b"\x45\x91\x0E", 4100 if form < 2 else 9), (b"\x00", 90)):
            out += tag(STREAM, struct.pack("<BBH", 0, 0x10 | form, count)) + tag(STREAM_BLOCK, body * (count * 3))
    out += tag(STREAM, struct.pack("<BBH", 0, 0x20, 0))
    for version in range(4):
        for rate in (0, 2, 9):
            head = bytes([255, 0xE3 | version << 3, rate << 4 | 2 * (rate == 9), 0xC0 * (rate == 2)])
            out += tag(STREAM_BLOCK, struct.pack("<2H", 1152, 0) + (head + bytes(400)) * 4)
    out += tag(STREAM_BLOCK, struct.pack("<2H", 1152, 0) + b"\xFF\x03\x20\0" + bytes(400))  # sem a marca de um quadro de MP3
    return pack(out + b"".join(tag(kind, bytes(9)) for kind in IGNORED) + tag(SHOW) + tag(END), 1)


def filled(contours, number):
    """Uma forma de um preenchimento só."""
    bits = Bits().put(1, 4).put(0, 4)
    for points in contours:
        File(random.Random(1)).outline(bits, points, (1, 0, 1, 0), (1, 0, None))
    return tag(SHAPE, struct.pack("<H", number) + rect(-8000, 8000, -8000, 8000) + b"\1\0\x10\x20\x30\0" + bits.put(0, 6).data())


def holes():
    """Quadrados e losangos com 1 a 3 furos, e campos com frases traduzidas de todos os tamanhos."""
    out, square = b"", ((-4000, -4000), (-4000, 4000), (4000, 4000), (4000, -4000))
    for number in range(12):
        outer = square if number % 2 else [(x + y, y - x) for x, y in square]
        inner = [[(x // (8 + number) + 1500 * i - 1500, y // 9 + 100 * number * i) for x, y in square[::-1][:3 + number // 2 % 2]] for i in range(1 + number % 3)]
        out += filled([outer, *inner][::-1 if number % 4 == 3 else 1], number + 1)
    for number in range(8):  # contorno inclinado e longe do zero, com furos dentro, fora e perto da borda
        lean = [(5000 + x // 2 + y // (2 + number % 3), 3000 + y // 2 + x // 5) for x, y in square]
        spots = [(5000 + 900 * i - 3000 + 310 * number, 3000 + 700 * (i % 3 - 1)) for i in range(7)]
        out += filled([lean, *([(x + dx, y + dy) for dx, dy in ((0, 0), (150, 0), (150, 150))][::1 if number % 2 else -1] for x, y in spots)], 40 + number)
    out += filled([outer[:3], [(x + 9000, y) for x, y in outer[:3]]], 13)
    out += tag(SHAPE, struct.pack("<H", 14) + rect(0, 9, 0, 9) + b"\0\1\x14\0\x10\x20\x30" + Bits().put(0, 4).put(1, 4).put(0, 1).put(8, 5).put(1, 1).put(0, 6).data())  # só troca a linha
    out += tag(BUTTON, struct.pack("<H", 15) + b"".join(struct.pack("<B2H", 1, number + 1, number + 1) + b"\0" for number in range(5)) + b"\0\0")
    for size in range(9):
        out += tag(EDIT, struct.pack("<H", 20 + size) + rect(0, 5000, 0, 900) + struct.pack("<H", 0x80) + text("campo") + text("gs1234567890"[:3 + size]))
    return pack(out + tag(SHOW) + tag(END), 1)


def crowded():
    """Formas com mais cantos do que o jogo triangula (128), no contorno e somando um buraco: ele desiste e deixa os contornos."""
    out = b""
    for number, sizes in enumerate(((130,), (120, 9), (4,), (3,))):
        contours = []
        for part, corners in enumerate(sizes):
            points = [(int(8000 / (1 + 9 * part) * math.cos(i * 2 * math.pi / corners)), int(8000 / (1 + 9 * part) * math.sin(i * 2 * math.pi / corners))) for i in range(corners)]
            contours.append(points if part else points[::-1])
        out += filled(contours, number + 1)
    return pack(out + tag(SHOW) + tag(END), 1)


def phrases(seed):
    """Campos de texto, muitos com frase traduzida, dentro de sprites que voltam ao começo."""
    file = File(random.Random(seed))
    return pack(file.things([EDIT] * 8 + [SPRITE] * 3) + file.frames(4) + tag(END), 4)


DIRECTED = {"sons": sounds, "cantos": crowded, "furos": holes}  # estes só abrem e saem
