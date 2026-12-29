"""Filmes inventados para a troca de quadro (tests/port_flash_frame.py): sprites com quadros, scripts, variáveis e textos."""
import struct

from port_flash_movies import BUTTON, POOL_CLASS, SHAPE, SPRITE, TEXT

AREA, MOVIE, STOPPED, CLOCK_FRAMES, CLOCK_START = 0x01D00000, 0x003FA164, 0x003FA1AC, 0x003F72E0, 0x003FBF54
SEEDS, CALLS, NODE, NODES = 25, 70, 0x28, 4  # a última semente é a de DIRECTED
LABELS = ("ini", "meio", "fim", "Meio")
NAMES = ("a", "b", "c", "Nome")
FIELDS = ("placar", "nome", "gs", "vida")
PATHS = ("/", "/a", "/a/b", "/a/b/c", "a", "b", "c", "a/b", "a/", "../b", "../a/b", "../../a", "../", "_level0", "_level1", "_level1/a", "_level0/a/b",
         "_level9", "_level9/a", "_raiz", "_raiz/a", "a/zz/b", "zz", "zz/a", "/zz", "", "NOME", "//a")
NUMBERS = ("0", "1", "2", "3", "7", "-4", "0.5", "2.25", "0.0004", "100", "1000000.5", "-1.5", "abc", "", "true", "false", "3e9", "-3e9", "1e20", "null")
WORDS = ("", "a", "abc", "ABC", "xyz", "gsheroi", "gsa", "ptabcd", "ptab cdefgh ijklmnop gs", "ptabcdefg", "pt a", "ptabcde fghijklm", "~~U:uistrings,chave", "~~U:tabela,outra1",
         "~~U:tab,xy", "0", "1", "12", "linha um", "texto bem comprido com muitas letras", "x" * 70, "y" * 60, "z" * 40)
COMMANDS = ("CMD_GET_PLAYERS", "CMD_GET_ITEM,5", "CMD_SET_ITEM,  12", "CMD_CHEAT_VIDA,1", "CMD_CHEAT_TUDO", "CMD_UNICODE_X,abc", "CMD_ABRE,3", "CMD_MENU", "CMD_PLAY_SOUND,som.anm",
            "CMD_SAI", "CMD_VOLTA,-2", "CMD_XIS", "CMD_ZERO,9,8", "CMD", "", "OUT_GET_A", "CMD_GE,1", "CMD_CHEAX")


