"""Os caminhos dos personagens, a tarefa "pathFinding" (FUN_001960e8), para test_port_game.

O comando "caminhos" do game_tool cria o sistema pelo código do jogo, faz pedidos sobre uma grade e roda a tarefa. Nenhum dos
savestates tem um pedido em andamento: neles, os pedidos são postos pelo teste, sobre a grade de verdade da fase.
Dos dois lados só são falsos os atores e o relógio; no original, também a cópia por DMA da memória rápida.
"""
import random
import struct
import zlib

import ee_interp
from port_particle_draw import watch

TASK, POINT, FOLLOW, RELEASE, CREATE, RESET, CLOSE = 0x001960E8, 0x00196028, 0x00196070, 0x00174B78, 0x001960B8, 0x00196580, 0x00193CC0
MANAGER, GRID, FLAGS, CLOCK_START, WAIT, CAMERA, FREE_LINKS = 0x003F7EB8, 0x003F7368, 0x003FAA60, 0x003FBF54, 0x003F8451, 0x003FABF8, 0x003FADE4
POOLS, SIZES, FAST = (0x00667880, 0x006678D8), 0x003F7EBC, 0x003F7CD8
NOT_FREE = 0x003FAC4C, 0x003FAC48, 0x003FAB24, 0x003F6E08  # as telas que param a tarefa
CLOCK, ALLOCATE, FREE, FLUSH, ENTER, LEAVE = 0x0031C7C0, 0x0017C390, 0x0017B458, 0x0034E6E0, 0x0017D3C8, 0x0017D318
AREA = 0x01FC2000  # livre nos savestates
ACTORS, TABLE, METHODS, LINKS, POINT_AT, CAMERA_AT, HEAP = AREA, AREA + 0x2000, AREA + 0x2200, AREA + 0x2400, AREA + 0x3800, AREA + 0x3900, AREA + 0x4000
ACTOR_SIZE, LINK_COUNT = 0x80, 300
DELTA = {slot: 8 * slot for slot in (1, 3, 5, 6, 12, 19, 36)}  # cada método falso com o seu deslocamento
NOBODY = 0x006C7400  # o ator que o jogo usa quando a referência está vazia: raio 24, dono 1, o resto zero
MAP, CELLS = 0x01B00000, 0x01B10000  # só nos casos inventados
SEEDS, STEPS = 101, 30  # os cinco últimos: um alvo cercado, com uma parede entre ele e o ator
EXACT = 96
FIRST = (-24, 0, 24, 24, 24, 0, -24, -24)
CODE = tuple((start, start + 4 * count) for start, count in (
    (0x001960E8, 21), (0x0031C6E8, 27), (0x00194ED0, 179), (0x001961B0, 9), (0x00194B60, 220), (0x00194848, 197),
    (0x001964B0, 52), (0x003889F8, 20), (0x00193AB0, 32), (0x001924C8, 42), (0x00196008, 7), (0x001926A8, 25),
    (0x001947D8, 28), (0x00195FE8, 7), (0x001942C0, 37), (0x001938F0, 112), (0x00196340, 91), (0x00194358, 287),
    (0x00193DE8, 309), (0x001961D8, 89), (0x00388A48, 20), (0x00388B38, 37), (0x00388A98, 39), (0x00192E50, 60),
    (0x00193B38, 98), (0x00195E38, 107), (0x00192620, 34), (0x00192570, 43), (0x00192C28, 91), (0x00388BD0, 5),
    (0x00192F40, 12), (0x00192F70, 199), (0x00193780, 22), (0x00195238, 534), (0x00195A90, 233), (0x00193738, 17),
    (0x00192A10, 42), (0x00192D98, 45), (0x00192710, 120), (0x00193290, 130), (0x00193538, 14), (0x00192460, 25),
    (0x0017CBF8, 29), (0x00192AB8, 91), (0x001928F0, 36), (0x00193498, 12), (0x00193570, 81), (0x001934C8, 28),
    (0x0017CD50, 62), (0x001923E0, 31), (0x00192390, 20), (0x001936B8, 32), (0x00196028, 18), (0x00196070, 18),
    (0x001951A8, 25), (0x001961A0, 4), (0x001938A0, 19)))
