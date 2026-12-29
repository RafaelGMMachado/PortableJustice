"""A tarefa "HUD Run" (func_001694A0) para test_port_game: janelas, barras de vida dos inimigos e referências a eles.

As janelas são falsas nos dois lados: cada método registra a chamada, com o `this` que recebeu, e obedece ao plano do
caso. O resto da tarefa é o código original.
"""
import struct

import ee_interp

GP = 0x003FECF0
LIST_POINTER, FRAMES, STEPS, HOLD, NOTICE_POINTER = 0x003F7AE0, 0x003F7980, 0x003F7982, 0x003FAFE4, 0x003F79B0
FREE_NODES, HEADS = 0x003FADE4, (0x003FAD40, 0x003FAD48)
BLOCKERS, STEP_BLOCKER, PAUSE = (0x003FAC48, 0x003FAC4C), 0x003F78BF, 0x003F6ECC
CAMERA_POINTER = 0x003FABF8
ALLOCATE, NOTICE_SIZE = 0x0017C390, 0x7C
CODE, TABLES, NAMES, NEW_NOTICE = 0x01FC5000, 0x01FC5800, 0x01FC5C00, 0x01FC5E00  # 0x01FC2000 a 0x01FEFFFF está livre nos savestates
LIST, NODES, NOTICE, LINKS, USES, ENEMIES, WINDOWS = (0x01D00000 + 0x1000 * i for i in (0, 1, 2, 3, 4, 5, 8))
BOSS_POINTER, BOSS, ENEMY_SIZE = 0x003FBB98, 0x01D04100, 0x100
WINDOW_SIZE = 0x650
WINDOW_NAMES = (b"BriefMsg", b"bRIEFmSG", b"Objective", b"OBJECTIVE", b"Objectives", b"")
DELTAS = {1: 4, 2: 8, 6: 12, 10: 16, 16: 20, 17: 24, 18: 28, 11: 32}  # os da segunda tabela; na primeira, zero
OPEN_MODES = (1, 2, 3, 11)
ENEMY_NAMES = ("Capanga", "Chefe_Final", "semnome", "Um_nome_bem_comprido")
COVERED = {"fechou", "duas com a mesma chave", "numeradas", "BriefMsg", "duas BriefMsg do mesmo tipo", "foco trocou", "avisada com foco",
           "avisada sem foco", "só a do foco", "parada", "aviso novo", "aviso some", "aviso recua", "inimigo solto",
           "nó solto da lista do inimigo", "conta quadros", "conta passos", "passos parados", "passos em pausa"}


def word(ram, address):
    return struct.unpack_from("<I", ram, address)[0]


def value(ram, address, kind):
    return struct.unpack_from("<" + kind, ram, address)[0]