class Film:
    simple = False  # só ações que não mudam de quadro nem repetem

    def __init__(self, ram, rng, number):
        self.ram, self.rng, self.number, self.at, self.depth = ram, rng, number, AREA, 0
        self.sprites, self.items, self.texts, self.words = [], [], [], {}

    def put(self, data):
        at = self.at
        self.ram[at:at + len(data)] = data
        self.at += len(data) + 15 & ~15
        return at

    def write(self, at, form, *values):
        struct.pack_into("<" + form, self.ram, at, *values)

    def chance(self, p):
        return self.rng.random() < p

    def string(self, text, wide=False):
        return self.put(b"".join(struct.pack("<H", ord(c)) for c in text + "\0") if wide else text.encode("latin-1") + b"\0")

    # --- objetos ---------------------------------------------------------------------------------------------
    def item(self, kind, table, number):
        at = self.put(bytes(0xB0))
        self.write(at, "iH", kind, number)
        self.write(at + 0x2C, "I", table)
        self.write(at + 0x44, "2f", *(self.rng.choice((10.0, -3.5, 0.25, 320.0)) for _ in range(2)))
        return at

    def text(self, number, name):
        rng, at = self.rng, self.item(5, TEXT, number)
        self.write(at + 0x18, "4f", *(rng.uniform(-90, 90) for _ in range(4)))
        self.write(at + 0x30, "4f", *(rng.uniform(0, 90) for _ in range(4)))
        self.write(at + 0x40, "6f", 1, 0, 0, 1, rng.uniform(-9, 9), rng.uniform(-9, 9))
        self.write(at + 0x58, "i4B", rng.randrange(9), *(rng.randrange(256) for _ in range(4)))
        self.write(at + 0x60, "2B", rng.randrange(3), rng.randrange(3))
        self.write(at + 0x80, "2Q", rng.getrandbits(32), rng.getrandbits(32))
        short = lambda: rng.choice(("oi", "um texto antigo", "abcdefghijklmnopqrstuvwxyz"))
        for k, wide, share in ((0x94, False, .5), (0x98, False, .5), (0x9C, True, .5), (0xA0, True, .5)):
            if self.chance(share):
                self.write(at + k, "I", self.string(short(), wide))
        if name:
            self.write(at + 0x90, "I", self.string(name))
        return at

    def sprite(self, level, parent, depth):
        """Um sprite com filhos, campos de texto e quadros; `depth`: quantos níveis ainda cabem abaixo dele."""
        rng, at = self.rng, self.put(bytes(0xD0))
        frames = rng.choice((1, 3, 5))
        self.sprites.append((at, frames))
        self.write(at + 0xC, "3I", NODES, NODE, 8)
        self.write(at + 0x48, "I", POOL_CLASS)
        self.write(at + 0x54, "4H", frames, frames, rng.randrange(frames), rng.randrange(frames))
        self.write(at + 0x60, "I", rng.choice((0, 1)))
        self.write(at + 0x84, "I", parent)
        self.write(at + 0x8C, "I", level)
        self.write(at + 0xB0, "2I", 1, 1)
        holder = self.item(3, SPRITE, 100 + len(self.sprites))
        self.write(holder + 0x30, "I", at)
        self.write(at + 0xBC, "I", holder)
        if self.chance(.5):  # o retângulo que os textos criados herdam
            self.write(holder + 0x18, "4fI", 1.0, 2.0, 3.0, 4.0, 1)
        children, last = [], at + 0x88
        for name in NAMES[:rng.choice((2, 3, 4))] if depth else ():
            child, held = self.sprite(level, at, depth - 1)
            self.write(child + 0xC0, "I", self.string(name) if self.chance(.93) else 0)
            last = self.link(last, child, held)
            children.append((name, held, child))
        last = at + 0xC4
        for name in rng.sample(FIELDS, rng.randrange(3)):
            node = self.put(struct.pack("<2I", self.text(rng.randrange(1, 5), name if self.chance(.9) else ""), 0))
            self.write(last, "I", node)
            last = node + 4
        last = at + 0x80
        for name in rng.sample(("i", "j", "vida", "nome"), rng.randrange(4)):
            node = self.put(struct.pack("<3I", self.string(name) if self.chance(.9) else 0, self.string(rng.choice(WORDS[:12])) if self.chance(.9) else 0, 0))
            self.write(last, "I", node)
            last = node + 8
        if self.chance(.4):
            values = [self.put(struct.pack("<f", rng.choice((1.0, 0.5, 33.25, -2.0)))) if self.chance(.7) else 0 for _ in range(6)]
            self.write(at + 0x94, "I", self.put(struct.pack("<7I", *values, self.string("apelido") if self.chance(.7) else 0)))
        self.frames(at, [(LABELS[i % 4] if self.chance(.8) else None, self.commands(children)) for i in range(frames)])
        return at, holder

    def link(self, last, *pointers):
        node = self.put(struct.pack("<4I", *pointers, *[0] * (4 - len(pointers))))
        self.write(last, "I", node)
        return node + 4 * len(pointers) + (4 if len(pointers) == 2 else 0)

    def frames(self, sprite, frames):
        table = self.put(bytes(8 * len(frames)))
        self.write(sprite + 0x50, "I", table)
        for i, (label, commands) in enumerate(frames):
            self.write(table + 8 * i, "2I", self.string(label) if label else 0, commands)

    # --- os comandos de um quadro ----------------------------------------------------------------------------
    def commands(self, children):
        first = last = 0
        for _ in range(self.rng.randrange(1, 7)):
            at = self.command(children)
            if last:
                self.write(last + 0x6C, "I", at)
            first, last = first or at, at
        return first

    def command(self, children):
        rng, at = self.rng, self.put(bytes(0x70))
        kind = rng.choice((0, 1, 1, 1, 1, 2, 3, 4, 4, 4))
        depth = rng.randrange(1, 6)
        self.write(at, "I", kind)
        self.write(at + 8, "H", depth)
        self.write(at + 0x1C, "14f", *(rng.uniform(-2, 2) for _ in range(14)))
        self.write(at + 0x58, "QH", rng.getrandbits(40), rng.randrange(1, 500))
        if kind == 4:
            self.write(at + 0x68, "I", self.script() if self.chance(.97) else 0)
            return at
        thing, name, flags = 0, "", rng.choice((0xC, 4, 8, 0x4C, 0))
        choice = rng.random()
        if choice < .35 and children:
            name, thing, _ = rng.choice(children)
            flags |= 0x20 if self.chance(.7) else 0
            if self.chance(.15):
                name = "sumiu"
        elif choice < .6:
            name = rng.choice(FIELDS)
            thing = self.text(rng.randrange(1, 5), name if self.chance(.9) else "")
            flags |= 0x20 if self.chance(.1) else 0
        elif choice < .85:
            thing = rng.choice(self.items)
        if thing:
            flags |= 2
        elif self.chance(.2):
            flags |= 0x20
        self.write(at + 4, "I", thing)
        self.write(at + 0x18, "I", flags)
        self.write(at + 0x64, "I", self.string(name))
        return at

    # --- os scripts ------------------------------------------------------------------------------------------
    def script(self):
        program = []
        for _ in range(self.rng.randrange(1, 6)):
            program += self.step()
        if self.number % 4 == 1 and not self.simple and self.chance(.3):
            program += self.loop()
        return self.assemble(program)

    def step(self):
        """Uma ação com os valores que ela tira da pilha."""
        rng, push = self.rng, lambda *values: [(0x96, value) for value in values]
        number, name, path = rng.choice(NUMBERS), rng.choice(("i", "j", "vida", "nome", "novo", *FIELDS)), rng.choice(PATHS)
        full = rng.choice((name, name, f"{path}:{name}", ":" + name, "null"))
        kind = rng.choice((*range(14), 16, 17, 18, 19, 20, 21, 22, 23)) if self.simple else rng.randrange(30)
        if kind < 5:
            return push(rng.choice(NUMBERS), number) + [(rng.choice((0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11)),)]
        if kind == 5:
            return push(number) + [(rng.choice((0x12, 0x18, 0x33)),)]
        if kind < 9:
            return push(full, rng.choice(WORDS)) + [(0x1D,)]
        if kind == 9:
            return push(full) + [(0x1C,)]
        if kind == 10:
            return push(rng.choice(WORDS), rng.choice(WORDS)) + [(rng.choice((0x21, 0x21, 0x13, 0x29)),)]
        if kind == 11:
            return push(rng.choice(WORDS)) + [(rng.choice((0x14, 0x32)),)]
        if kind == 12:
            return push(rng.choice(WORDS), rng.choice(("0", "1", "2", "9")), rng.choice(("-1", "1", "4", "20"))) + [(0x15,)]
        if kind == 13:
            return push(rng.choice(("1", "7", "1000"))) + [(0x30,)]
        if kind == 14:
            return [(rng.choice((0x04, 0x05, 0x06, 0x07, 0x34, 0x20, 0x00)),)]
        if kind == 15:
            return push(path) + [(0x20,)]
        if kind == 16:
            return [(rng.choice((0x08, 0x24, 0x25, 0x27, 0x28, 0x31, 0x35, 0x36, 0x37, 0x8A, 0x8D, 0x55)),)]
        if kind < 19:  # propriedades: as que existem e algumas que não
            return push(path, rng.choice("0 1 2 3 6 7 10 13 4 8".split()), rng.choice((*NUMBERS[:9], "outro nome"))) + [(0x23,)]
        if kind < 22:
            return push(path, rng.choice("0 1 2 3 4 5 6 7 10 11 12 13 9 20".split())) + [(0x22,)]
        if kind == 22:
            return push(rng.choice(COMMANDS)) + [(0x26,)]
        if kind == 23:
            return [(0x8B, path if self.chance(.9) else rng.choice((" ", None)))]
        if kind == 24:
            return [(rng.choice((0x81, 0x81, 0x8C)), rng.choice((*LABELS, "nada")), rng.randrange(7))]
        if kind == 25:
            target = rng.choice(("ini", "fim", "nada", ":meio", "/a:ini", "a/b", "/a:nada", "/zz:ini", "a:ini"))
            return push(target) + [(0x9E,)]
        if kind == 26:
            return push(rng.choice(("1", "2", "3", "9", "meio", "nada", "m\xe9io"))) + [(0x9F, "", rng.randrange(3))]
        if kind == 27:
            return [(0x83, *rng.choice((("", "_level1"), ("menu.swf", "_level1"), (None, "_level0"), ("", "_level7"))))]
        if kind == 28:
            url, target = rng.choice((("menu.swf", "_level1"), ("menu.swf", "a"), ("menu.swf", ""), ("dados.txt", "a"), ("dados.txt", ""), ("foto.jpg", "/a"),
                                      ("", "_level1"), ("", "_level3")))
            return push(url, target) + [(0x9A, "", rng.randrange(3))]
        return push(rng.choice(("0", "1", ""))) + [(rng.choice((0x9D, 0x99)), "pula")] + self.step()

    @staticmethod
    def loop():
        push = lambda *values: [(0x96, value) for value in values]
        return [*push("i", "0"), (0x1D,), *push("i", "i"), (0x1C,), *push("1"), (0x0A,), (0x1D,), *push("i"), (0x1C,), *push("3"), (0x0F,), (0x9D, "volta", 11)]

    def assemble(self, program):
        """As ações na memória, ligadas nos dois sentidos."""
        rng, places, sizes = self.rng, [self.put(bytes(0x30)) for _ in program], [self.rng.randrange(1, 40) for _ in program]
        for i, ((code, *values), at) in enumerate(zip(program, places)):
            self.write(at, "I", code)
            text = values[0] if values else None
            address = lambda value: 0 if value is None else self.string(value)
            if code == 0x96:
                self.write(at + 0x10, "I", address(text))
            elif code == 0x83:
                self.write(at + 8, "2I", address(text), address(values[1]))
            elif code == 0x8B:
                self.write(at + 0xC, "I", address(text))
            elif code in (0x81, 0x8C):
                self.write(at + 4, "H", values[1])
                self.write(at + 0x14, "I", address(text))
            elif code in (0x9A, 0x9F):
                self.write(at + 0x24, "2B", values[1], values[1])
            elif text == "pula":  # nada, uma ou todas as que faltam
                left = sizes[i + 1:]
                self.write(at + 0x22, "h", rng.choice((0, sum(left[:1]), sum(left[:2]), sum(left))))
            elif text == "volta":
                self.write(at + 0x22, "h", -sum(sizes[i - values[1] + 1:i + 1]))
            self.write(at + 0x20, "H", sizes[i])
            self.write(at + 0x28, "2I", places[i - 1] if i else 0, places[i + 1] if i + 1 < len(places) else 0)
        return places[0]


    # --- os casos escritos à mão -----------------------------------------------------------------------------
    def plain(self, level, parent, holder=True):
        """Um sprite vazio, sem quadros."""
        at = self.put(bytes(0xD0))
        self.write(at + 0xC, "3I", NODES, NODE, 8)
        self.write(at + 0x48, "I", POOL_CLASS)
        self.write(at + 0x84, "I", parent)
        self.write(at + 0x8C, "I", level)
        self.write(at + 0xB0, "2I", 1, 1)
        held = self.item(3, SPRITE, 7)
        self.write(held + 0x30, "I", at)
        self.write(at + 0xBC, "I", held if holder else 0)
        return at, held

    def order(self, kind, thing=0, name="", flags=0, script=0):
        at = self.put(bytes(0x70))
        self.write(at, "2IH", kind, thing, 1)
        self.write(at + 0x18, "I", flags)
        self.write(at + 0x64, "2I", self.string(name), script)
        return at


