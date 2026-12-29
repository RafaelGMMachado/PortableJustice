"""Os filmes Flash na memória do console, para os testes do port: o que um filme aponta, a memória que ele pede e devolve e o
que o jogo responde a ele. Usado pelo desenho (port_flash_draw) e pela troca de quadro (port_flash_frame)."""
import struct

import ee_interp
import port_flash_commands
import port_hud_draw

SHAPE, BUTTON, SPRITE, TEXT = 0x003C7DB0, 0x003C7A98, 0x003C7EB8, 0x003C80C8
OBJECT_SIZE, TEXT_SIZE, SPRITE_SIZE, COMMAND_SIZE, ACTION_SIZE = 0x90, 0xA8, 0xC8, 0x70, 0x30
# Livres nos savestates: a classe do alocador de nós, as funções falsas e o que elas devolvem.
POOL_CLASS, RELEASE, FREE_SLAB, GROW, NEW, NEW_TEXT = 0x01FC4E00, 0x01FC4F00, 0x01FC4F10, 0x01FC4F20, 0x01FC4F30, 0x01FC4F40
SENTENCE, NAME, NAMES, NAMES_CLASS, ANSWER, FOUND = (0x01FC4F50, 0x01FC4F60, 0x01FC4F80, 0x01FC4800, 0x01FC4900,
                                                          0x01FC4F88)
NEW_MEMORY, NEW_MEMORY_SIZE = 0x02000000, 4 << 20  # depois da memória do console: só existe nos testes
LIBRARY_ALLOCATE, LIBRARY, LIBRARY_SIZE = 0x0037BCF8, 0x02380000, 0x80000  # _malloc_r; o fim da memória nova
DOUBLES = 0x00345A88, 0x00345528  # float para double e a comparação de doubles
SPRINTF, OWN_SPRINTF = 0x00375CC8, 0x01FC4FA0
AFTER_EMPTY = 0x003FA828
POINTERS = {4: (), 8: (0, 4), 0xC: (0, 4, 8), 0x1C: range(0, 0x1C, 4), TEXT_SIZE: (0x2C, 0x90, 0x94, 0x98, 0x9C, 0xA0)}
# O player pede e devolve memória por quatro funções; as chamadas dele passam a ir para as falsas.
PLAYER = (0x00326000, 0x00341000), (0x0039FBC8, 0x0039FF00)  # e os métodos pequenos das classes dele
OWN_CALLS = {0x0017C778: NEW, 0x0017C7A0: NEW_TEXT, 0x0017C7E8: RELEASE, 0x0017C808: RELEASE, SPRINTF: OWN_SPRINTF}
NODE_POINTERS = (0, 0x14, 0x18, 0x1C, 0x20)  # um objeto na tela: ele, a matriz, a cor e os vizinhos
# As três funções que criam e soltam a capa de um herói: início, fim e o que elas chamam.
CAPE_CODE = ((0x001C0750, 0x001C0D2C), (0x00112988, 0x00112D58))
CAPE_CALLS = {0x0017C778: 0x01FC4FB0, 0x0017B478: 0x01FC4FB8, 0x0017B458: RELEASE, 0x0017C7E8: RELEASE}
CAPE_POINTERS = (0x39C, 0x3A0, 0x3A4, 0x3D0)
NAME_TABLE, TEXT_TABLE = 0x003F7540, 0x003F81D0
SPRITE_POOL, SNPRINTF, PREPARE_TEXTURE, DROP_TEXTURE = 0x003B6728, 0x00375C20, 0x001AED90, 0x001B3560
JOIN_MEMORY, FREE_MEMORY = 0x0017C618, (0x0017B418, 0x0017B4E0)
PLACE, PLACE_MORE, REMOVE, REMOVE_DEPTH, SCRIPT = range(5)
# Ação -> os campos dela com texto.
ACTION_TEXTS = {0x83: (8, 0xC), 0x8B: (0xC,), 0x8C: (0x14,), 0x96: (0x10,)}


def word(ram, address):
    return struct.unpack_from("<I", ram, address)[0]


def half(ram, address):
    return struct.unpack_from("<H", ram, address)[0]