def put_random_hud(ram, rng, forced):
    """Janelas, barras e referências inventadas. `forced`: a lista quase sempre pode andar. Devolve o que as janelas
    fazem e os inimigos: [nome, flags, vida, máximo, perda por quadro]."""
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    put(FRAMES, "B", rng.choice((0, 1, 2, 128, 255)))
    put(STEPS, "h", rng.choice((-1, 0, 1, 3, 20, 300, 300)))
    put(HOLD, "i", int(rng.random() < .3))
    if forced:
        blocker = rng.randrange(12)  # um de cada vez: três flags e o modo da câmera
        put(STEP_BLOCKER, "b", int(blocker == 0))
        for i, address in enumerate(BLOCKERS, 1):
            put(address, "i", int(blocker == i))
        put(word(ram, CAMERA_POINTER) + 0x34, "i", rng.choice((0, 4, 5, 10, 12) if blocker == 3 else OPEN_MODES))
    if rng.random() < .25:
        put(NOTICE_POINTER, "I", 0)
    else:
        put(NOTICE_POINTER, "I", NOTICE)
        ram[NOTICE:NOTICE + NOTICE_SIZE] = rng.randbytes(NOTICE_SIZE)
        put(NOTICE, "2h", *(rng.choice((-1, 0, 1, 2, 7, 14, 15, 16, 17, 300, -32768)) for _ in range(2)))
        for at, name in ((4, rng.choice(ENEMY_NAMES)), (0x24, rng.choice(ENEMY_NAMES))):
            ram[NOTICE + at:NOTICE + at + 0x20] = name.encode().ljust(0x20, b"\0")
        front = rng.choice((-1.0, 138.0, 200.0, 300.0, 480.0, 488.0))
        put(NOTICE + 0x44, "2f", front, -1.0 if front < 0 else front + rng.choice((0, 0, -30, 30, 2)))
        put(NOTICE + 0x4C, "2i", rng.choice((0, 138, 488)), 0)
        put(NOTICE + 0x54, "3f", *(rng.choice((0.1, 1.0, 3.5, 12.0)) for _ in range(3)))
        put(NOTICE + 0x60, "3i", rng.choice((0, 64, 128)), 0x80, 0x80)
        put(NOTICE + 0x6C, "i", rng.choice((0, 0, 1, 2, 29, 30)))
        put(NOTICE + 0x78, "i", rng.choice((0, 0, 1)))
        dying = rng.random() < .25  # a barra do chefe já esvaziou e está sumindo
        if dying:
            put(NOTICE + 0x44, "2f", -1.0, -1.0)
            put(NOTICE + 0x6C, "i", rng.choice((4, 20, 30)))
        put(NOTICE + 0x70, "2i", *(rng.choice((0, 0, -20, -52, -54, -55, -56, 90)) for _ in range(2)))

    briefs = forced and rng.random() < .3  # várias mensagens iguais na tela, numeradas quando uma fecha
    count = 8 if briefs else rng.choice((0, 1, 2, 3, 5, 8))
    put(LIST_POINTER, "I", LIST)
    put(LIST, "2I", NODES, count)
    put(LIST + 0x20, "I", WINDOWS + WINDOW_SIZE * rng.randrange(count) if count and rng.random() < .4 else 0)
    plans = []
    for i in range(count):
        at = WINDOWS + WINDOW_SIZE * i
        put(NODES + 12 * i, "iIi", rng.choice((5, 5, 6, i + 10)), at, rng.choice((0, 0, 1, 1, 2)))
        opacity = 128.0 if briefs else rng.choice((0.0, 1.0, 128.0, 0.03, 0.029999999, 0.02))
        put(at + 0x518, "fi", opacity, rng.choice((0, 0, 1)))
        put(at + 0x524, "f", rng.choice((-1.0, 3.0, 3.0, 0.0, -0.0)))
        put(at + 0x530, "i", rng.randrange(-3, 9))
        start = rng.randrange(6)
        plans.append([rng.randrange(2) if briefs else rng.choice((0, 0, 1, 2, 2, 3, 4, 5)), rng.choice((0, 0, 0, 1, 1, 5, 6)), rng.choice((-1, 1, 2, 3)),
                      rng.choice((-1, 1, 2, 2, 3, 5)), start, start + rng.choice((0, 0, 1, 3, 100))])

    enemies, dying = [], bool(word(ram, NOTICE_POINTER)) and dying
    for i in range(3):
        most = rng.choice((100.0, 350.0, 2000.0))
        life = rng.choice((0.0, 1.0, most / 3, most, most))
        life = 0.0 if dying and i == 0 else life
        enemies.append([rng.choice(ENEMY_NAMES), rng.choice((0, 0, 0, 0x80, 0x800000)), life, most, rng.choice((0.0, 0.0, most / 40, most))])
        at = ENEMIES + ENEMY_SIZE * i
        ram[at:at + ENEMY_SIZE] = bytes(ENEMY_SIZE)
        ram[at + 0x80:at + 0xA0] = enemies[i][0].encode().ljust(0x20, b"\0")
        put(at + 0x2C, "I", at + 0x80)
        put(at + 0x50, "Q", enemies[i][1])
    boss = rng.random() < .4
    put(BOSS_POINTER, "I", BOSS if boss else 0)
    put(BOSS, "4I", 0, 0, 0, ENEMIES)

    # Cada barra aponta para um nó (ou uma corrente deles), e o outro nó fica na lista de referências do inimigo.
    pairs = [(2 * i, 2 * i + 1) for i in range(6)]
    at = lambda i: LINKS + 16 * i
    lists = [[], [], [], []]
    for owner, use in pairs[:rng.randrange(6)]:
        lists[rng.randrange(2)].append((owner, use, ENEMIES + ENEMY_SIZE * rng.randrange(1, 3)))
    for owner, use, actor in [p for which in lists[:2] for p in which]:
        lone = rng.random() < .15
        put(at(owner) + 8, "2I", 0 if lone else at(use), actor)
        if not lone:
            put(at(use) + 8, "2I", at(owner), 0)
            lists[2 + rng.randrange(2)].append((use,))
    heads = (*HEADS, USES, USES + 4)
    for head, members in zip(heads, lists):
        before = head
        for number, *_ in members:
            put(before, "I", at(number))
            put(at(number) + 4, "I", 0 if before == head and head in HEADS and rng.random() < .3 else before)
            before = at(number)
        put(before, "I", 0)
    used = {number for members in lists for number, *_ in members}
    spare = [n for n in range(12) if n not in used]
    rng.shuffle(spare)
    for a, b in zip([FREE_NODES, *map(at, spare)], [*map(at, spare), 0]):
        put(a, "I", b)
    return plans, enemies