UNREACHABLE = (
    # referência vazia comparada com um ator nulo, que ninguém passa
    (0x00194DC4, 0x00194DC8), (0x00194A5C, 0x00194A60), (0x00196390, 0x00196394), (0x00196228, 0x0019622C),
    # só sem memória para os nós, que o jogo aloca aos blocos sem limite
    (0x00194E4C, 0x00194E64), (0x00194AE4, 0x00194AFC), (0x00193A5C, 0x00193A78), (0x00192E34, 0x00192E38),
    (0x00193710, 0x00193714),
    # a fila já foi conferida; o destruidor nunca libera a cópia local
    (0x00196534, 0x0019654C), (0x00388A2C, 0x00388A38),
    # a pilha de nós termina vazia em cada busca
    (0x00192C88, 0x00192C94), (0x00192C98, 0x00192C9C),
    # raiz de NaN, que o console não tem
    (0x001944F4, 0x001944F8), (0x00193F80, 0x00193F84), (0x001940C4, 0x001940C8), (0x001941BC, 0x001941C0),
    (0x00195458, 0x0019545C), (0x001954C0, 0x001954C4), (0x001954C8, 0x001954CC), (0x001958BC, 0x001958C0),
    (0x00195C4C, 0x00195C50), (0x00195C54, 0x00195C58), (0x001956E4, 0x001956EC), (0x001958C4, 0x001958CC),
    # bits de um float positivo nunca passam de 31
    (0x0019463C, 0x0019464C), (0x00194650, 0x00194658), (0x00195524, 0x00195534), (0x00195538, 0x00195540),
    (0x001956D0, 0x001956E0), (0x001958FC, 0x00195908), (0x0019590C, 0x00195914),
    # divisão pela largura zero
    (0x00192EC4, 0x00192EC8), (0x00192D2C, 0x00192D30), (0x001927C4, 0x001927C8), (0x00192860, 0x00192864),
    (0x00192B68, 0x00192B6C), (0x00192BDC, 0x00192BE0), (0x00192400, 0x00192404), (0x001923A8, 0x001923AC),
    # área sem nenhuma célula: o lado mínimo é 1
    (0x00192788, 0x0019278C),
)


def word(ram, address):
    return struct.unpack_from("<I", ram, address)[0]


def number(ram, address):
    return struct.unpack_from("<i", ram, address)[0]


def crc(data):
    return f"{zlib.crc32(bytes(data)):08x}"


def bits(value):
    return ee_interp.signed(ee_interp.bits_of(value), 32)


def put_random_grid(ram, rng):
    """Uma grade com paredes, aberturas e células de um lado só, e a folga em volta dela."""
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    width, height = rng.randrange(18, 60), rng.randrange(18, 50)
    walls = rng.choice((0.0, .08, .2))
    cells = [0 if rng.random() < walls else 0xFF if rng.random() < .9 else rng.randrange(256) for _ in range(width * height)]
    for _ in range(rng.randrange(4)):  # paredes com uma passagem
        at, gap = rng.randrange(6, height - 6), rng.randrange(width)
        for x in range(width):
            if abs(x - gap) > 2:
                cells[at * width + x] = 0
    for i in range(len(cells)):
        if rng.random() < .01:
            cells[i] |= rng.choice((0x01000000, 0x00040000, 0x00100000, 0x00020000))
    margin = 6 * width
    put(MAP + 0x28, "4iI", rng.randrange(-60, 60), rng.randrange(-60, 60), width, height, CELLS + 4 * margin)
    put(CELLS, f"{margin * 2 + len(cells)}I", *([0] * margin), *cells, *([0] * margin))
    put(GRID, "I", MAP)


