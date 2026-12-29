"""Casos da tarefa de desenho do cenário (FUN_00160430) para test_port_game: monta um mapa na RAM do original,
descreve o mesmo para o lado nativo (read_world) e põe no original as fronteiras de port/game/world.cpp."""
import random
import struct

import port_ground
import port_models
import port_particles

MAP_POINTER, NO_SKY, DRAW, PRELOAD, ALL_LOADED, HIDE = (0x003F7368, 0x003F6F38, 0x003F8534, 0x003F8534, 0x003F8535,
                                                        0x003F845C)
TEX_GROUPS, TEX_BASES, POOLS, OBJECT, POOL_BYTES = 0x006A6800, 0x006B0440, 0x006BF160, 0x3C, 64 * 0x30
SKY_POINTER, SKY_TURNS, CURSOR, REFERENCE = 0x003FAC74, 0x003FAC64, 0x003FAA68, 0x006BC900
WATER_COUNT, WATERS, WATER_SIZE, GRID_SIZE, HEAD, TAIL = 0x003F853C, 0x003F8544, 0x12B0, 0x1290, 0x003FB16C, 0x003FB170
# alfas, registradores, escalas e textura das duas variantes de água, na ordem de read_water_surfaces
SURFACE_WORDS = (0x003F8558, 0x003F855C, 0x003FB154, 0x003FB158, 0x003F8560, 0x003F8564, 0x003F8598)
SPLASH_FLAG = 0x003FAA60
# Onde os casos inventados põem o mapa, as texturas e o céu.
MAP, NODES, OBJECTS, TEXTURES, SKY = 0x01860000, 0x01862000, 0x01870000, 0x01880000, 0x01890000
DESCS, SURFACES = 0x018A0000, 0x01900000
FLAGS = (0, 0, 0, 1, 1, 0x10, 0x11, 0x40, 0x100, 0x200, 0x400, 0x600, 0x2000, 0x10000, 0x800, 0x4000, 0x8000)  # 0x80 (água) só nos objetos com descritor
# Luzes pulsantes: dados de cada uma e luzes de outros sistemas, nos casos inventados; vagas, listas e brilhos.
LIGHT_DESCS, OTHER_LIGHTS, LIGHT_SIZE = 0x018B0000, 0x018C0000, 0x3C
SLOTS, SLOT_SIZE, SLOT_COUNT, CELLS, OUTSIDE = 0x006BD310, 0x44, 16, 0x005760F8, 0x003FADB4
LIGHT_LISTS = [*(CELLS + 4 * i for i in range(90 * 90)), OUTSIDE]
NOISE, SPARK_TEXTURE, SPARK_COUNT, SPARKS, SPARK_SIZE = 0x004D5848, 0x003FB198, 0x003F7E94, 0x005EDD00, 0x20
FRAME, VBLANK = 0x003F736C, 0x003F7370


def word(ram, address):
    return struct.unpack_from("<I", ram, address)[0]


def fnv(data):
    value = 0x811C9DC5
    for byte in data:
        value = (value ^ byte) * 0x01000193 & 0xFFFFFFFF
    return value


def put_tree(rng, centre, count, depth=0):
    """Um nó: folha (quantidade e índices) ou dois cortes no mesmo eixo, a altura e a posição do filho da direita."""
    if depth == 4 or (depth and rng.random() < 0.25):
        picked = [rng.randrange(count) for _ in range(rng.randrange(6))]
        return [len(picked), *picked]
    axis = rng.randrange(2)
    cut = lambda v: [w for w in struct.unpack("<2h", struct.pack("<i", int(v) >> 2))]
    middle = centre[axis] + rng.uniform(-400, 400)
    left, right = put_tree(rng, centre, count, depth + 1), put_tree(rng, centre, count, depth + 1)
    header = [-0x4000 | axis, *cut(middle + rng.uniform(-50, 300)), *cut(middle - rng.uniform(-50, 300)),
              *cut(centre[2] - rng.uniform(100, 900)), *cut(centre[2] + rng.uniform(100, 900))]
    return [*header, len(left) + 1, *left, *right]