class Hud:
    def __init__(self, ram, plans=None, enemies=()):
        """`plans` nulo = as janelas de um savestate: ficam falsas, e as que existem fecham na terceira atualização."""
        self.ram, self.ran = ram, set()
        self.list = word(ram, LIST_POINTER)
        count = word(ram, self.list + 4)
        nodes = word(ram, self.list)
        self.windows = [word(ram, nodes + 12 * i + 4) for i in range(count)]
        saved = plans is None
        self.plans = [[2, 0, -1, 3, 0, 0] for _ in self.windows] if saved else plans
        self.updates = [0] * count
        for table in range(2):
            for method, delta in DELTAS.items():
                struct.pack_into("<hhI", ram, TABLES + 0x100 * table + 8 * method, delta * table, 0, CODE + 16 * method)
        for i, name in enumerate(WINDOW_NAMES):
            ram[NAMES + 16 * i:NAMES + 16 * i + len(name) + 1] = name + b"\0"
        for i, at in enumerate(self.windows):
            struct.pack_into("<I", ram, at + 0x64C, TABLES + 0x100 * (i % 2))
        heads = (*HEADS, USES, USES + 4)
        if saved:  # os nós da lista livre são muitos e não entram no caso
            assert not any(word(ram, a) for a in HEADS), "savestate com aviso na tela"
            for address in (FREE_NODES, USES, USES + 4):
                struct.pack_into("<I", ram, address, 0)
            enemies = self.saved_boss()
        self.enemies = [list(e) for e in enemies]
        self.enemies_at = [ENEMIES + ENEMY_SIZE * i for i in range(len(self.enemies))] if not saved else [self.boss()] * len(enemies)
        self.enemy_numbers = {0: 0, **{at: i for i, at in enumerate(self.enemies_at, 1)}}
        if not saved:
            for at in self.enemies_at:
                struct.pack_into("<I", ram, at, TABLES + 0x200)
                struct.pack_into("<I", ram, at + 0x60, TABLES + 0x380)
            struct.pack_into("<2I", ram, TABLES + 0x200 + 0x148, 0, CODE + 0x200)
            struct.pack_into("<hhI", ram, TABLES + 0x380 + 0x48, 4, 0, CODE + 0x210)
            struct.pack_into("<hhI", ram, TABLES + 0x380 + 0x58, 4, 0, CODE + 0x220)
        self.heads, self.nodes = heads, [] if saved else [LINKS + 16 * i for i in range(12)]
        self.numbers = {0: 0, **{a: i for i, a in enumerate((*self.nodes, *heads), 1)}}

    def boss(self):
        link = word(self.ram, BOSS_POINTER)
        return word(self.ram, link + 0xC) if link else 0

    def saved_boss(self):
        """O chefe de um savestate, com a vida lida pelos métodos dele."""
        at = self.boss()
        if not at:
            return []
        machine = ee_interp.Machine(bytearray(self.ram))

        def method(this, slot):
            entry = word(self.ram, this) + slot
            result = machine.call(word(self.ram, entry + 4), this + value(self.ram, entry, "h"), gp=GP)
            return result & 0xFFFFFFFF

        health = method(at, 0x148)
        numbers = []
        for slot in (0x58, 0x48):
            method(health, slot)
            numbers.append(struct.unpack("<f", struct.pack("<I", machine.f0))[0])
        key = word(self.ram, at + 0x2C)
        name = bytes(self.ram[key:self.ram.index(0, key)]).decode()
        return [[name, struct.unpack_from("<Q", self.ram, at + 0x50)[0], *numbers, 0.0]]

    def window_number(self, address):
        return self.windows.index(address) + 1 if address else 0

    def link_state(self, at):
        next_, previous, other, actor = struct.unpack_from("<4I", self.ram, at)
        return [*(self.numbers[p] for p in (next_, previous, other)), self.enemy_numbers[actor]]

    def text(self):
        """O que read_hud lê."""
        ram, notice = self.ram, word(self.ram, NOTICE_POINTER)
        out = [value(ram, FRAMES, "B"), value(ram, STEPS, "h"), value(ram, HOLD, "i"), int(notice != 0)]
        if notice:
            out.append(bytes(ram[notice:notice + NOTICE_SIZE]).hex())
        out.append(len(self.windows))
        nodes = word(ram, self.list)
        for i, at in enumerate(self.windows):
            out += [value(ram, nodes + 12 * i, "i"), value(ram, nodes + 12 * i + 8, "i"), i % 2,
                    *struct.unpack_from("<2i", ram, at + 0x518), value(ram, at + 0x524, "i"), value(ram, at + 0x530, "i"),
                    *self.plans[i]]
        out += [self.window_number(word(ram, self.list + 0x20)), len(self.enemies)]
        for name, flags, *numbers in self.enemies:
            out += [name, flags & 0xFFFFFFFF, flags >> 32, *struct.unpack("<3i", struct.pack("<3f", *numbers))]
        out.append(len(self.nodes))
        for at in self.nodes:
            out += self.link_state(at)
        out += [self.numbers[word(ram, a)] for a in self.heads]
        out += [self.enemy_numbers[self.boss()], self.numbers[word(ram, FREE_NODES)]]
        return " ".join(map(str, out))

    def hook(self, machine, log):
        ram = self.ram

        def called(method, this):
            for i, at in enumerate(self.windows):
                if at <= this < at + WINDOW_SIZE:
                    self.chosen.append((method, i))
                    return i, f"janela{method}:{i + 1}+{this - at}"
            raise AssertionError(f"método {method} com this 0x{this:08X}")

        def on(method, action):
            def run(this, argument, *_):
                i, event = called(method, this)
                result, extra = action(i, argument)
                log(event + extra)
                return result
            machine.hooks[CODE + 16 * method] = run

        def update(i, _):
            self.updates[i] += 1
            at = self.windows[i]
            if self.updates[i] == self.plans[i][2]:
                struct.pack_into("<fi", ram, at + 0x518, 0.0, 0)
            if self.updates[i] == self.plans[i][3]:
                struct.pack_into("<f", ram, at + 0x524, 0.0)
            return 0, ""

        self.chosen = []
        on(1, lambda i, how: (0, f",{how}"))
        on(2, lambda i, _: (NAMES + 16 * self.plans[i][0], ""))
        on(6, lambda i, _: (self.plans[i][1], ""))
        on(10, update)
        on(11, lambda i, _: (0, ""))
        on(16, lambda i, _: (int(self.plans[i][4] <= self.updates[i] < self.plans[i][5]), ""))
        on(17, lambda i, to: (0, f",{self.window_number(to)}"))
        on(18, lambda i, _: (0, ""))
        machine.hooks[ALLOCATE] = self.allocate
        machine.hooks[CODE + 0x200] = lambda this, *_: this + 0x60

        def number(which):
            def run(this, *_):
                enemy = self.enemies[self.enemies_at.index(this - 0x64)]
                machine.fregs[0] = struct.unpack("<I", struct.pack("<f", enemy[which]))[0]
            return run
        machine.hooks[CODE + 0x210], machine.hooks[CODE + 0x220] = number(3), number(2)

    def end_frame(self):
        """Como end_hud_frame: a vida em float de 32 bits, com o corte do EE."""
        for enemy in self.enemies:
            life = ee_interp.add_bits(enemy[2], -enemy[4])
            enemy[2] = max(struct.unpack("<f", struct.pack("<I", life))[0], 0.0)

    def allocate(self, size, *_):
        assert size == NOTICE_SIZE
        self.ram[NEW_NOTICE:NEW_NOTICE + size] = bytes(size)
        return NEW_NOTICE

    def snapshot(self):
        ram, notice = self.ram, word(self.ram, NOTICE_POINTER)
        self.chosen = []
        return {"count": word(ram, self.list + 4), "focus": word(ram, self.list + 0x20), "notice": notice,
                "slides": struct.unpack_from("<2h", ram, notice) + struct.unpack_from("<2i", ram, notice + 0x70) if notice else None,
                "frames": value(ram, FRAMES, "B"), "steps": value(ram, STEPS, "h"), "paused": word(ram, PAUSE), "hold": word(ram, HOLD),
                "free": self.free(), "heads": [word(ram, a) for a in HEADS]}

    def free(self):
        at, out = word(self.ram, FREE_NODES), []
        while at:
            out.append(at)
            at = word(self.ram, at)
        return out

    def note(self, before, ran):
        """O que a tarefa fez no quadro, pelo estado de antes e o de depois."""
        now, methods = self.snapshot_after(), [m for m, _ in self.chosen if m != 11]
        if not ran:
            return
        add = lambda name, condition: self.ran.add(name) if condition else None
        closed = methods.count(1)
        add("fechou", closed)
        add("duas com a mesma chave", closed > 1 and 10 in methods and self.pair_closed())
        add("numeradas", closed and 6 not in methods and methods.count(2) > closed)
        add("BriefMsg", 6 in methods)
        add("duas BriefMsg do mesmo tipo", self.same_kind())
        add("foco trocou", (before["focus"] == 0) != (now["focus"] == 0))
        add("avisada com foco", 17 in methods)
        add("avisada sem foco", 18 in methods)
        add("só a do foco", before["focus"] and before["count"] > 1 and methods.count(10) == 1)
        add("parada", before["count"] and not methods)
        add("aviso novo", not before["notice"] and now["notice"])
        if before["slides"]:
            add("aviso some", any(0 < t < 15 for t in before["slides"][:2]))
            add("aviso recua", any(t > 15 and x > -55 for t, x in zip(before["slides"], before["slides"][2:])))
        add("inimigo solto", any(a and not b for a, b in zip(before["heads"], now["heads"])))
        add("nó solto da lista do inimigo", len(now["free"]) >= len(before["free"]) + 2)
        add("conta quadros", now["frames"] < before["frames"])
        add("conta passos", now["steps"] < before["steps"])
        add("passos parados", now["steps"] == before["steps"] > 0 and before["hold"])
        add("passos em pausa", now["steps"] == before["steps"] > 0 and before["paused"] and not before["hold"])

    def same_kind(self):
        """Duas janelas do mesmo tipo numeradas juntas (entre uma atualização e outra)."""
        together = set()
        for method, i in self.chosen:
            if method == 10:
                together = set()
            if method == 6:
                together.add(i)
                if len({self.plans[n][1] for n in together}) < len(together):
                    return True
        return False

    def pair_closed(self):
        """Dois fechamentos sem nenhuma atualização entre eles."""
        order = [m for m, _ in self.chosen if m in (1, 10)]
        return any(a == b == 1 for a, b in zip(order, order[1:]))

    def snapshot_after(self):
        chosen = self.chosen
        now = self.snapshot()
        self.chosen = chosen
        return now

    def state(self):
        """Como print_hud."""
        ram, notice = self.ram, word(self.ram, NOTICE_POINTER)
        nodes = word(ram, self.list)
        line = [f"hud {value(ram, FRAMES, 'B')} {value(ram, STEPS, 'h')}",
                bytes(ram[notice:notice + NOTICE_SIZE]).hex() if notice else "-",
                f"foco {self.window_number(word(ram, self.list + 0x20))}"]
        for i in range(word(ram, self.list + 4)):
            key, window, dirty = struct.unpack_from("<iIi", ram, nodes + 12 * i)
            line.append(f"{key},{self.window_number(window)},{dirty}")
        line.append("janelas")
        line += ["%d,%d,%d,%d" % (*struct.unpack_from("<Ii", ram, at + 0x518), word(ram, at + 0x524),
                                  value(ram, at + 0x530, "i")) for at in self.windows]
        links = ["referencias", *(self.numbers[word(ram, a)] for a in (FREE_NODES, *self.heads)),
                    *(",".join(map(str, self.link_state(at))) for at in self.nodes)]
        return [" ".join(line), " ".join(map(str, links))]