def string(ram, address):
    return bytes(ram[address:ram.index(0, address)])


def shown(text):
    """Um texto no registro das chamadas, como `shown` de port/game/flash_frame.cpp."""
    return "".join(chr(c) if 0x20 < c < 0x7F else "?" for c in text)


def text_library(machine):
    """As funções de string do console, que leem 16 bytes por vez com instruções que o interpretador não tem."""
    def where(at):
        return (machine.pad, at - ee_interp.SCRATCHPAD) if at >= ee_interp.SCRATCHPAD else (machine.ram, at)

    def get(at, limit=None):
        memory, start = where(at)
        found = bytes(memory[start:memory.index(0, start)])
        return found if limit is None else found[:limit]

    def put(at, data):
        memory, start = where(at)
        memory[start:start + len(data)] = data
        return at

    def copy(to, source, size, *_):
        memory, start = where(source)
        return put(to, bytes(memory[start:start + size]))

    order = lambda a, b: (a > b) - (a < b)

    def find(at, letter, *_):
        place = get(at).find(letter & 0xFF)
        return at + place if place >= 0 else 0

    return {0x003751D8: lambda at, *_: len(get(at)),  # strlen, strcpy, strcat, strncat, strncpy, strcmp, strncmp, strchr, memset
            0x003750C0: lambda to, source, *_: put(to, get(source) + b"\0"),
            0x00374CA4: lambda to, source, *_: put(to + len(get(to)), get(source) + b"\0") and to,
            0x00375320: lambda to, source, size, *_: put(to + len(get(to)), get(source, size) + b"\0") and to,
            0x003756A0: lambda to, source, size, *_: put(to, get(source, size).ljust(size, b"\0")),
            0x00374F74: lambda a, b, *_: order(get(a), get(b)),
            0x003754D8: lambda a, b, size, *_: order(get(a, size), get(b, size)),
            0x00374DD4: find,
            0x00374A44: copy,
            0x00374BEC: lambda to, value, size, *_: put(to, bytes([value & 0xFF]) * size)}


def library_memory(machine):
    """As contas do strtod e do sprintf pedem memória, e a de verdade vem do kernel."""
    taken = 0

    def allocate(_, size, *rest):
        nonlocal taken
        block, room = LIBRARY + taken, size + 23 & ~15
        taken += room
        assert taken <= LIBRARY_SIZE, "a memória da biblioteca acabou"  # ela guarda e reaproveita os blocos
        struct.pack_into("<I", machine.ram, block + 4, room | 1)  # o tamanho fica antes do bloco, e o calloc lê
        return block + 8

    machine.hooks[LIBRARY_ALLOCATE] = allocate


class Blocks:
    """Os pedaços da memória, para quem não tem uma HUD Draw que os entregue."""

    add, merged = port_hud_draw.HudDraw.add, port_hud_draw.HudDraw.merged

    def __init__(self, ram):
        self.ram, self.blocks, self.joined = ram, {}, None