def put_random_surfaces(ram, rng, count, centre, splash):
    """Superfícies de água numa fila embaralhada e descritores em alguns objetos do mapa, parte já com superfície."""
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    surfaces = rng.randrange(2, 6)
    put(WATER_COUNT, "i", surfaces)
    put(WATERS, "I", SURFACES)
    at = lambda i: SURFACES + WATER_SIZE * i
    order = rng.sample(range(surfaces), surfaces)
    put(HEAD, "I", at(order[0]))
    put(TAIL, "I", at(order[-1]))
    frame = struct.unpack_from("<i", ram, 0x003F736C)[0]
    for position, i in enumerate(order):
        size = 0 if splash else rng.choice((0, 300, 32000))
        ram[at(i):at(i) + WATER_SIZE] = bytes(WATER_SIZE)
        put(at(i), f"{GRID_SIZE // 2}h", *(rng.randint(-size, size) for _ in range(GRID_SIZE // 2)))
        put(at(i) + 0x1294, "i", frame - rng.choice((0, 197, 198, 199, 200)))
        put(at(i) + 0x1298, "2I", at(order[position + 1]) if position + 1 < surfaces else 0,
            at(order[position - 1]) if position else 0)
    wet = rng.sample(range(count), rng.randrange(1, min(count, 8) + 1))
    free = rng.sample(range(surfaces), surfaces)
    for number, i in enumerate(wet):
        record, desc = OBJECTS + OBJECT * i, DESCS + 0x100 * number
        flags = struct.unpack_from("<I", ram, record + 0x24)[0]
        put(record, "I", desc)
        put(record + 0x24, "I", flags & ~0xC880 | 0x80 | rng.choice((0, 0x1000)))
        if splash or rng.random() < 0.6:
            # Um lago na frente, para não ser cortado: enorme, em volta da câmera, ou pequeno, para a luz do
            # respingo cair na grade.
            half = rng.choice((48, 96)) if splash else 3000
            put(record + 8, "6f", *(v - half for v in centre), *(v + half for v in centre))
            put(record + 0x28, "3i", *(int(v * 4) for v in centre))  # o centro, de onde a luz é medida
        neighbours = [rng.choice((-1, *(k for k in wet if k != i))) for _ in range(4)]
        water = free.pop() if free and rng.random() < 0.5 else None
        put(desc, "4hI", *neighbours, at(water) if water is not None else 0)
        put(desc + 0x10, "64H", *(rng.choice((0xFFFF, 0xFFFF, rng.getrandbits(16))) for _ in range(64)))
        if water is not None:
            put(at(water) + 0x1290, "I", MAP)
            put(at(water) + 0x12A0, "I", record)
    put(SURFACE_WORDS[0], "4i", rng.randrange(-128, 129), rng.randrange(-128, 129), rng.getrandbits(31),
        rng.getrandbits(31))
    put(SURFACE_WORDS[4], "2f", rng.uniform(0.001, 1.0), rng.uniform(0.001, 1.0))
    put(SURFACE_WORDS[6], "I", rng.getrandbits(24))
    if splash:  # uma folha só com os lagos, para o respingo achar todos
        put(NODES, f"{1 + len(wet)}h", len(wet), *wet)
    if splash or rng.random() < 0.8:
        put(SPLASH_FLAG, "I", word(ram, SPLASH_FLAG) | 0x10)


def put_random_world(ram, rng, centre, splash=False):
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    count = rng.randrange(8, 60)
    nodes = put_tree(rng, centre, count)
    put(NODES, f"{len(nodes)}h", *nodes)
    groups = 3
    for group in range(groups):
        put(TEX_BASES + 4 * group, "I", TEXTURES + 0x1000 * group)
        ram[TEXTURES + 0x1000 * group:TEXTURES + 0x1000 * group + 0x400] = bytes(0x400)
        for texture in range(0, 0x400, 0x20):
            at = TEXTURES + 0x1000 * group + texture
            put(at + 8, "H", rng.choice((0, 0x100, 0x100)))
            put(at + 0x14, "i", rng.choice((0, 1, 1, 1, 1)))
    for identifier in range(1, 40):
        put(TEX_GROUPS + identifier, "b", rng.choice((-1, 0, 1, 2)))
    for i in range(count):
        at = OBJECTS + OBJECT * i
        ram[at:at + OBJECT] = bytes(OBJECT)
        near = [centre[k] + rng.uniform(-600, 600) for k in range(3)]
        flags = rng.choice(FLAGS) | rng.choice((0, 0, 0, 0x10)) | rng.getrandbits(3) << 17
        put(at, "2i6f2i", rng.randrange(0x1000000), rng.randrange(1, 500), *near,
            *(v + rng.uniform(0, 300) for v in near), 0x20 * rng.randrange(32), flags)
        put(at + 0x28, "3i", *(rng.getrandbits(31) for _ in range(3)))
        put(at + 0x34, "H2h", rng.choice((0, *range(1, 40))) | 0, rng.randrange(-32767, 32767),
            rng.randrange(-32767, 32767))
    put(MAP, "2I", 0, NODES)
    put(MAP + 0x24, "I", OBJECTS)
    if word(ram, MAP_POINTER):  # sem mapa, a água e o cenário ficam desligados
        put(MAP_POINTER, "I", MAP)
    put_random_surfaces(ram, rng, count, centre, splash)
    ram[POOLS:POOLS + POOL_BYTES] = bytes(POOL_BYTES)
    for i in range(rng.choice((0, 0, 2, 5))):
        ram[POOLS + 0x30 * i + 4] = 1
    put(NO_SKY, "b", rng.choice((0, 0, 0, 1)))
    put(DRAW, "b", 1 if splash else rng.choice((0, 1, 1, 1, 1)))
    put(ALL_LOADED, "b", rng.randrange(2))
    put(HIDE, "b", 0 if splash else rng.choice((0, 0, 0, 0, 1)))
    put(SKY_TURNS, "i", rng.randrange(2))
    entries = rng.choice((0, 2, 5))
    if not entries and rng.random() < 0.5:
        put(SKY_POINTER, "I", 0)
        return count
    put(SKY_POINTER, "I", SKY)
    put(SKY, "H", entries)
    for i in range(entries):
        name = f"m{i}.{rng.choice(('vif', 'vif', 'tex', 'tex', 'bin'))}".encode() + b"\0"
        ram[SKY + 0x200 + 0x20 * i:SKY + 0x200 + 0x20 * i + len(name)] = name
        put(SKY + 4 + 12 * i, "3I", SKY + 0x200 + 0x20 * i, rng.randrange(1000), rng.randrange(1000))
    return count


def put_random_lights(ram, rng, count, centre, many):
    """Os dados das luzes pulsantes do mapa, vagas já ocupadas e luzes de outros sistemas nas mesmas listas. `many`:
    mais luzes que vagas, todas à vista e numa folha só."""
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    record = lambda i: OBJECTS + OBJECT * i
    flags = lambda i: word(ram, record(i) + 0x24)
    dry = [i for i in range(count) if not flags(i) & 0x80]
    if many:
        for i in dry:
            put(record(i) + 0x24, "I", flags(i) & ~0xC880 | 0x8000)
            put(record(i) + 8, "6f", *(v - 3000 for v in centre), *(v + 3000 for v in centre))
        put(NODES, f"{1 + len(dry)}h", len(dry), *dry)
    lights = [i for i in dry if flags(i) & 0xC880 == 0x8000]
    frame, vblank = (struct.unpack_from("<i", ram, a)[0] for a in (FRAME, VBLANK))
    put(SPARK_TEXTURE, "I", rng.choice((0, 0x1393400, 0x1393400, 0x1393400)))
    put(SPARK_COUNT, "I", rng.choice((0, 0, 3, 250, 256)))
    put(NOISE, "256h", *(rng.randint(-32768, 32767) for _ in range(256)))
    for number, i in enumerate(lights):
        desc = LIGHT_DESCS + 0x40 * number
        size = lambda: rng.choice((0, 1, 80, 90, 299, 300, 5000, rng.randrange(300)))
        put(desc + 0x10, "4H4hH8B", size(), size(), number % 6, rng.choice((0, 1, 2, 5)),
            *(rng.randint(-32768, 32767) for _ in range(4)), rng.getrandbits(16), rng.randrange(9),
            *(rng.randrange(256) for _ in range(4)), rng.choice((0, 1, 1)), rng.randrange(256), 0)
        put(record(i), "I", desc)
        put(record(i) + 4, "I", rng.choice((0, 0x80000000)))
        put(record(i) + 0x20, "i", frame + rng.choice((-1, 0, 1, 3)))
        # Dentro da grade de 90 x 90 células de 256 unidades, na borda ou fora dela; algumas na mesma célula.
        put(record(i) + 0x28, "3i", *(int(4 * rng.choice((rng.uniform(-11520, 11520), rng.uniform(-14000, 14000), 100)))
                                      for _ in range(2)), rng.randint(-4000, 4000))
        put(record(i) + 0x34, "h", 0)  # sem textura, como nos mapas do jogo: em pausa, nada é desenhado
    owners = rng.sample(lights, rng.randrange(min(len(lights), SLOT_COUNT) + 1))
    members = []
    for i in range(SLOT_COUNT):
        at = SLOTS + SLOT_SIZE * i
        ram[at:at + SLOT_SIZE] = bytes(SLOT_SIZE)
        put(at, "i", vblank - rng.randrange(-1, 40))
        if i < len(owners):
            put(at + 4, "I", record(owners[i]))
            put(record(owners[i]) + 4, "I", word(ram, record(owners[i]) + 4) | i + 1)
            put(at + 8 + 0x1C, "f", float(rng.randrange(300)))
            members.append(at + 8)
    for i in range(rng.randrange(12)):
        at = OTHER_LIGHTS + 0x40 * i
        ram[at:at + LIGHT_SIZE] = bytes(LIGHT_SIZE)
        members.append(at)
    for head in LIGHT_LISTS:
        put(head, "I", 0)
    for light in members:  # nas células das luzes, para a troca de vizinhas acontecer
        if lights and rng.random() < 0.8:
            x, y = (v >> 2 for v in struct.unpack_from("<2i", ram, record(rng.choice(lights)) + 0x28))
            column, row = x + 0x2D00 >> 8, y + 0x2D00 >> 8
            head = CELLS + 4 * (90 * row + column) if 0 <= column < 90 and 0 <= row < 90 else OUTSIDE
        else:
            head = rng.choice(LIGHT_LISTS)
        first = word(ram, head)
        put(light, "2I", first, head)
        put(head, "I", light)
        if first:
            put(first + 4, "I", light)


def put_random_emitters(ram, rng, count, centre, many):
    """Emissores de partículas do mapa. `many`: quase todos os objetos secos, à vista e numa folha só."""
    record = lambda i: OBJECTS + OBJECT * i
    flags = lambda i: word(ram, record(i) + 0x24)
    if many:
        dry = [i for i in range(count) if not flags(i) & 0x80][:9]
        for i in dry:
            struct.pack_into("<I", ram, record(i) + 0x24, flags(i) & ~0xC880 | 0x4000)
            struct.pack_into("<6f", ram, record(i) + 8, *(v - 3000 for v in centre), *(v + 3000 for v in centre))
        struct.pack_into(f"<{1 + len(dry)}h", ram, NODES, len(dry), *dry)
    records = [record(i) for i in range(count) if flags(i) & 0x4880 == 0x4000]
    port_particles.put_random_particles(ram, rng, records, centre, many)


def put_random_models(ram, rng, count, centre, many):
    """Objetos com modelo próprio (port_models). Devolve os pacotes que só o disco tem."""
    port_ground.put_random_ground(ram, rng, MAP, centre)
    return port_models.put_random_models(ram, rng, OBJECTS, NODES, count, centre, MAP, OTHER_LIGHTS + 0x1000, many)


def lit(ram):
    """Alguma superfície tem luz (a segunda grade, FUN_001bb550)."""
    return any(any(ram[SURFACES + WATER_SIZE * i + 33 * 40 * 2:SURFACES + WATER_SIZE * i + GRID_SIZE])
               for i in range(word(ram, WATER_COUNT)))


def splash_seed(rng):
    """Um sorteio cujo próximo número dispara o respingo (rnd() % 300 == 0)."""
    while True:
        seed = rng.getrandbits(32)
        if ((seed * 0x19660D + 0x3C6EF35F & 0xFFFFFFFF) >> 16) % 300 == 0:
            return seed


class World:
    """O mapa que está numa RAM (inventado ou de um savestate)."""

    def __init__(self, ram, at=None, objects=None, disk=None):
        self.ram = ram
        self.map = at = word(ram, MAP_POINTER) if at is None else at
        self.nodes_at, self.objects_at = word(ram, at + 4), word(ram, at + 0x24)
        self.node_words, referenced = self.walk()
        self.objects = referenced if objects is None else objects
        self.surfaces = word(ram, WATER_COUNT)
        self.surfaces_at = word(ram, WATERS)
        # Objetos com descritor de água: os com a flag 0x80.
        self.wet = [i for i in range(self.objects) if word(ram, self.objects_at + OBJECT * i + 0x24) & 0x80]
        self.descs = [word(ram, self.objects_at + OBJECT * i) for i in self.wet]
        self.lights = [i for i in range(self.objects) if word(ram, self.objects_at + OBJECT * i + 0x24) & 0xC880 == 0x8000]
        self.light_numbers = {SLOTS + SLOT_SIZE * i + 8: i for i in range(SLOT_COUNT)}
        for _, members in self.light_lists():
            for light in members:
                self.light_numbers.setdefault(light, len(self.light_numbers))
        flags = lambda i: word(ram, self.objects_at + OBJECT * i + 0x24)
        self.particles = port_particles.Particles(
            ram, [(i, self.objects_at + OBJECT * i) for i in range(self.objects) if flags(i) & 0x4880 == 0x4000])
        self.models = port_models.Models(ram, at, [(i, self.objects_at + OBJECT * i) for i in range(self.objects)
                                                   if port_models.is_model(flags(i))], disk)
        self.ground = port_ground.Ground(ram, at)
        for light in struct.unpack_from("<2I", ram, port_models.PICKED):
            if light:
                self.light_numbers.setdefault(light, len(self.light_numbers))
        self.ran, self.taken, self.outside = set(), 0, 0  # o que as luzes fizeram no original: note_lights

    def walk(self):
        """Tamanho da árvore em palavras de 16 bits e quantidade de objetos."""
        short = lambda i: struct.unpack_from("<h", self.ram, self.nodes_at + 2 * i)[0]
        end, last, todo = 0, -1, [(0, False)]
        while todo:
            at, whole = todo.pop()
            first = short(at)
            if first < 0:  # cortes, altura (só fora da máscara 0x803F) e posição do filho da direita
                offset = at + 9
                end = max(end, offset + 1)
                todo += [(offset + 1, False), (offset + short(offset), False)]
            else:
                end = max(end, at + 1 + first)
                last = max([last, *(short(at + 1 + k) & 0xFFFF for k in range(first))])
        return end, last + 1

    def bytes_of(self, address, size):
        return bytes(self.ram[address:address + size])

    def text(self):
        """O que read_world lê."""
        ram = self.ram
        signed = lambda a: struct.unpack_from("<b", ram, a)[0]
        out = [signed(NO_SKY), signed(DRAW), signed(ALL_LOADED), signed(HIDE), self.node_words,
               *struct.unpack_from(f"<{self.node_words}h", ram, self.nodes_at), self.objects,
               self.bytes_of(self.objects_at, OBJECT * self.objects).hex()]
        ids, groups = {}, {}
        for i in range(self.objects):
            at = self.objects_at + OBJECT * i
            identifier, offset = struct.unpack_from("<h", ram, at + 0x34)[0], struct.unpack_from("<i", ram, at + 0x20)[0]
            if identifier <= 0:
                continue
            group = ids[identifier] = signed(TEX_GROUPS + identifier)
            if group >= 0:
                groups.setdefault(group, set()).add(offset)
        out += [len(ids), *(v for row in ids.items() for v in row)]
        total = max(groups, default=-1) + 1
        out.append(total)
        for group in range(total):
            offsets = sorted(groups.get(group, ()))
            out += [max(offsets, default=0) + 0x20 if offsets else 0, len(offsets)]
            for offset in offsets:
                out += [offset, self.bytes_of(word(ram, TEX_BASES + 4 * group) + offset, 0x18).hex()]
        out.append(struct.unpack_from("<i", ram, SKY_TURNS)[0])
        sky = word(ram, SKY_POINTER)
        if not sky:
            out.append(-1)
        else:
            count = struct.unpack_from("<H", ram, sky)[0]
            out.append(count)
            for i in range(count):
                name, first, second = struct.unpack_from("<3I", ram, sky + 4 + 12 * i)
                out += [ram[name:ram.index(0, name)].decode("latin-1"), first, second]
        out += self.water_text() + self.light_text() + self.particles.text() + self.models.text() + self.ground.text()
        return " ".join(map(str, out))

    def water_number(self, address):
        if not address or not self.surfaces:
            return -1
        number, rest = divmod(address - self.surfaces_at, WATER_SIZE)
        return number if 0 <= number < self.surfaces and not rest else -1

    def owner(self, surface):
        """O objeto dono da superfície, -1 = nenhum."""
        ref = word(self.ram, self.surfaces_at + WATER_SIZE * surface + 0x12A0)
        if not ref:
            return -1
        number, rest = divmod(ref - self.objects_at, OBJECT)
        assert 0 <= number < self.objects and not rest, "superfície com dono fora do mapa"
        assert word(self.ram, self.surfaces_at + WATER_SIZE * surface + 0x1290) == self.map
        return number

    def water_text(self):
        """O que read_water_surfaces lê."""
        ram = self.ram
        out = [ee_word - (ee_word >> 31 << 32) for ee_word in (word(ram, a) for a in SURFACE_WORDS)]
        at = [self.surfaces_at + WATER_SIZE * i for i in range(self.surfaces)]
        for i, surface in enumerate(at):
            out += [self.bytes_of(surface, GRID_SIZE).hex(), struct.unpack_from("<i", ram, surface + 0x1294)[0],
                    self.owner(i), *(self.water_number(word(ram, surface + k)) for k in (0x1298, 0x129C))]
        out += [self.water_number(word(ram, HEAD)), self.water_number(word(ram, TAIL)), len(self.wet)]
        for i, desc in zip(self.wet, self.descs):
            out += [i, *struct.unpack_from("<4h", ram, desc), self.water_number(word(ram, desc + 8)),
                    self.bytes_of(desc + 0x10, 0x80).hex()]
        return out

    def light_lists(self):
        """As listas de luzes com alguma: [(número da lista, endereços)]."""
        ram, lists = self.ram, []
        heads = (*struct.unpack_from(f"<{90 * 90}I", ram, CELLS), word(ram, OUTSIDE))
        for number, light in enumerate(heads):
            members = []
            while light:
                members.append(light)
                light = word(ram, light)
            if members:
                lists.append((number, members))
        return lists

    def light_owner(self, slot):
        """O objeto que usa a vaga, -1 = nenhum."""
        address = word(self.ram, SLOTS + SLOT_SIZE * slot + 4)
        if not address:
            return -1
        number, rest = divmod(address - self.objects_at, OBJECT)
        assert 0 <= number < self.objects and not rest, "vaga de luz com dono fora do mapa"
        return number

    def light_text(self):
        """O que read_lights lê."""
        ram = self.ram
        out = [ee_word - (ee_word >> 31 << 32) for ee_word in (word(ram, SPARK_TEXTURE), word(ram, SPARK_COUNT))]
        out += [self.bytes_of(NOISE, 512).hex(), len(self.lights)]
        for i in self.lights:
            out += [i, self.bytes_of(word(ram, self.objects_at + OBJECT * i), 0x2C).hex()]
        for i in range(SLOT_COUNT):
            at = SLOTS + SLOT_SIZE * i
            out += [struct.unpack_from("<i", ram, at)[0], self.light_owner(i), self.bytes_of(at + 16, LIGHT_SIZE - 8).hex()]
        lists = self.light_lists()
        others = [light for light, number in self.light_numbers.items() if number >= SLOT_COUNT]
        out += [len(others), *(self.bytes_of(light + 8, LIGHT_SIZE - 8).hex() for light in others), len(lists)]
        for number, members in lists:
            out += [number, len(members), *(self.light_numbers[light] for light in members)]
        return out + self.models.light_text(self.light_numbers)

    def light_state(self):
        """Como print_lights."""
        ram, count = self.ram, word(self.ram, SPARK_COUNT)
        out = ["luzes", count, fnv(ram[SPARKS:SPARKS + SPARK_SIZE * count])]
        for i in range(SLOT_COUNT):
            at = SLOTS + SLOT_SIZE * i
            data = bytearray(ram[at + 16:at + 8 + LIGHT_SIZE])
            for field in (0x18, 0x20):  # 1/0 dá 0x7FFFFFFF no console, que no PC não é número: lá vai o maior float
                if data[field:field + 4] == b"\xff\xff\xff\x7f":
                    data[field:field + 4] = b"\xff\xff\x7f\x7f"
            out.append(f"{struct.unpack_from('<i', ram, at)[0]},{self.light_owner(i)},{data.hex()}")
        lists = ["listas"]
        for number, members in self.light_lists():
            links = [LIGHT_LISTS[number], *members]
            lists.append(f"{number}" + "".join(f":{self.light_numbers[light]}{'' if word(ram, light + 4) == link else '!'}"
                                                for link, light in zip(links, members)))
        return [" ".join(map(str, out)), " ".join(lists)]

    def note_lights(self, before):
        """O que as luzes fizeram no quadro que começou com a RAM `before` (light_snapshot)."""
        ram, now = self.ram, self.light_snapshot()
        for (_, old), (time, owner) in zip(before[0], now[0]):
            if owner >= 0 and time == word(ram, VBLANK):
                desc = word(ram, self.objects_at + OBJECT * owner)
                self.ran.add(struct.unpack_from("<H", ram, desc + 0x14)[0])
                self.taken += old not in (-1, owner)
        if now[1] > before[1] or now[-1] != before[-1]:  # a "drawParticles" esvazia a lista, mas o primeiro lugar fica escrito
            self.ran.add("brilho")
        if now[2] != before[2]:
            self.ran.add("luz mudou")
        self.outside += any(light in self.light_numbers and self.light_numbers[light] < SLOT_COUNT
                            for number, members in self.light_lists() if number == 90 * 90 for light in members)

    def light_snapshot(self):
        ram = self.ram
        return ([(word(ram, SLOTS + SLOT_SIZE * i), self.light_owner(i)) for i in range(SLOT_COUNT)],
                word(ram, SPARK_COUNT), [ram[SLOTS + SLOT_SIZE * i + 0x24:SLOTS + SLOT_SIZE * i + 0x28] for i in range(SLOT_COUNT)],
                ram[SPARKS:SPARKS + 0x18])

    # --- o lado original -------------------------------------------------------------------------------------
    def texture(self, address):
        if address in self.effect_textures:
            return f"h{address}"
        for group in range(64):
            base = word(self.ram, TEX_BASES + 4 * group)
            offsets = self.texture_offsets.get(group)
            if offsets and base <= address < base + max(offsets) + 0x20:
                return f"{group}+{address - base}"
        if address in self.hud_images:
            return f"h{address}"
        resource = self.models.resource(address)
        return "0" if resource < 0 else f"r{resource}"

    def hook(self, machine, note):
        """Põe no original as fronteiras de world.cpp. `note` junta um evento ao registro do quadro."""
        ram = machine.ram
        self.texture_offsets, self.packets = {}, []
        self.hud_images = getattr(self, "hud_images", set())
        self.effect_textures = getattr(self, "effect_textures", set())
        for i in range(self.objects):
            at = self.objects_at + OBJECT * i
            identifier = struct.unpack_from("<h", ram, at + 0x34)[0]
            if identifier > 0:
                group = struct.unpack_from("<b", ram, TEX_GROUPS + identifier)[0]
                if group >= 0:
                    self.texture_offsets.setdefault(group, set()).add(struct.unpack_from("<i", ram, at + 0x20)[0])
        index = lambda a: (a - self.objects_at) // OBJECT
        signed = lambda v: ((v & 0xFFFFFFFF) ^ 0x80000000) - 0x80000000
        pointer = lambda v: v & 0xFFFFFFFF

        def lights(_, obj, *rest):
            note(f"luzes{index(pointer(obj))}")
            return index(pointer(obj)) & 1

        def submit(start, mode, texture, *rest):
            start, end = pointer(start), word(ram, CURSOR)
            packet = bytearray(ram[start:end])
            lists = {self.surfaces_at + WATER_SIZE * i + 0x40: i for i in range(self.surfaces)}
            chart = pointer(texture) and pointer(texture) == (self.map and word(ram, self.map + 0x6C))  # não tem ponteiros
            for at in () if chart else range(0, len(packet) - 3, 4):
                value = struct.unpack_from("<I", packet, at)[0]
                # n/0 no console, que no PC não é número: lá vai o maior float. Em outra palavra é um z no limite.
                if value == 0x7FFFFFFF and at % 16 == 0 and pointer(texture) in self.effect_textures:
                    struct.pack_into("<I", packet, at, 0x7F7FFFFF)
                elif value in lists:
                    struct.pack_into("<I", packet, at, 0xA9000000 + lists[value])
                elif value in self.models.poses:
                    struct.pack_into("<I", packet, at, 0xA8000000 + self.models.poses[value])
            self.packets.append(pointer(texture))
            name = f"h{pointer(texture)}" if signed(mode) == 3 and pointer(texture) else self.texture(pointer(texture))  # a da água
            note(f"gs{signed(mode)},{name},{end - start},{fnv(packet)}")
            return 0

        def sky(model, material, passes, offset, *rest):
            matrix, blend, layer = (machine.registers[i] & 0xFFFFFFFF for i in (8, 9, 10))
            place = struct.unpack_from("<3I", *self.where(machine, pointer(offset)))
            note(f"ceu{pointer(model)},{pointer(material)},{signed(passes)},{blend},{signed(layer)},{','.join(map(str, place))},"
                 f"{fnv(ram[port_models.COLOURS:port_models.COLOURS + port_models.COLOUR_BYTES])},"  # a luz do céu
                 f"{fnv(machine.pad[matrix - 0x70000000:][:48] if matrix >= 0x70000000 else ram[matrix:matrix + 48])}")

        hooks = machine.hooks
        hooks[0x001B34B0] = lambda wanted, identifier, *_: note(
            f"textura{self.texture(pointer(wanted))}:{signed(identifier)}")
        hooks[0x001740C8] = lambda _, value, *r: note(f"ambiente{signed(value)}")
        hooks[0x001741C0], hooks[0x0011A3E0], hooks[0x00180560] = lights, submit, sky
        for address, name in ((0x0017EA10, "ceu-abre"), (0x0017EA50, "ceu-fecha")):
            hooks[address] = lambda *_, name=name: note(name)
        self.models.hook(machine, note)
        self.ground.hook(machine)

    @staticmethod
    def where(machine, address):
        """A memória e a posição de um endereço, que pode estar na pilha do scratchpad."""
        return (machine.pad, address - 0x70000000) if address >= 0x70000000 else (machine.ram, address)

    def state(self, buffer):
        """Como print_world."""
        ram = self.ram
        return " ".join(map(str, [
            "mundo", *struct.unpack_from("<3I", ram, REFERENCE), struct.unpack_from("<b", ram, ALL_LOADED)[0],
            struct.unpack_from("<b", ram, 0x003F7D24)[0], word(ram, CURSOR) - word(ram, buffer),
            fnv(self.models.objects(ram[self.objects_at:self.objects_at + OBJECT * self.objects], self.objects_at)),
            "fila", self.water_number(word(ram, HEAD)), self.water_number(word(ram, TAIL)),
            *(",".join(map(str, (self.owner(i), struct.unpack_from("<i", ram, surface + 0x1294)[0],
                                 *(self.water_number(word(ram, surface + k)) for k in (0x1298, 0x129C)))))
              for i, surface in ((i, self.surfaces_at + WATER_SIZE * i) for i in range(self.surfaces))),
            *(self.water_number(word(ram, desc + 8)) for desc in self.descs)]))