def push(*values):
    return [(0x96, value) for value in values]


# Programas para as condições que o sorteio quase nunca acerta.
DIRECTED = [
    push("9", "4") + [(0x15,)], push("9", "-1") + [(0x15,)],  # pilha vazia: lê além da string vazia
    *(push(a, b) + [(code,)] for code in (0x0A, 0x0B, 0x0C, 0x0D) for a, b in (("2147483648", "1" if code > 0x0B else "0"), ("1.005", "1" if code > 0x0B else "0"))),
    [(0x8B, "/a"), (0x8B, "a")] + push("nova", "aqui") + [(0x1D,)], [(0x8B, "/a"), (0x8C, "mesmo", 0)],
    push("true") + [(0x12,)], push("false") + [(0x12,)], push("") + [(0x12,)],
    push("true", "true") + [(0x10,)], push("true", "0") + [(0x10,)], push("0", "true") + [(0x10,)], push("0", "true") + [(0x11,)], push("true", "0") + [(0x11,)],
    push("false", "0") + [(0x0E,)], push("0", "false") + [(0x0E,)], push("true", "1") + [(0x0E,)], push("0.0005", "0") + [(0x0E,)], push("0.002", "0") + [(0x0E,)],
    push("i", "x" * 70, "y" * 60) + [(0x21,), (0x1D,)], push("i", "x" * 64, "y" * 63) + [(0x21,), (0x1D,)], push("x" * 64, "y" * 64) + [(0x21,)],
    push("4294967290") + [(0x9F, "", 0)], push("9223372036854775809") + [(0x9F, "", 1)], push("0") + [(0x9F, "", 2)], push("3") + [(0x9F, "", 1)],
    [(code,) for code in range(0x24, 0x38) if code in (0x24, 0x25, 0x27, 0x28, 0x31, 0x35, 0x36, 0x37)] + [(0x8A,), (0x8D,), (0x08,), (0x55,)],
    *(push(f"CMD_{name}") + [(0x26,)] for name in ("G", "H", "MENU", "N,1", "O", "UM", "V", "GET", "SET_X", "CHEAT", "UNICODE,7", "")), push("CMD") + [(0x26,)],
    *(push(path, "7", value) + [(0x23,)] for path, value in (("../.a", "0"), ("../..a", "0"), ("../../.a", "0"), ("../../..a", "0"), ("../../../", "1"), ("../../../a", "1"),
                                                             ("../../a", "0"), ("_lever", "0"), (".x", "1"), ("..x", "1"), ("_x/a", "1"), ("_", "1"), ("zz/a", "0"), ("a/", "0"), ("/a", "0"))),
    push("", "11") + [(0x22,), (0x32,)], push("a/b/c", "11") + [(0x22,), (0x32,)], push("/", "11") + [(0x22,), (0x32,)],
    # Volta para a primeira ação: o jogo recomeça pelo início do script.
    push("i", "i") + [(0x1C,)] + push("1") + [(0x0A,), (0x1D,)] + push("i") + [(0x1C,)] + push("3") + [(0x0F,), (0x9D, "volta", 11)],
    push(":vazio") + [(0x9E,)], push("/a:vazio") + [(0x9E,)],
    *(push("placar", word) + [(0x1D,)] for word in ("pt", "ptabcdefgh", "ptabcdefghi", "ptabcdefghij abcdefg abcdefgh", "ptabcdefghijk", "ptabcdefghijkl abcdefghi abcdefghij",
                                                    "ptabcdefghijklm pt", "gs", "gs1", "gs12", "gs123", "gs1234", "gs12345", "gs123456", "~~U:tabela,frase", "~~U:tabela,frase1", "curto", "")),
    [(0x83, "", "_level3")], [(0x83, "", "_level2")], [(0x83, "", "_level2")], [(0x83, "", "_level0")], push("", "_level1") + [(0x9A, "", 0)], [(0x83, "", "_level1")], push("_level0", "7") + [(0x22,)],
    [(0x83, "falta.swf", "_level7")], push("falta.swf", "_level7") + [(0x9A, "", 0)],
    *(push(a, b) + [(code,)] for code in range(0x0A, 0x10) for a, b in (("", "5"), ("5", ""), ("", ""))),
]