class Movies:
    geometry = True  # os triângulos das formas, que só o desenho lê

    def __init__(self, ram, draw):
        self.ram, self.draw = ram, draw
        self.seen, self.classes, self.textures = set(), set(), set()
        self.new_memory = NEW_MEMORY
        if len(ram) <= NEW_MEMORY:
            ram.extend(bytes(NEW_MEMORY_SIZE))
        struct.pack_into("<2I", ram, POOL_CLASS + 0x10, 0, GROW)
        struct.pack_into("<2I", ram, POOL_CLASS + 0x18, 0, FREE_SLAB)
        struct.pack_into("<I", ram, NAMES, NAMES_CLASS)
        port_flash_commands.put_database(ram, NAMES_CLASS)
        struct.pack_into("<I", ram, NAME_TABLE, NAMES)
        ram[AFTER_EMPTY] = 0xFF  # que o jogo preenche na partida e o "substring" de uma pilha vazia lê

    def add(self, at, size, pointers=()):
        return self.draw.add(at, size, pointers, True)

    def movies(self, listed):
        ram = self.ram
        if not listed:
            return
        self.add(listed, 4, (0,))
        node = word(ram, listed)
        while node:
            self.add(node, 0x50, (0, 0x48, 0x4C))
            model = self.add(word(ram, node), 0x10, (8, 0xC))
            self.sprite(word(ram, model + 8))
            node = word(ram, node + 0x48)

    def sprite(self, at):
        ram = self.ram
        if not at or at in self.seen:
            return
        self.seen.add(at)
        self.add(at, SPRITE_SIZE, (0, 4, 8, 0x48, 0x4C, 0x50, 0x80, 0x84, 0x88, 0x8C, 0x94, 0xB8, 0xBC, 0xC0, 0xC4))
        self.text_block(word(ram, at + 0xC0), 1)
        self.frames(at)
        self.thing(word(ram, at + 0xBC))
        if word(ram, at + 0x4C):
            self.add(word(ram, at + 0x4C), 0x2C)
        owner = word(ram, at + 0x94)
        if owner:
            self.add(owner, 0x1C, range(0, 0x1C, 4))
            for k in range(6):
                self.add(word(ram, owner + 4 * k), 4)
            self.text_block(word(ram, owner + 0x18), 1)
        self.pool(at + 4)
        variable = word(ram, at + 0x80)
        while variable:
            self.add(variable, 0xC, (0, 4, 8))
            self.text_block(word(ram, variable), 1), self.text_block(word(ram, variable + 4), 1)
            variable = word(ram, variable + 8)
        for start, link, target in ((0x88, 0xC, self.sprite), (0xB8, 4, lambda data: self.text_block(data, 1)), (0xC4, 4, self.thing)):
            node = word(ram, at + start)
            while node:
                self.add(node, 0x10 if link == 0xC else 8, (0, 4, link) if link == 0xC else (0, link))  # 4: o objeto que serviu de modelo
                target(word(ram, node))
                node = word(ram, node + link)
        node = word(ram, at)
        while node:
            self.add(node, 0x24, NODE_POINTERS)
            self.add(word(ram, node + 0x14), 0x18), self.add(word(ram, node + 0x18), 0x24)
            self.thing(word(ram, node))
            node = word(ram, node + 0x20)

    def pool(self, at):
        """O alocador dos nós de um sprite: os livres e os blocos."""
        ram, size = self.ram, word(self.ram, at + 0xC)
        slab = word(ram, at)
        while slab:
            self.add(slab, 8, (0, 4))
            first, count = word(ram, slab + 4), word(ram, at + 8)
            fields = [size * i + k for i in range(count) for k in NODE_POINTERS]
            for k in fields:  # nós ainda livres: lixo de outro dono da memória, que ninguém lê
                if word(ram, first + k) >= 0x80000000:
                    struct.pack_into("<I", ram, first + k, 0)
            self.add(first, size * count, fields)
            slab = word(ram, slab)
        free = word(ram, at + 4)
        while free:
            self.add(free, 4, (0,))
            free = word(ram, free)
        # Os blocos que ficam livres voltam ao alocador, que aqui só anota.
        struct.pack_into("<I", ram, at + 0x44, POOL_CLASS)

    def thing(self, at):
        """Uma forma, um botão, um sprite ou um texto."""
        ram = self.ram
        if not at or at in self.seen:
            return
        self.seen.add(at)
        kind, table = word(ram, at), word(ram, at + 0x2C)
        self.classes.add(table)
        if table == SHAPE:
            self.add(at, OBJECT_SIZE, (0x2C, 0x78))
            part = word(ram, at + 0x78) if self.geometry else 0
            while part:
                self.add(part, 0x44, (0x18, 0x3C, 0x40))
                if word(ram, part) == 0x40:
                    self.add(word(ram, part + 0x18), 0x3C)
                    self.textures.add(word(ram, part + 0x18) + 0x38)
                triangles = word(ram, part + 0x3C)
                while triangles:
                    self.add(triangles, 0xC, (4, 8))
                    self.add(word(ram, triangles + 4), max(0x60 * word(ram, triangles), 0x18))
                    triangles = word(ram, triangles + 8)
                part = word(ram, part + 0x40)
        elif table == SPRITE:
            self.add(at, OBJECT_SIZE, (0x2C, 0x30))
            self.sprite(word(ram, at + 0x30))
        elif table == BUTTON:
            self.add(at, OBJECT_SIZE, (0x2C, 0x38, 0x40))
            answer = word(ram, at + 0x40)  # as teclas a que ele responde, cada uma com as suas ações
            while answer and answer not in self.seen:
                self.seen.add(answer)
                self.add(answer, 0xC, (4, 8))
                self.actions(word(ram, answer + 4))
                answer = word(ram, answer + 8)
            record = word(ram, at + 0x38)
            while record:
                self.add(record, 0x30, (4, 0x28, 0x2C))
                self.add(word(ram, record + 0x28), 0x24)
                self.thing(word(ram, record + 4))
                record = word(ram, record + 0x2C)
        elif table == TEXT:
            self.add(at, TEXT_SIZE, POINTERS[TEXT_SIZE])
            for k in (0x90, 0x94, 0x98):
                self.text_block(word(ram, at + k), 1)
            for k in (0x9C, 0xA0):
                self.text_block(word(ram, at + k), 2)
        else:
            self.add(at, OBJECT_SIZE, (0x2C,))
        assert kind < 16, f"objeto de filme desconhecido em 0x{at:X}"

    def frames(self, sprite):
        """Os quadros de um sprite: o rótulo e os comandos de cada um."""
        ram, frames, count = self.ram, word(self.ram, sprite + 0x50), half(self.ram, sprite + 0x54)
        self.add(frames, 8 * count, range(0, 8 * count, 4))
        for frame in range(frames, frames + 8 * count, 8):
            self.text_block(word(ram, frame), 1)
            command = word(ram, frame + 4)
            while command:
                kind, flags = word(ram, command), word(ram, command + 0x18)
                pointers = [0x6C]
                if kind == REMOVE or kind in (PLACE, PLACE_MORE) and flags & 2:
                    pointers.append(4)
                    self.thing(word(ram, command + 4))
                if kind in (PLACE, PLACE_MORE) and flags & 0x20:
                    pointers.append(0x64)
                    self.text_block(word(ram, command + 0x64), 1)
                if kind == SCRIPT:
                    pointers.append(0x68)
                    self.actions(word(ram, command + 0x68))
                self.add(command, COMMAND_SIZE, pointers)
                command = word(ram, command + 0x6C)

    def actions(self, at):
        ram = self.ram
        while at and at not in self.seen:
            self.seen.add(at)
            texts = ACTION_TEXTS.get(word(ram, at), ())
            self.add(at, ACTION_SIZE, (0x28, 0x2C, *texts))
            for k in texts:
                self.text_block(word(ram, at + k), 1)
            at = word(ram, at + 0x2C)

    def text_block(self, at, unit):
        end = at
        while at and any(self.ram[end:end + unit]):
            end += unit
        self.add(at, end + unit - at)

    # --- a memória que o player pede e o que o jogo responde -------------------------------------------------
    def allocate(self, size, pointers):
        size = size or 1  # um pedido vazio também tem endereço próprio
        at, self.new_memory = self.new_memory, self.new_memory + (size + 15 & ~15)
        assert self.new_memory <= LIBRARY, "a memória dos testes acabou"
        self.draw.merged().append((at, size, sorted(pointers), True))
        return at

    def hook_loading(self, machine, note):
        """Abrir e soltar um filme: o que é do renderizador e do alocador do jogo só fica anotado. O quadro inteiro do jogo
        (test_port_game) não passa por aqui: ele tem os próprios ganchos de memória."""
        ram, hooks = self.ram, machine.hooks

        def pool_name(to, size, form, key):
            """O nome de um alocador, "%s_%p": o endereço é o quinto argumento."""
            assert string(ram, form) == b"%s_%p"
            whole = string(ram, key) + b"_0x%x" % (machine.registers[8] & 0xFFFFFFFF)
            ram[to:to + min(len(whole), size - 1) + 1] = whole[:size - 1] + b"\0"
            return len(whole)

        struct.pack_into("<2I", ram, SPRITE_POOL + 0x10, 0, GROW)
        struct.pack_into("<2I", ram, SPRITE_POOL + 0x18, 0, FREE_SLAB)
        hooks[SNPRINTF] = pool_name
        hooks[PREPARE_TEXTURE] = lambda at, *_: note(f"prepara-textura{at}")
        hooks[DROP_TEXTURE] = lambda at, *_: note(f"solta-textura{at}")
        hooks.setdefault(JOIN_MEMORY, lambda *_: note("junta-memoria"))
        for address in FREE_MEMORY:
            hooks.setdefault(address, lambda *_: 0)

    def hook_movies(self, machine, note):
        ram, hooks, signed = machine.ram, machine.hooks, lambda v: ee_interp.signed(v, 32)

        def text(at):
            if not at:
                return "(nulo)"
            memory, start = (machine.pad, at - ee_interp.SCRATCHPAD) if at >= ee_interp.SCRATCHPAD else (ram, at)
            return shown(string(memory, start))

        def grow(pool, size, *_):
            count, each = struct.unpack_from("<2I", ram, pool + 8)
            note(f"bloco{size}")
            first = size - count * each
            return self.allocate(size, [0, 4, *(first + each * i + k for i in range(count) for k in NODE_POINTERS)])

        def sentence(this, key, table, *rest):
            if not table:
                return self.game_text(this, key)
            total = len(string(ram, key)) + len(string(ram, table))
            note(f"frase:{text(key)},{text(table)}")
            if total % 4 == 0:
                return 0
            letters = [*string(ram, key)[:0x80], ord("!") if total % 3 else 0x0D] if total % 7 else []
            struct.pack_into(f"<{len(letters) + 1}H", ram, ANSWER, *letters, 0)
            return ANSWER

        def name(_, key, *rest):
            note(f"nome:{text(key)}")
            size = len(string(ram, key))
            if size % 3:
                return 0
            struct.pack_into("<2I", ram, FOUND, key, size % 5)
            return FOUND

        if port_hud_draw.CODE in hooks:  # a tabela de textos é a mesma da HUD
            self.game_text = hooks[port_hud_draw.CODE]
            hooks[port_hud_draw.CODE] = sentence
            struct.pack_into("<2I", ram, port_hud_draw.TABLE + 8, 0, NAME)
        library_memory(machine)
        for address in DOUBLES:  # os testes das outras tarefas trocam estas por atalhos que só servem para elas
            hooks.pop(address, None)
        # O sprintf do player é o original, mesmo se o resto do jogo usa um falso: as duas primeiras instruções e um desvio para a terceira.
        ram[OWN_SPRINTF:OWN_SPRINTF + 8] = ram[SPRINTF:SPRINTF + 8]
        struct.pack_into("<2I", ram, OWN_SPRINTF + 8, 0x08000000 | SPRINTF + 8 >> 2, 0)
        hooks[GROW], hooks[SENTENCE], hooks[NAME] = grow, sentence, name
        port_flash_commands.hook_database(machine, note)
        hooks[NEW] = lambda size, *_: self.allocate(size, POINTERS.get(size, ()))
        hooks[NEW_TEXT] = lambda size, *_: self.allocate(size, ())
        hooks[FREE_SLAB] = lambda pool, slab, *_: note(f"bloco-livre{slab}")
        hooks[RELEASE] = lambda at, *_: note(f"livre{at}")
        for address, function in text_library(machine).items():
            hooks.setdefault(address, function)
        port_flash_commands.hook_settings(machine, note)
        hooks[CAPE_CALLS[0x0017C778]] = lambda size, *_: self.allocate(size, CAPE_POINTERS)
        hooks[CAPE_CALLS[0x0017B478]] = lambda size, *_: self.allocate(size, ())
        for code_range, calls in (*((part, OWN_CALLS) for part in PLAYER), *((part, CAPE_CALLS) for part in CAPE_CODE)):
            for at in range(*code_range, 4):
                code = word(ram, at)
                if code >> 26 == 3 and (code & 0x3FFFFFF) << 2 in calls:
                    struct.pack_into("<I", ram, at, 0x0C000000 | calls[(code & 0x3FFFFFF) << 2] >> 2)

    @staticmethod
    def game_text(this, key):
        raise AssertionError("texto pedido sem tabela")