class Paths:
    def __init__(self, ram, rng, seed, watched=False):
        """`seed` nulo: a grade é a do savestate."""
        self.ram, self.rng, self.seed, self.events, self.mode = ram, rng, seed, [], (seed or 0) % 8
        put = self.put
        if seed is not None:
            put_random_grid(ram, rng)
        # Os dois blocos de nós vazios e os tamanhos zerados, como o jogo começa.
        for at, count, size, table in ((POOLS[0], 0xF1, 0x40, 0x003B6700), (POOLS[1], 0x1E0, 8, 0x003B6728)):
            ram[at:at + 0x58] = bytes(0x58)
            put(at + 8, "4i", count, size, 1, -1)
            put(at + 0x44, "I", table)
        put(FAST, "I", ee_interp.SCRATCHPAD)
        put(SIZES, "3i", 0, 0, 0)
        self.machine = ee_interp.Machine(ram)
        self.grid = word(ram, GRID)
        self.x, self.y, self.width, self.height = struct.unpack_from("<4i", ram, self.grid + 0x28)
        self.cells = word(ram, self.grid + 0x38)
        self.margin = 6 * self.width
        self.size = 4 * (self.width * self.height + 2 * self.margin)
        self.open = [i for i in range(self.width * self.height) if word(ram, self.cells + 4 * i) & 0xFF00FFFF in range(1, 256)
                     and 5 <= i % self.width < self.width - 5 and 5 <= i // self.width < self.height - 5]
        self.open = self.open or list(range(self.width * self.height))  # mapas mínimos, como o do menu
        put(FLAGS, "I", 0x400 if rng.random() < .2 and self.mode != 7 and (seed or 0) < EXACT else 0)
        put(CLOCK_START, "I", rng.choice((0, 0, 12345678)))
        self.clock = rng.choice((0, 20000000, 0xF0000000))
        self.first_clock = self.clock
        put(WAIT, "b", 0)
        put(CAMERA, "I", CAMERA_AT)
        put(CAMERA_AT + 0x34, "i", 0)
        for at in NOT_FREE:
            put(at, "i", 0)
        for i in range(LINK_COUNT):
            put(LINKS + 16 * i, "4I", LINKS + 16 * (i + 1) if i + 1 < LINK_COUNT else 0, 0, 0, 0)
        put(FREE_LINKS, "I", LINKS)
        self.heap = HEAP
        self.make_actors()
        self.start = ram[self.cells - 4 * self.margin:self.cells - 4 * self.margin + self.size]
        self.hook()
        self.code = set()
        if watched:
            watch(self.machine, CODE, self.code)
        put(MANAGER, "I", 0)
        put(POINT_AT, "3i", 0, 0, 0)
        self.before = f"antes {self.machine.call(POINT, ACTORS, POINT_AT, 0, 0, gp=self.gp)} {self.machine.call(FOLLOW, ACTORS, ACTORS, 0, 0, gp=self.gp)}"
        self.machine.call(CREATE, gp=self.gp)

    gp = 0x003FECF0

    def put(self, at, form, *values):
        struct.pack_into("<" + form, self.ram, at, *values)

    def spot(self, cell, off=0.0):
        """O ponto de uma célula, com um desvio."""
        return [float((cell % self.width + self.x) * 24) + self.rng.uniform(-off, off),
                float((cell // self.width + self.y) * 24) + self.rng.uniform(-off, off), self.rng.uniform(-50, 50)]

    def near(self, cell, reach):
        """Uma célula livre a até `reach` células daquela."""
        x, y = cell % self.width, cell // self.width
        some = [c for c in self.rng.sample(self.open, min(len(self.open), 400)) if abs(c % self.width - x) <= reach and abs(c // self.width - y) <= reach]
        return self.rng.choice(some or self.open)

    def exact(self, actor):
        """O ator 0 fica a 6 células do 1, que está cercado: as duas direções livres mais perto dele empatam."""
        x, y = ((1, 0), (0, 1), (-1, 0), (0, -1))[self.seed % 4]
        middle = self.height // 2 * self.width + self.width // 2
        if actor:
            return middle
        for i in range(self.width * self.height):
            self.put(self.cells + 4 * i, "I", 0xFF)
        for a in range(-2, 5):
            for b in range(-2, 3):
                if a < 3 or -2 < b < 2:
                    self.put(self.cells + 4 * (middle + (a * y + b * x) * self.width + a * x + b * y), "I", 0)
        if self.seed == EXACT + 4:  # a única saída é o último dos 24 pontos em volta do alvo
            self.put(self.cells + 4 * (middle - self.width - 2), "I", 0xFF)
        return middle + 6 * (y * self.width + x)

    def make_actors(self):
        rng = self.rng
        count = 40 if self.mode == 5 else rng.choice((3, 8, 24))
        middle, reach, self.closed = rng.choice(self.open), 0, False
        self.where, self.first = [], []
        for i in range(count):
            cell = self.near(middle, 14)
            if self.mode == 7 and i == 2 and rng.random() < .5:  # encostado num cerco, numa célula livre
                cell = min(self.where[1] + reach + 1, self.width * self.height - 1)
                self.put(self.cells + 4 * cell, "I", 0xFF)
            if self.mode == 6 and rng.random() < .3:  # na beira da grade
                cell = rng.choice((rng.randrange(self.width), rng.randrange(self.height) * self.width, 0,
                                   (rng.randrange(self.height) + 1) * self.width - 1, self.width * self.height - 1 - rng.randrange(self.width)))
            self.where.append(cell)
            wide = rng.random() < .25
            values = [*(bits(v) for v in self.spot(cell, rng.choice((0.0, 9.0)))), bits(rng.choice((0.0, 6.0, 11.5, 11.75, 12.5, 18.0, 20.0, 23.75, 30.0))),
                      rng.choice((0, rng.randrange(-0x8000, 0x8000))),
                      0x2000 if wide else 0, 0, *(bits(rng.choice((0.0, 10.0, 30.0, 36.0, 50.0, 90.0))) for _ in range(2)), rng.choice((1, 2, 4, 4, 0x10, 0x10, 0x20))]
            if self.mode == 7 and i == 1 and rng.random() < .4:
                values[3] = 0
            if self.seed is not None and self.seed >= EXACT and i < 2:
                cell = self.where[i] = self.exact(i)
                values[:7] = [*(bits(v) for v in self.spot(cell)), bits(18.0 if i else 6.0) if self.seed % 4 < 2 or not i else 0, 0, 0, 0]
            if self.seed is not None and self.seed >= EXACT and i == 2 and self.seed % 4 > 1:
                cell = self.where[i] = self.where[1] + (3 * self.width if self.seed % 4 == 2 else 3)
                values = [*(bits(v) for v in self.spot(cell)), bits(6.0), 0, 0, 0, 0, 0, 4]
            self.first.append(values)
            if i < 2 and self.mode == 7:  # cercado: nenhuma célula livre em volta
                reach = rng.choice((2, 3, 5))
                for y in range(-reach, reach + 1):
                    for x in range(-reach, reach + 1):
                        at = cell + y * self.width + x
                        if 0 <= at < self.width * self.height:
                            self.put(self.cells + 4 * at, "I", 0)
                if rng.random() < .5:  # menos uma, na volta de fora dos 24 pontos
                    x, y = rng.choice(((-2, -1), (-2, 0), (2, 1), (0, 2), (1, -2)))
                    if 0 <= cell + y * self.width + x < self.width * self.height:
                        self.put(self.cells + 4 * (cell + y * self.width + x), "I", 0xFF)
            at = ACTORS + ACTOR_SIZE * i
            self.ram[at:at + ACTOR_SIZE] = bytes(ACTOR_SIZE)
            self.put(at, "I", TABLE)
            self.put(at + 0x18, "2i", *values[7:9])
            self.put(at + 0x50, "2i", *values[5:7])
            self.put(at + 0x58, "5i", *values[:5])
            self.put(at + 0x6C, "i", values[9])
        self.ram[NOBODY:NOBODY + ACTOR_SIZE] = bytes(ACTOR_SIZE)
        self.put(NOBODY, "I", TABLE)
        self.put(NOBODY + 0x64, "f", 24.0)
        self.put(NOBODY + 0x6C, "i", 1)
        for slot, delta in DELTA.items():
            self.put(TABLE + 8 * slot, "2I", delta, METHODS + 4 * slot)

    def hook(self):
        hooks, ram = self.machine.hooks, self.ram

        def allocate(size, *_):
            at, self.heap = self.heap, self.heap + (size + 15 & ~15)
            assert at + size <= 0x01FF0000
            ram[at:at + size] = bytes(size)
            return at

        def clock(*_):
            self.clock = self.clock + self.tick & 0xFFFFFFFF
            return self.clock

        def users(step):
            def run(pool, *_):
                self.put(pool + 0x54, "i", number(ram, pool + 0x54) + step)
            return run

        def walk(this, points, count, *_):
            who = -1 if this - DELTA[6] == NOBODY else (this - DELTA[6] - ACTORS) // ACTOR_SIZE
            count = ee_interp.signed(count, 32)
            memory, at = self.machine.where(points, 4) if points else (ram, 0)
            values = struct.unpack_from(f"<{3 * count}I", memory, at) if points else ()
            self.events.append(",".join(map(str, [f"anda{who}{':' if points else '/'}{count}", *values])))

        def radius(this, *_):
            self.machine.fregs[0] = word(ram, this - DELTA[5] + 0x64)

        hooks[ALLOCATE], hooks[FREE], hooks[CLOCK], hooks[FLUSH] = allocate, lambda *_: 0, clock, lambda *_: 0
        hooks[ENTER], hooks[LEAVE] = users(1), users(-1)
        for slot, method in ((1, lambda this, *_: this - DELTA[1] + 0x58), (3, lambda this, *_: number(ram, this - DELTA[3] + 0x68)), (5, radius),
                             (6, walk), (12, lambda this, *_: this - DELTA[12]), (19, lambda this, *_: number(ram, this - DELTA[19] + 0x6C)),
                             (36, lambda this, *_: this - DELTA[36])):
            hooks[METHODS + 4 * slot] = method

    def random_step(self, step):
        """O que acontece antes da tarefa."""
        rng, out, mode = self.rng, [], self.mode
        if self.seed is not None and self.seed >= EXACT:
            # Nos dois últimos, a direção livre está ocupada pelo ator 2, e o pedido deixa passar por ele.
            # (O ator 2 pede um passo antes: só volta a ocupar a célula quando a tarefa roda.)
            crowd = self.seed % 4 > 1
            return 400000, [(2, 0, 1, 4 if crowd else 0, 1)] if step % 5 == 1 else [(2, 2, 1, 0, 1)] if crowd and step % 5 == 0 else []
        count = len(self.where)
        someone = lambda: rng.randrange(count)
        mask, flag = lambda: rng.choice((0, 0, 4, 0x14, 0x37, 0xFFFF)), lambda: rng.randrange(3)
        many = 12 if step == 0 and count > 8 else rng.choice((0, 0, 1, 2)) if mode != 5 else 6 if step % 15 < 6 else 0  # e depois a fila esvazia
        for _ in range(many):
            who = rng.choice((0, 1, 2, 2, 2)) if mode == 7 else someone()
            if rng.random() < .55:
                goal = self.near(self.where[who], rng.choice((1, 6, 6, 15)))
                if rng.random() < .15:
                    goal = rng.randrange(-5 * self.width, self.width * (self.height + 5))  # até fora da grade
                if mode == 7 and rng.random() < .5:
                    goal = self.where[rng.randrange(2)]
                out.append((1, who, *(bits(v) for v in self.spot(goal, rng.choice((0.0, 8.0)))), mask(), flag()))
            else:
                out.append((2, who, rng.randrange(2) if mode == 7 else someone(), mask(), flag()))
        slots, queue = struct.unpack_from("<2I", self.ram, word(self.ram, MANAGER))
        last = self.target(word(self.ram, queue + 9 * 0x18))
        if mode == 5 and last >= 0 and rng.random() < .5:  # de novo quem já está na última posição da fila
            out.append((1, last, *(bits(v) for v in self.spot(self.where[last])), 0, 0))
        if mode == 5 and not self.closed and number(self.ram, slots + 14 * 0xDC + 0x10):  # a última vaga tem um caminho
            self.closed = True
            out.append((7,) if self.seed // 32 % 2 == 0 else (5,))
        for _ in range(rng.randrange(4) if mode == 5 else rng.random() < .15):
            out.append((3, someone()))
        if mode != 7 and rng.random() < .3:
            who = someone()
            self.where[who] = self.near(self.where[who], 4)
            out.append((4, who, *(bits(v) for v in self.spot(self.where[who], 9.0))))
        if step == 20 and mode == 1:
            out.append((5,))
        if step == 20 and mode == 2:
            out.append((7,))
        if mode == 3 and step % 7 in (3, 5):
            out.append((6, int(step % 7 == 3)))
        if mode == 4 and step % 9 in (3, 5):
            out.append((9, 4 if step % 9 == 3 else 0))
        if rng.random() < .1:
            out.append((8, rng.choice(self.open), rng.choice((0, 0x040000FF, 0xFF, 0x3C))))
        rng.shuffle(out)
        return rng.choice((6000000, 1200000, 200000) if mode == 5 else (60000, 200000, 400000)), out  # 6000000: um passo de busca no quadro

    def play(self, tick, actions):
        call, actor = lambda f, *a: self.machine.call(f, *a, gp=self.gp), lambda i: ACTORS + ACTOR_SIZE * i
        self.events, self.tick = [], tick
        for kind, *values in actions:
            if kind == 1:
                self.put(POINT_AT, "3i", *values[1:4])
                self.events.append(f"pede{call(POINT, actor(values[0]), POINT_AT, *values[4:])}")
            elif kind == 2:
                self.events.append(f"segue{call(FOLLOW, actor(values[0]), actor(values[1]), *values[2:])}")
            elif kind == 3:
                call(RELEASE, actor(values[0]) + 0x20)
            elif kind == 4:
                self.put(actor(values[0]) + 0x58, "3i", *values[1:])
            elif kind == 5:
                call(RESET)
            elif kind == 6:
                self.put(WAIT, "b", values[0])
            elif kind == 7:
                call(CLOSE)
            elif kind == 8:
                self.put(self.cells + 4 * values[0], "I", values[1])
            else:
                self.put(CAMERA_AT + 0x34, "i", values[0])
        call(TASK)
        return self.state()

    def target(self, link):
        """Quem uma referência aponta."""
        if not link:
            return -1
        at = word(self.ram, link + 0xC)
        return (at - ACTORS) // ACTOR_SIZE if at else -2

    def nodes(self, at):
        memory, data = self.machine.pad, []
        while at:
            total, cost, left, x, y, cell, count, parent, after = struct.unpack_from("<3i2h2i2I", memory, at - ee_interp.SCRATCHPAD)
            data += [total, cost, left, x, y, cell, count, struct.unpack_from("<i", memory, parent - ee_interp.SCRATCHPAD + 0x10)[0] if parent else -1]
            at = after
        return f"{len(data) // 8}:{crc(struct.pack(f'<{len(data)}i', *data))}"

    def state(self):
        """Como print_all."""
        ram, get = self.ram, lambda form, at: struct.unpack_from("<" + form, self.ram, at)
        slots, queue, count, after = get("2I2i", word(ram, MANAGER))
        entries = [get("I3II H2B", queue + 0x18 * i) for i in range(10)]
        lines = [" ".join(["eventos", *self.events]),
                 " ".join(map(str, ["gerente", count, after, *get("3i", queue + 0xF0),
                                    *(f"{self.target(a)},{x},{y},{z},{self.target(b)},{m},{f},{k}" for a, x, y, z, b, m, f, k in entries)]))]
        out = ["vagas"]
        for i in range(15):
            at = slots + 0xDC * i
            link, search = get("2I", at + 4)
            out.append(f"{ram[at]},{self.target(link)},{number(ram, at + 0x10)},{number(ram, at + 0x14)},{number(ram, at + 0x18)},{crc(ram[at + 0x1C:at + 0xDC])}")
            opened, closed, _, best = get("4I", search + 0x24)
            values = [*get("6i", search), *get("h", search + 0x1C), ram[search + 0x1E], number(ram, search + 0x20)]
            values.append(struct.unpack_from("<i", self.machine.pad, best - ee_interp.SCRATCHPAD + 0x10)[0] if opened or closed else -1)
            out += [",".join(map(str, values)), self.nodes(opened), self.nodes(closed)]
        lines.append(" ".join(out))
        pools = [",".join(map(str, (*get("3i", at + 0x18), *get("2i", at + 0x50)))) for at in POOLS]
        lines.append(" ".join(["nos", *pools, ",".join(map(str, get("3i", SIZES))), str(self.clock)]))
        lines.append(f"grade {crc(ram[self.cells - 4 * self.margin:self.cells - 4 * self.margin + self.size])}")
        return lines

    def text(self, steps):
        """Como run_paths."""
        ram = self.ram
        out = [self.x, self.y, self.width, self.height, self.start.hex(), number(ram, FLAGS), number(ram, CLOCK_START),
               ee_interp.signed(self.first_clock, 32), len(self.first), *(v for one in self.first for v in one), len(steps)]
        for tick, actions in steps:
            out += [tick, len(actions), *(v for action in actions for v in action)]
        return " ".join(map(str, out))


ROUTES_ON, ROUTES_END, ROUTES_START, ROUTES_BUSY, ROUTES = 0x003F857C, 0x003F8588, 0x003F858C, 0x003F8590, 0x006BD750
TIMER = 0x10000000  # o contador do console que mede o quadro


class PathTask:
    """As duas tarefas no quadro do jogo: "pathFinding", onde ninguém pede caminhos, e "plotroute", cuja fila o jogo nunca enche.

    Nos casos inventados, a fila de "plotroute" tem pedidos cancelados, que ela só pula.
    """

    def __init__(self, ram, invented=None):
        """`invented`: o número do caso inventado; em um de cada quatro, o sistema não existe."""
        self.ram, self.timer = ram, 0
        if invented is not None:  # AREA livre nos casos inventados
            at = 0x01DA2000
            ram[at:at + 0x1000] = bytes(0x1000)
            struct.pack_into("<2I2i", ram, at, at + 0x10, at + 0xE00, 0, invented % 15)
            struct.pack_into("<I", ram, MANAGER, at if invented % 4 != 1 else 0)
            rng = random.Random(invented)
            start = rng.choice((0, 126, rng.randrange(128)))
            ram[ROUTES:ROUTES + 128 * 0x30] = bytes(128 * 0x30)
            ram[ROUTES_ON] = rng.random() < .8
            struct.pack_into("<3i", ram, ROUTES_END, start + rng.randrange(5) & 127, start, 0)
            self.timer = rng.choice((0, 8999, 9000, 9500))
        self.manager = word(ram, MANAGER)

    def text(self):
        end, start, busy = struct.unpack_from("<3i", self.ram, ROUTES_END)
        assert not busy and not any(word(self.ram, ROUTES + 0x30 * i + 0x28) for i in range(128)), "rota pedida: não portada"
        self.waiting = end != start
        return f"{self.ram[ROUTES_ON]} {end} {start} {self.timer} {self.slot()}"

    def slot(self):
        if not self.manager:
            return "-1"
        queue = word(self.ram, self.manager + 4)
        assert not number(self.ram, self.manager + 8) and not number(self.ram, queue + 0xF8), "pedido em andamento: não lido"
        return str(number(self.ram, self.manager + 12))

    def hook(self, machine):
        for address in (ENTER, LEAVE, CLOCK):
            machine.hooks[address] = lambda *_: 0
        where, clock = machine.where, struct.pack("<4I", self.timer, 0, 0, 0)
        machine.where = lambda at, size: (clock, 0) if at == TIMER else where(at, size)

    def skipped(self):
        """Se a tarefa pulou pedidos cancelados."""
        end, start = struct.unpack_from("<2i", self.ram, ROUTES_END)
        return self.waiting and end == start

    def late(self):
        """Se os pedidos ficaram para depois, porque o tempo do quadro acabou."""
        end, start = struct.unpack_from("<2i", self.ram, ROUTES_END)
        return self.waiting and end != start and self.ram[ROUTES_ON] == 1 and self.timer >= 9000

    def state(self):
        end, start, busy = struct.unpack_from("<3i", self.ram, ROUTES_END)
        return f"rotas {end} {start} {busy}\n{self.slots()}"

    def slots(self):
        if not self.manager:
            return "caminhos"
        queue = word(self.ram, self.manager + 4)
        return " ".join(map(str, ["caminhos", number(self.ram, self.manager + 8), number(self.ram, self.manager + 12), number(self.ram, queue + 0xF8)]))


def missing(elf, code):
    """As instruções do sistema que não rodaram, fora as que não rodam nunca e os `nop` de alinhamento."""
    return [f"0x{at:08X}" for start, end in CODE for at in range(start, end, 4)
            if at not in code and word(elf, at) and not any(a <= at < b for a, b in UNREACHABLE)]


def call_double(machine, function, *values):
    """Chama uma função que recebe e devolve double nos registradores inteiros de 64 bits, o que Machine.call não faz."""
    base, code = AREA, AREA + 0x40
    struct.pack_into("<3d", machine.ram, base, *values, *[0.0] * (3 - len(values)))
    high, t0, sp, ra = base >> 16, 8, 29, 31
    load, store = lambda r, at, by: 0x37 << 26 | by << 21 | r << 16 | at, lambda r, at, by: 0x3F << 26 | by << 21 | r << 16 | at
    lui = 0x0F << 26 | t0 << 16 | high
    low = base & 0xFFFF
    words = [lui, load(4, low, t0), load(5, low + 8, t0), 0x27BDFFF0, store(ra, 0, sp), 3 << 26 | function >> 2, 0,
             lui, store(2, low + 0x10, t0), load(ra, 0, sp), 0x03E00008, 0x27BD0010]
    struct.pack_into(f"<{len(words)}I", machine.ram, code, *words)
    machine.call(code)
    return struct.unpack_from("<Q", machine.ram, base + 0x10)[0]