def put_directed(film):
    """Uma árvore _level0/a/b/c, com um quadro para cada programa de DIRECTED em dois sprites, e mais dois filmes."""
    levels = [film.put(bytes(0x10)) for _ in range(3)]
    roots = [film.plain(level, 0, holder=False)[0] for level in levels]
    last, tree = MOVIE, [roots[0]]
    last = film.put(bytes(4))
    film.write(MOVIE, "I", last)
    # O primeiro da lista tem número: o jogo nunca tira o _level0.
    for number, level, root in ((1, levels[1], roots[1]), (2, levels[2], roots[2]), (3, levels[2], roots[2]), (0, levels[0], roots[0])):
        film.write(level + 8, "2I", root, root)
        node = film.put(struct.pack("<I", level).ljust(0x24, b"\0") + f"_level{number}".encode().ljust(0x20, b"\0") + struct.pack("<3I", number, 0, 0))
        film.write(last, "I", node)
        last = node + 0x48
    ends = []
    for name in "abc":
        child, held = film.plain(levels[0], tree[-1])
        film.write(child + 0xC0, "I", film.string(name))
        ends.append(film.link(tree[-1] + 0x88, child, held))
        tree.append(child)
    film.write(roots[0] + 0xC0, "I", film.string("raiz"))
    same = [film.text(1, "placar"), film.text(2, "placar"), film.text(3, "nome"), film.text(0, "placar")]
    nameless = film.text(4, "")
    film.write(nameless + 0x90, "I", film.string(""))
    other = film.plain(levels[0], roots[0])[1]
    child, held = film.plain(levels[0], tree[2])
    film.write(child + 0xC0, "I", film.string("_lever"))
    film.link(ends[2], child, held)
    for sprite in (roots[0], tree[2]):
        frames = [(None, film.order(4, script=film.assemble(program))) for program in DIRECTED]
        orders = [film.order(1, thing, flags=2) for thing in (*same, same[0], nameless, nameless)]
        # O nome é de um filho, mas o objeto é outro sprite.
        orders += [film.order(1, other, name, flags=0x22) for name in "abc"] + [film.order(2), film.order(3), film.order(1, other, flags=2)]
        frames = [(None, order) for order in orders] + frames + [("vazio", 0)]
        film.frames(sprite, frames)
        film.write(sprite + 0x54, "2H", len(frames), len(frames))
    film.frames(tree[1], [("vazio", 0), ("ini", film.order(3)), ("mesmo", film.order(4, script=film.assemble(push("mesmo") + [(0x9F, "", 1)])))])
    film.write(tree[1] + 0x54, "2H", 3, 3)
    return [(sprite, frame, 1) for sprite in (tree[2], roots[0]) for frame in range(len(frames))]


def put_film(ram, rng, number):
    """Dois filmes na lista; devolve as chamadas (sprite, quadro, com script)."""
    film = Film(ram, rng, number)
    if number == SEEDS - 1:
        return put_directed(film)
    film.items = [film.item(0, SHAPE, 1), film.item(8, BUTTON, 2), film.text(3, "placar"), film.text(9, "")]
    last = MOVIE
    listed = film.put(bytes(4))
    film.write(MOVIE, "I", listed)
    last = listed
    for level in range(2):
        model = film.put(bytes(0x10))
        root, _ = film.sprite(model, 0, 2 - level)
        film.write(model + 8, "2I", root, root)
        node = film.put(struct.pack("<I", model).ljust(0x24, b"\0") + f"_level{level}".encode().ljust(0x20, b"\0") + struct.pack("<3I", level, 0, 0))
        film.write(last, "I", node)
        last = node + 0x48
    film.write(STOPPED, "I", int(number == 5))
    film.write(CLOCK_FRAMES, "I", rng.randrange(100000))
    film.write(CLOCK_START, "I", 0)
    film.write(0x003F7278, "I", rng.getrandbits(32))
    calls = []
    for _ in range(3 if number == 5 else CALLS):
        sprite, frames = rng.choice(film.sprites)
        calls.append((sprite, rng.choice((rng.randrange(frames), rng.randrange(frames), frames)) if film.chance(.2) else rng.randrange(frames), int(film.chance(.9))))
    return calls
