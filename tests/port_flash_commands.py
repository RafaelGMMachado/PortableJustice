"""Os comandos dos filmes Flash ao jogo: GET (FUN_00335898), UNICODE (FUN_00338008), SET (FUN_00337a30), CHEAT (FUN_00337e00) e
os que mexem no jogo (FUN_00338800, FUN_00339b40, FUN_00339ff0 e FUN_0033af58). O estado que eles usam, o banco de dados, o
memory card e o som falsos e os filmes inventados que os chamam, um comando por quadro. Usado por port_flash_movies e
test_port_flash."""
import struct

import ee_interp
import port_poses

EXISTS, FIND_ROW, NUMBER, FIELD, COUNT, ROW = (0x01FC4F70, 0x01FC4F78, 0x01FC4FC0, 0x01FC4FD0, 0x01FC4FE0, 0x01FC4FF0)  # métodos falsos
FIELD_ANSWER, ROW_ANSWER, SOUND_ANSWER, ROWS = 0x01FC4B00, 0x01FC4B80, 0x01FC4C00, 14
INTEGER, FIND_TEXT = 0x01FC5BF0, 0x01FC5BF8
# As classes inventadas: a de um herói, a de um que não recupera vida, a do parceiro, a lista das partes, a vazia e a parte.
HERO_CLASS, OTHER_CLASS, PARTNER_CLASS, PARTS_CLASS, NO_PARTS_CLASS, PART_CLASS = 0x01FC5000, 0x01FC5180, 0x01FC5300, 0x01FC5400, 0x01FC5440, 0x01FC5480
PARTS, NO_PARTS, PART, METHODS = 0x01FC5B00, 0x01FC5B10, 0x01FC5B20, 0x01FC5C00
PARTNERS, PARTNER_SIZE, POWERS, RUNNING, SOUND_LIST, SOUNDS, HAVE_ITEM = 0x006C3380, 0x1FC, 0x003A5B20, 0x006C1DF8, 0x003F6EFC, 0x00696A10, 0x003A63E8
POWER_NAMES = 0x003D51A8
ITEMS = ("boost_luck", "boost_speed", "boost_efficiency", "boost_duration", "boost_range", "boost_damage", "boost_health", "JLH_collectible")

PLAYERS, PLAYER_SIZE, SHEETS, SHEET_SIZE, SAVES, SAVE_SIZE, CAMERA = 0x006C2D60, 0xB8, 0x003A5CE0, 0x78, 0x006D05A0, 0x34, 0x003FABF8
EPISODES, TEAM, OBJECTIVES, OBJECTIVE, BOUGHT, BOUGHT_COUNT, LEVEL, PADS = (0x003A51E8, 0x004BFF70, 0x004BFF40, 0x003FA950, 0x00575DD0, 0x003FAD8C, 0x00575A18, 0x005ECA50)
SEEN, ORDER, ACTIVE, CARD_SLOT = 0x003A5450, 0x003FB1C8, 0x003FA174, 0x003FB010
# A tela de escolha: as escolhas das formações, os pacotes, quem está escolhido, quem aparece, as capas e as animações.
CHOICES, PACKS, PICKED, SHOWN, CAPES, BLENDS, ON_SCREEN = 0x004BFEC0, 0x004BFF80, 0x003FA940, 0x004C0000, 0x004C00E0, 0x004BFD80, 0x003FA934
TASK_COUNT, TASKS, LUMP_COUNT, LUMPS, LUMP_SIZE = 0x003F7338, 0x00561580, 0x003F7B28, 0x005ADA50, 0x28
HERO_FILM = 0x01D40000  # depois dos pacotes: onde fica o filme inventado
POINTER = 5  # no lugar do tamanho do que muda antes de um comando: um ponteiro
CARD, STEP_CAPE = 0x0031C4C0, 0x00319DD0
# Como add_command_globals, em port/game/flash_commands.cpp: endereço e tamanho.
OWN = ((0x003F6E0C, 4), (0x003F6E44, 4), (0x003F72C8, 4), (0x003F7F7C, 4), (0x003F7F80, 4), (0x003F860C, 4), (0x003FA9A4, 4), (OBJECTIVE, 4),
       (CHOICES, 0xC0), (EPISODES, 16), (BOUGHT_COUNT, 4), (BOUGHT, 0x80), (0x003FB004, 4), (0x003FBF4A, 1), (0x006D5650, 0x80),
       (0x003F6E10, 4), (PLAYERS - PLAYER_SIZE, PLAYER_SIZE),
       (0x003FA218, 1), (0x003FA214, 4), (0x003FA228, 4), (0x003FA234, 4), (0x003FA238, 4), (0x003FA23C, 4), (0x003FA240, 4), (0x003FA244, 4),
       (0x003FA248, 4), (0x006D0552, 1), (0x003F75C4, 4), (0x003F7604, 4), (0x003F7EE8, 4), (0x003F7F84, 4), (0x003FA9A8, 4), (0x003FAFE2, 1),
       (0x003FAFE8, 4), (0x003FAFFC, 4), (0x003FB008, 4), (0x003FB00C, 4), (0x00575278, 0x88), (0x0069E3E0, 16), (0x004C0040, 32),
       (0x003F6E48, 4), (0x003F789E, 1), (0x003F7F88, 4), (0x003FA22C, 4), (RUNNING, 2 * 0x5AC, (0x5A8, 0x5AC + 0x5A8)),
       (PARTNERS, 2 * PARTNER_SIZE, (0, PARTNER_SIZE)),
       (PACKS, 60, range(0, 60, 4)), *((0x003A6940 + 0x360 * i, 4, (0,)) for i in range(15)))
# E as que no quadro inteiro vêm com as outras tarefas (add_shared_command_globals).
SHARED = ((HAVE_ITEM, 0x18), (POWERS, 75 * 4, range(0, 300, 4)), (0x003F6DF8, 4), (0x003F6DFC, 4), (0x003FAB24, 4), (0x003FA0FC, 4), (0x003FA210, 4),
          (0x003FAB48, 4), (0x003FAB40, 4), (0x003F8064, 4), (0x003F7588, 4, (0,)), (SOUND_LIST, 4, (0,)), (0x006978A0, 0x68), (0x003F7F78, 2),
          (SOUNDS, 32 * 0x50, [0x50 * i + k for i in range(32) for k in (8, 0xC, 0x4C)]),
          (0x003F786C, 4), (0x003F6ECC, 4), (0x003F736C, 4), (0x003F7D52, 1), (0x003F7F30, 4),
          (0x003FABF0, 4), (0x003FABF4, 4), (0x003FABCC, 4), (0x003F8058, 4), (ACTIVE, 4), (0x003FA224, 4), (0x003FA1A8, 4), (0x003F7DF8, 4),
          (0x003FA818, 1), (SAVES, 6 * SAVE_SIZE), (SEEN, 16), (0x004C0120, 0x24), (0x003F6E40, 4), (0x003FB000, 4), (CARD_SLOT, 4), (ORDER, 4),
          (SHEETS, 15 * SHEET_SIZE), (POWER_NAMES, 15 * 40, [40 * i + 4 * k for i in range(15) for k in range(9)]), (PLAYERS, 4 * PLAYER_SIZE), (PADS, 0xE0), (LEVEL, 19), (CAMERA, 4),
          (PICKED, 8), (0x003FA948, 4), (0x003FA94C, 4), (0x004C0020, 16), (0x004C0030, 16), (SHOWN, 32), (0x004C0100, 32), (0x004BFFC0, 64),
          *((at, 32, range(0, 32, 4)) for at in (0x004C0060, 0x004C0080, 0x004C00A0, 0x004C00C0, CAPES)),
          (BLENDS, 0x140, [0x28 * i + k for i in range(8) for k in (0, 8, 0xC)]), (0x003F6E20, 4),
          (0x003FA1B8, 4), (0x003FA1B0, 4), (0x003FA1B4, 4), (0x003FA198, 4), (0x003FA230, 4), (0x003FA20C, 4), (0x003FA1A0, 1),
          (0x003F7360, 4), (0x003FAC00, 4), (0x003FAC04, 4), (0x003F798C, 1), (0x003FAFE4, 4), (TASK_COUNT, 4), (0x003F733C, 4),
          (TASKS, 0x200, [16 * i + k for i in range(32) for k in (0, 8)]), (0x004C2200, 0x5C, (0, 0x58)), (0x003F72B4, 4),
          (0x00575CD0, 0x80), (0x00575D50, 0x80), (LUMPS, 64 * LUMP_SIZE, [LUMP_SIZE * i + 0x10 for i in range(64)]), (LUMP_COUNT, 4),
          (port_poses.NEWEST, 4, (0,)), (port_poses.OLDEST, 4, (0,)), (port_poses.LAST_STATE, 4, (0,)), (port_poses.FIRST_STATE, 4, (0,)),
          (port_poses.VBLANK, 4), *((at, port_poses.BUFFER_SIZE, (0x610, 0x614, 0x618)) for at in (port_poses.TEMPORARY, 0x004BECC0)), (0x003FAF10, 4))


def word(ram, address):
    return struct.unpack_from("<I", ram, address)[0]


def add_state(movies, alone):
    """As globais dos comandos, como blocos. `alone`: sem as outras tarefas do quadro, que entregam o resto."""
    ram, add = movies.ram, movies.add
    for at, size, *pointers in OWN:
        add(at, size, *pointers)
    if not alone:
        return
    for at, size, *pointers in SHARED:
        add(at, size, *pointers or [(0,) if at == CAMERA else [PLAYER_SIZE * i + k for i in range(2) for k in (0x6C, 0x70)] if at == PLAYERS else ()])
    add(word(ram, CAMERA), 0x8C)
    for i in range(2):  # são dois jogadores; o port reserva lugar para quatro
        actor = word(ram, PLAYERS + PLAYER_SIZE * i + 0x6C)
        if word(ram, actor) in (HERO_CLASS, OTHER_CLASS):
            add(actor, 0x544, (0,))
        else:
            add(actor, 0x58)
    for i in range(75):
        add(word(ram, POWERS + 4 * i), 0x140)
    for name in {word(ram, POWER_NAMES + 40 * i + 4 * k) for i in range(15) for k in range(9)} - {0}:
        add(name, ram.index(0, name) + 1 - name)
    sounds = word(ram, SOUND_LIST)
    if sounds and pack_files(ram, sounds):
        add(sounds, pack_end(ram, sounds) - sounds, [4 + 12 * i + k for i in range(struct.unpack_from("<H", ram, sounds)[0]) for k in (0, 4)])


def pack_files(ram, pack):
    """O que há num pacote: nome -> endereço."""
    return {bytes(ram[name:ram.index(0, name)]): data
            for name, data in (struct.unpack_from("<2I", ram, pack + 4 + 12 * i) for i in range(struct.unpack_from("<H", ram, pack)[0]))}


def pack_end(ram, pack):
    """Onde acaba um pacote: o começo do próximo, ou um pouco depois do último arquivo dele."""
    others = [word(ram, PACKS + 4 * i) for i in range(15)] + [word(ram, LUMPS + LUMP_SIZE * i + 0x10) for i in range(word(ram, LUMP_COUNT))]
    return min([at for at in others if at > pack] + [max(pack_files(ram, pack).values()) + 0x20000])


def add_heroes(movies):
    """Na tela de escolha: os pacotes dos heróis e o que faz a pose deles. As filas de poses ficam só com alguns livres."""
    ram, add = movies.ram, movies.add
    if not word(ram, ON_SCREEN) or not any(word(ram, PACKS + 4 * i) for i in range(15)):
        return
    for i in range(8):
        cape = word(ram, CAPES + 4 * i)
        if cape:
            add(cape, 0x3E0, (0x39C, 0x3A0, 0x3A4, 0x3D0))
            add(word(ram, cape + 0x39C), 0x30 * word(ram, cape + 0x3A8) * word(ram, cape + 0x3AC))
        struct.pack_into("<I", ram, BLENDS + 0x28 * i, 0), struct.pack_into("<I", ram, BLENDS + 0x28 * i + 0xC, 0)
    for first, last, size, links, owner, stamp in ((port_poses.OLDEST, port_poses.NEWEST, port_poses.BUFFER_SIZE, (0x614, 0x618), 0x610, (0x61C, 0)),
                                                   (port_poses.FIRST_STATE, port_poses.LAST_STATE, port_poses.STATE_SIZE, (0xC, 0x10), 0x14, (8, 1000000))):
        items = port_poses.walk(ram, first, links[1])[:6]
        port_poses.link(ram, first, last, items, *links)
        for at in items:
            struct.pack_into("<I", ram, at + owner, 0), struct.pack_into("<i", ram, at + stamp[0], stamp[1])
            add(at, size, (*links, owner, *((0,) if owner == 0x14 else ())))
        for at, blend in zip(items, (BLENDS, BLENDS + 0x28 * 3, BLENDS + 0x28 * 4)):  # três que já estavam na tela têm pose e chaves
            layer = 8 if owner == 0x14 else 0
            struct.pack_into("<I", ram, at + owner, blend + layer)
            struct.pack_into("<I", ram, blend + (0xC if layer else 0), at)
    for pack in sorted({word(ram, PACKS + 4 * i) for i in range(15)} - {0}):
        pointers = [4 + 12 * i + k for i in range(struct.unpack_from("<H", ram, pack)[0]) for k in (0, 4)]
        idle = pack_files(ram, pack).get(b"idleb.anm")
        if idle:
            pointers += [idle - pack + k for k in (8, 0xC, 0x10, 0x34, 0x38)]
        end = pack_end(ram, pack)
        add(pack, end - pack, pointers)
        for i in range(struct.unpack_from("<H", ram, pack)[0]):
            name = word(ram, pack + 4 + 12 * i)
            if not pack <= name < end:  # renomeado por put_heroes
                add(name, ram.index(0, name) + 1 - name)


# --- o memory card e as capas ----------------------------------------------------------------------------------------
def cape_sizes(ram, cape):
    """As medidas de uma capa, sem os ponteiros."""
    return port_poses.pose_hash(bytes(ram[cape + 0x300:cape + 0x39C])), port_poses.pose_hash(bytes(ram[cape + 0x3A8:cape + 0x3D0]))


def hook_actions(machine, note):
    ram, calls = machine.ram, 0

    def card(command, result, *_):
        """Como invented_card, em port/game/flash_commands.cpp."""
        nonlocal calls
        calls += 1
        note(f"cartao{command}")
        if command in (7, 8) and result:
            struct.pack_into("<i", ram, result, 100 + calls)
        return {0x14: int(calls % 5 == 0), 0x17: calls * 7 % 17 % 16, 9: 100 + calls}.get(command, 1)

    def step_cape(cape, motion, *_):
        memory, at = machine.where(motion, 48) if motion else (None, 0)
        note(",".join(map(str, [f"capa{cape}", *cape_sizes(ram, cape), port_poses.pose_hash(bytes(memory[at:at + 48])) if motion else 0, *machine.fregs[12:15]])))

    machine.hooks[CARD], machine.hooks[STEP_CAPE] = card, step_cape


def hook_settings(machine, note):
    """As fronteiras de port/game/flash_settings.cpp: som, vídeo, o parceiro e a recuperação de vida e energia."""
    ram, hooks, calls = machine.ram, machine.hooks, 0
    signed = lambda value: ee_interp.signed(value, 32)
    real = lambda: signed(machine.fregs[12])

    def text(at):
        memory, start = machine.where(at, 1)
        return "".join(chr(c) if 0x20 < c < 0x7F else "?" for c in memory[start:memory.index(0, start)])

    def channel(number, *_):
        nonlocal calls
        note(f"canal{number}")
        calls += 1
        return 0x21 if calls % 3 == 0 else 0

    def playing(*_):
        nonlocal calls
        note("video-toca")
        calls += 1
        return calls % 2

    def part_method(method):
        whole = method not in (27, 37)
        return lambda _, value, *rest: note(f"recupera{method},{signed(value) if whole else real()}")

    hooks.update({
        0x001A1CB8: channel, 0x0031C578: playing, 0x001A2F00: lambda number, *_: note(f"volume{number},{real()}"),
        0x001A0ED0: lambda number, name, flags, *_: note(f"fala{number},{text(name)},{flags}"),
        0x0031C5F8: lambda *_: note(f"video-volume{real()}"), 0x0031C618: lambda name, *_: note(f"video-menu:{text(name)}"),
        0x0031C540: lambda now, *_: note(f"video-fecha{now}"), 0x0031C5A8: lambda name, *_: note(f"video-abre:{text(name)}"),
        0x0031C658: lambda *_: note("video-menu-fecha"), 0x001E3708: lambda player, *_: PARTNERS + PARTNER_SIZE * player,
        0x00382778: lambda *_: PART})
    methods = [(HERO_CLASS, 42, lambda *_: PARTS), (OTHER_CLASS, 42, lambda *_: NO_PARTS), (PARTS_CLASS, 4, lambda *_: PART), (NO_PARTS_CLASS, 4, lambda *_: 0),
               (PARTNER_CLASS, 1, lambda _, player, *rest: note(f"parceiro-entra{player}")), (PARTNER_CLASS, 3, lambda partner, *_: note(f"parceiro-sai{partner}")),
               *((PART_CLASS, method, part_method(method)) for method in (24, 25, 27, 32, 33, 34, 37))]
    for i, (table, method, function) in enumerate(methods):
        struct.pack_into("<2I", ram, table + 8 * method, 0, METHODS + 8 * i)
        hooks[METHODS + 8 * i] = function
    struct.pack_into("<I", ram, PARTS, PARTS_CLASS), struct.pack_into("<I", ram, NO_PARTS, NO_PARTS_CLASS)
    struct.pack_into("<I", ram, PART + 8, PART_CLASS)


# --- o banco de dados falso, igual ao de port/game/flash_commands.cpp ------------------------------------------------
def put_database(ram, table):
    for method, function in ((8, FIND_TEXT), (10, NUMBER), (11, INTEGER), (12, FIELD), (15, EXISTS), (20, COUNT), (22, FIND_ROW), (24, ROW)):
        struct.pack_into("<2I", ram, table + 8 * method, 0, function)


def hook_database(machine, note):
    ram, hooks = machine.ram, machine.hooks

    def text(name):
        memory, at = machine.where(name, 4)
        start = struct.unpack_from("<I", memory, at)[0]
        return bytes(ram[start:ram.index(0, start)])

    def number(name):
        memory, at = machine.where(name + 4, 4)
        return struct.unpack_from("<I", memory, at)[0]

    shown = lambda data: "".join(chr(c) if 0x20 < c < 0x7F else "?" for c in data)

    def exists(_, table, row, field):
        total = ee_interp.signed(number(table) + number(row), 32)
        note(f"existe{total},{shown(text(field))}")
        return int(total % 4 != 2)

    def asked(what, *names):
        note(f"{what}:" + ",".join(shown(text(name)) for name in names))

    def answer(at, data):
        ram[at:at + len(data) + 1] = data + b"\0"
        return at

    def number_of(_, table, row, field):
        asked("numero", table, row, field)
        name, last = text(table), text(field)
        if last == b"effect":  # o de uma melhoria
            value = len(name) * (-.25 if text(row)[-1] % 2 else .25)
        else:
            value = .75 * (last[-1] - 48) + .5 if name == b"~~Heroes_Stats" else 250.0 * len(text(row)) - (900.75 if text(row)[-1:] == b"6" else .75)
        machine.fregs[0] = struct.unpack("<I", struct.pack("<f", value))[0]

    def integer_of(_, table, row, field):
        asked("inteiro", table, row, field)
        return 7 * len(text(row)) + len(text(field))

    def find_text(_, table, row, field):
        asked("procura", table, row, field)
        if len(text(row)) % 3 == 0:
            return 0
        memory, at = machine.where(machine.registers[8] & 0xFFFFFFFF, 4)
        struct.pack_into("<I", memory, at, answer(SOUND_ANSWER, b"som_" + text(row)[:12]))
        return 1

    def field_of(_, table, row, field):
        asked("campo", table, row, field)
        return answer(FIELD_ANSWER, b"Fase " + text(row)[:40])

    def count(_, table, *rest):
        asked("linhas", table)
        return ROWS

    def row_name(_, table, row, *rest):
        note(f"linha{ee_interp.signed(row, 32)}:{shown(text(table))}")
        return answer(ROW_ANSWER, (f"{ITEMS[row & 7]}{row >> 3 & 7}" if text(table)[2:3] == b"I" else f"e{row // 5 + 1}l{row % 5 + 1}").encode())

    def find_row(_, table, row, *rest):
        asked("acha", table, row, row)
        name = text(row)
        return (-1 if len(name) % 5 == 4 or name[-1:] == b"9" else 2 * len(name) + name[-1] % 8) & 0xFFFFFFFF

    hooks[FIND_ROW], hooks[INTEGER], hooks[FIND_TEXT] = find_row, integer_of, find_text
    hooks[EXISTS], hooks[NUMBER], hooks[FIELD], hooks[COUNT], hooks[ROW] = exists, number_of, field_of, count, row_name


# --- os casos inventados ---------------------------------------------------------------------------------------------
SEEDS = 20
GET = {"CUR_COSTUME": range(-1, 9), "CUTSCENES": (0, 20, 44, 47, 48), "LEVEL_NAMES": (0, 5, 12, 14), "SAVED_GAME": range(6), "SAVED_GAME_DETAILS": range(-1, 7), "STATS": (1, 2),
       **{name: (0,) for name in """EPISODE GAME_DATA BOOST_INVENTORY CHALLENGE_MISSIONS CHARS_LOCKED CHEATS CONT_COUNT CURRENT_GAME DEVICE_COUNT NUM_LEVELS
MISSION_OBJECTIVE MODE NUM_CHARS OPTIONS PARENT PLATFORM PLAYERS PLAYERNM SAVED_GAMES TEAMS NADA""".split()}}
UNICODE = ("FRONTEND", "OPTIONS", "PAUSE", "SAVELOAD", "NADA")
FIELDS = """heading name line1 line2 healthNum energyNum bio Msg expLevelNum expPointsNum expRequiredNum text0 text1 text2 p1skillCount p2skillCount LINE1""".split()
CHILDREN = [f"m{i}" for i in range(10)] + [f"t{i}" for i in range(11)] + [f"menu{i}" for i in range(6)]
SAVE_NAMES = ("", "empty", "EMPTY", "corrupt", "corrupt", "e1l3", "e2l4", "abc", "e1l3abcdefgh", "e11l5", "Corrupt")


FUNCTIONS = """00335898 00338008 001105a0 00335778 001aa800 001aa6a8 001aa650 001acaf0 001719b8 00171a88 001105c0 001c01b0 00111718 00111728 0018a808
001c0210 001198b0 00119840 00331ef0 00110580 00110560 00166340 0019be28 001abd20 00110340"""
# O que os dois comandos não alcançam: (início, fim).
UNREACHABLE = (
    # As tabelas de textos e o banco de dados, criados na partida.
    (0x00171AAC, 0x00171AB4), (0x001ABD7C, 0x001ABD84), (0x003357A8, 0x003357B0), (0x00335808, 0x00335818), (0x00335F70, 0x00335F80),
    (0x00335FE0, 0x00335FF0), (0x00336524, 0x0033652C), (0x003365F0, 0x00336600), (0x00336688, 0x00336698), (0x00336738, 0x00336748),
    (0x003367A0, 0x003367B0), (0x00336844, 0x00336854), (0x00336DCC, 0x00336DDC), (0x00336EC4, 0x00336ED4), (0x00336F30, 0x00336F40),
    (0x00337058, 0x00337068), (0x00337130, 0x00337138), (0x00337194, 0x003371A0), (0x003372C0, 0x003372D0), (0x003373D4, 0x003373E4),
    (0x0033742C, 0x00337434), (0x003375F4, 0x00337604), (0x0033792C, 0x0033793C), (0x003380C4, 0x003380D4), (0x00338194, 0x003381A4),
    (0x00338204, 0x00338214), (0x00338248, 0x00338258), (0x003382A0, 0x003382B0), (0x00338338, 0x00338348), (0x003383A4, 0x003383B4),
    (0x00338408, 0x00338418), (0x0033847C, 0x0033848C), (0x003384CC, 0x003384DC), (0x00338534, 0x00338544), (0x0033859C, 0x003385AC),
    (0x00338600, 0x00338610), (0x00338670, 0x00338680), (0x003386D4, 0x003386E4), (0x00338784, 0x00338794),
    (0x00331F10, 0x00331F1C),  # texto sem nome
    (0x00171620, 0x00171624), (0x00171628, 0x00171630), (0x001717E0, 0x001717E4), (0x001717E8, 0x001717F0), (0x00171840, 0x00171844), (0x00171848, 0x00171850),
    (0x00112BB8, 0x00112BBC), (0x00112BC0, 0x00112BC4),  # raiz de número negativo
    *((at, at + 0x18) for at in (0x001C09A8, 0x001C09FC, 0x001C0A50, 0x001C0AA4, 0x001C0AF8, 0x001C0B50, 0x001C0BD8, 0x001C0C3C)),  # malha de 2^31 linhas
    # O mesmo, em SET, CHEAT e nos comandos de O a U.
    *((at, at + 4) for at in (0x001AA438, 0x001AA4F8, 0x001AA940, 0x001AAA00, 0x001AAB28, 0x001AAF48, 0x001AB35C, 0x001AB540, 0x001AC87C, 0x001AC8F8,
                              0x001ACA24, 0x001AD15C, 0x001AD208, 0x001BF574, 0x001C7894, 0x001C7938, 0x001C8A68, 0x0033A42C, 0x0033A4F4, 0x0033ACB8, 0x0033AD84)),
    *((at, at + 16) for at in (0x0033A7CC, 0x0033ABBC, 0x0033AC6C, 0x0033AE04)), (0x001AC900, 0x001AC908),
    (0x00331FB0, 0x00331FBC),  # texto sem nome
    (0x00331FC4, 0x00331FC8),  # filme sem nenhum texto
    (0x00110FD8, 0x00110FEC),  # FREE_BOOSTS começa de uma lista vazia, em que os seis cabem
    (0x001187D0, 0x00118800),  # os créditos na tela inteira
    (0x001C8880, 0x001C89E4), (0x001C89F8, 0x001C8A30),  # as falas de outros acontecimentos
    (0x0033EA90, 0x0033EA94),  # a mesma condição já foi vista logo antes
    (0x00110F8C, 0x00110F90), (0x00111054, 0x00111058), (0x0033A318, 0x0033A31C),  # divisão por zero, com divisor fixo
    (0x00110704, 0x00110708), (0x00338C68, 0x00338C6C), (0x003396FC, 0x00339700), (0x00339790, 0x00339794),  # divisão por zero
)


# Os comandos que mexem no jogo; os de baixo só rodam com um herói de verdade (CHAR_VIEW).
ACTIONS = """00338800 00339b40 0033af58 00161cf0 00335400 001abf10 00171798 001c02a8 00110568 00110600 00110760 00110320 0019a028 0019a040 0019a078
001715b0 0018a848 0019a0a0 0019a0c8 0019a0f0 0019a1f8 003303e8 00330d60 0019a178 00110350 00189fa8 0019a020 00148240 001c0338 0019a250 00147c78"""
# Fora daqui, por terem ramos que só outros usam: FUN_001bf978 (os nomes das imagens da HUD), FUN_00106a88 e FUN_00113170.
HEROES = "0010f230 00108588 00112e30 001c0750 00176b68 001c04b8 001c0478 00112988 003811b0 00381290 00112d00"
HERO_SEEDS = 16
# SET, CHEAT e os comandos de O a U, com o que só eles usam.
SETTINGS = """00337a30 00337e00 00339ff0 00166348 001a1278 001cccc8 001cce40 00331f90 00110f38 00171580 00111260 001abb80 001abe00 001ad0d0
001c77d8 00110348 00110400 00118780 00161d90 001aa820 001aaaa8 001aaec8 001abe48 001ac9b0 001ac7d0 001ad2b0 001bf6d0 001be3a0 001bf4e8
001c0070 001c0230 001aa3b0 001aa628 001aa750 001aa720 001ab2d0 001ab4b0 003354b8 0033e980 0033e9e8 0033eb20 0014fe28 001c87a0 001acf48
00110da8 001ccd58 001ccca8 001cce68 00110c68 00110c88 00110d30 001c02c8"""
SETTING_SEEDS = 16
ARROWS = ("UpArrow", "DownArrow")


def missing(elf, code, functions=FUNCTIONS):
    """As instruções dos comandos que não rodaram, fora os `nop` de alinhamento."""
    import port_flash_draw
    return port_flash_draw.missing(elf, code, port_flash_draw.ranges(functions), UNREACHABLE)


def put_state(film):
    ram, rng, write = film.ram, film.rng, film.write
    text = lambda at, size, value: ram.__setitem__(slice(at, at + size), value.encode().ljust(size, b"\0"))
    percent = lambda: rng.choice((0.0, 1.0, .7, .3, .005, rng.random()))
    for at in (0x003F72C8, 0x003F7F7C, 0x003F7F80, 0x003F860C):
        write(at, "f", percent())
    for at, values in ((0x003F6E0C, (1, 2, 3)), (0x003F6E44, (0, 0, 1)), (0x003FA9A4, (0, 1)), (OBJECTIVE, (0, 1, 2)), (0x003FB004, (0, 0, 1)),
                       (0x003F6E10, (2, 4, 7, -3)), (0x003FABF0, (1, 2)), (0x003FABF4, (0, 1, 2)), (0x003FABCC, (0, 1, 2)), (0x003F8058, (0, 1, 5)),
                       (ACTIVE, (-1, 0, 1)), (0x003FA224, (-1, 0, 5)), (0x003FA1A8, (0, 1)), (0x003F7DF8, (0, 1)), (0x003F6E40, (0, 0, 1)),
                       (0x003FB000, (0, 0, 1)), (CARD_SLOT, range(6))):
        write(at, "i", rng.choice(values))
    write(0x003FBF4A, "b", rng.choice((0, 1, 2)))
    write(0x003FA818, "b", rng.choice((0, 1, 3, -1)))
    for i in range(3):
        text(OBJECTIVES + 16 * i, 16, rng.choice(("", "obj_final", f"e{i}l1_a")))
    write(TEAM, "4i", *(rng.choice((-1, rng.randrange(15))) for _ in range(4)))
    text(EPISODES, 16, rng.choice(("e01", "e11", "e11", "e7", "")))
    count = rng.choice((0, 3, 12, 32))
    write(BOUGHT_COUNT, "i", count)
    for i in range(32):
        write(BOUGHT + 4 * i, "2H", rng.randrange(64), rng.choice((0, 1, 1, 2, 5)))
    text(LEVEL + 9, 10, rng.choice(("e1l1", "E2L3", "e3l4", "outra", "")))
    write(PADS + 4, "i", rng.choice((0, 1))), write(PADS + 0x3C, "i", rng.choice((0, 15)))
    write(ORDER, "2B", *rng.choice(((0, 1), (1, 0), (0, 0))))
    ram[0x004C0120] = rng.randrange(16)
    camera = film.put(bytes(0x38))
    write(camera + 0x34, "i", rng.choice((1, 7)))
    write(CAMERA, "I", camera)
    for i in range(-1, 4):
        at = PLAYERS + PLAYER_SIZE * i
        write(at, "ib", rng.randrange(15), rng.randrange(1, 25))
        write(at + 0xC, "2f", rng.uniform(0, 300), rng.uniform(100, 300))
        write(at + 0x8C, "10i", *(rng.choice((0, 3, -1, 7)) for _ in range(10)))
        write(at + 0x48 - 4, "3f", 0, rng.uniform(0, 90), 100.0)
        actor = film.put(bytes(0x50) + struct.pack("<Q", rng.getrandbits(40) & ~0x800000 | rng.choice((0, 0, 0x800000)))) if i >= 0 and film.chance(.8) else 0
        write(at + 0x6C, "2I", actor, rng.choice((0, 0, 1)))
    for i in range(15):
        at = SHEETS + SHEET_SIZE * i
        ram[at:at + SHEET_SIZE] = bytes(rng.choice((0, 1, 2, 3, 7, 9)) for _ in range(SHEET_SIZE))
        write(at, "4Bif", rng.choice((0, 1, 1, 2)), rng.randrange(256), 0, rng.randrange(1, 40), rng.randrange(100000), 1.0)
        write(at + 0x10, "f", rng.uniform(0, 90000))
    for i in range(6):
        at = SAVES + SAVE_SIZE * i
        ram[at:at + SAVE_SIZE] = bytes(SAVE_SIZE)
        text(at, 16, rng.choice(SAVE_NAMES))
        write(at + 0x10, "7b", rng.choice((0, 0, 1)), *(rng.choice((-1, 15, *range(15), *range(15))) for _ in range(2)), rng.randrange(6),
              rng.choice((0, 0, 0, 0, 0, 1)), rng.choice((0, 0, 1)), rng.choice((0, 0, 1)))
    write(SEEN, "2Q", *rng.choice(((0xFFFFFFFF, 0xFFFFFFFF), (0xFFFFFFFF, 0x3FF), (0x3FFF, 0), (1 << 31 | 0xFFFF, 1), ((1 << 32) - 2, 0xFFFF), (0xFFFFFFFF, (1 << 32 | 0xFFFFFFFF)))))


def put_directed(film, seed):
    """O que o sorteio quase nunca acerta, por cima do estado sorteado."""
    write = film.write
    # O segundo herói: em campo, caído, com outra flag, sem controle e ausente.
    flags, busy = ((0, 0), (0x800000, 0), (0x400000, 0), (0, 1), (None, 0))[seed % 5]
    write(ORDER, "2B", 0, 1)
    write(PLAYERS + PLAYER_SIZE + 0x6C, "2I", 0 if flags is None else film.put(bytes(0x50) + struct.pack("<Q", flags)), busy)
    # O jogo salvo da vez está inteiro, e o jogo já foi terminado em nenhum, só no último ou no primeiro.
    write(CARD_SLOT, "i", 1), write(0x003FB004, "i", 0)
    for i in range(6):
        write(SAVES + SAVE_SIZE * i + 0x15, "2b", 0, int(i == (-1, 5, 0)[seed % 3]))
    write(SAVES + SAVE_SIZE, "16sb", b"e2l1", 0)
    for i, heroes in ((2, (-1, 3)), (3, (4, 15)), (4, (14, 0))):  # heróis fora da tabela e no fim dela
        write(SAVES + SAVE_SIZE * i, "16s3b", b"e1l3", 0, *heroes)


# Os comandos que mexem no jogo -> os argumentos. O CHAR_VIEW vai em put_heroes, com os pacotes de verdade.
def actions(rng):
    pick = lambda *values: rng.choice(values)
    boost = lambda: rng.randrange(80)
    return [*("CON_MISSING CONT1_MISSING CONT_MISSING,1 CONT_MISSING,2 APPLY_OPTIONS CHECK_DEVICE CHECK_FORMAT CHECK_FORMAT,SAVE FORMAT "
              "CHECK_DEVICE_QUERY CHECK_DEVICE_QUERY,SAVE CHECK_DEVICE_QUERY,LOAD BLOCKS_NEEDED CHECK_FOR_JLH CHECK_FREESPACE CHECK_SAVESPACE "
              "COUNT_EMPTY_SLOTS CONTROLLER_CONNECTED,0 CONTROLLER_CONNECTED,1 CREATE_GAME_INIT CREATE_GAME CREATE_GAME_END COUNT_CUTSCENES "
              "DRAW_MODEL,0 DRAW_MODEL,1 DELETE_GAME,-1 DELETE_GAME_QUERY DISMISS_TCR_MESSAGE EXIT EXIT_GAME EXIT_STATS AAAA HHHH VVVV "
              "HIGHLIGHT_TEXT,text0 HIGHLIGHT_TEXT,nenhum IS_BUSY IS_CHALLENGE IS_CREDITS_DONE IS_DEBUG IS_GAME_WON IS_HIGHDEF LOADING LOAD_ERROR "
              "NEXT_TEAM VIBRATE_CONTROLLER WAIT_FOR_PLAYER2 CHAR_REMOVE,0 CHAR_REMOVE,1").split(),
            *["AUTOSAVE_STATUS"] * 3, *["CON_MISSING", "CONT_MISSING,1", "CONT_MISSING,2"] * 2, *["CHECK_DEVICE_QUERY,SAVE", "CHECK_DEVICE_QUERY,LOAD", "CHECK_DEVICE_QUERY"] * 4,
            f"BOOST_QUERY,{rng.randrange(15)},{pick(1, 3, 5)},{pick('', ' ', '   ')}{pick(1, 2, 4)},{boost()}", f"BUY_ITEM,{pick(0, 1, 3)}", f"BUY_COSTUME,{rng.randrange(15)},{pick(0, 3, 255)}",
            *(f"CHAR_ADD,{i},{rng.randrange(15)}" for i in (0, 0, 1, 1, 1)), *(f"CHAR_VIEW,{i},{pick(8, 8, 9)}" for i in (0, 1)),
            *(f"CHANGE_SAVE_SLOT,{i}" for i in (pick(0, 5), pick(6, 9))), *(f"COMBINE_BOOSTS,{boost()},{boost()},{boost()},{boost()}" for _ in range(3)),
            f"DELETE_GAME,{rng.randrange(6)}", f"GAME_TO_LOAD,{rng.randrange(6)}", f"INIT_REPLAY,{pick(0, 1)},{pick(0, 2)}",
            *(f"IS_COSTUME_AVAIL,{i},{rng.randrange(15)},{pick(0, 1, 3)}" for i in (0, 1)), f"LOAD_GAME,{rng.randrange(6)}", f"LOAD_REPLAY,{rng.randrange(6)}",
            f"WARP2LEVEL,{rng.randrange(40)}"]


EDGE_TURNS = (0xEF18, 0x57E5, 0x2EE1)  # giros em que somar 65535 ou 65536 dá outro passo
# O que muda antes de cada um: (endereço, tamanho) -> os valores.
VARIED = {(0x003F798C, 1): (0, 1, 1), (0x003FA218, 1): (0, 0, 1, 2), (0x003FA1B4, 4): (0, 1), (0x003FA230, 4): (0, 1), (0x003FABF0, 4): (1, 2),
          (PADS + 4, 4): (0, 1), (PADS + 0x3C, 4): (0, 15, -1), (PADS + 0x28, 4): (0, 17, 18, 19), (PADS + 0x60, 4): (0, 17, 18, 19),
          (0x003FA198, 4): (0, 1, 2, 3), (0x003FA224, 4): (-1, 0, 5), (0x003FBF4A, 1): (0, 1),
          (0x006D0552, 1): (0, 1), (0x003FA248, 4): (0, 0, 0, *range(1, 16)), (0x003FA818, 1): (0, 1), (0x003F6E10, 4): (2, 4, 7, 8), (PICKED, 4): range(4),
          (PICKED + 4, 4): range(4), (0x003FA948, 4): (0, 1), (0x003FA94C, 4): (0, 1), (OBJECTIVE, 4): (0, 1, 2), (0x003FA238, 4): (0, 1), (0x003FAFE4, 4): (0, 1),
          (0x004C223C, 4): (0, 5), (0x003FA1A8, 4): (0, 1), (0x003F7DF8, 4): (0, 1), (ACTIVE, 4): (-1, 0, 1), (0x003F6E20, 4): (0xADF8D6FC - (1 << 32), 0x70007000), (BOUGHT_COUNT, 4): (0, 3, 20, 31, 31, 32),
          (0x003F7360, 4): (0, 1), (0x003FA1A0, 1): (0, 1, -1), (0x003FAC00, 4): (0, 9), (0x003FAC04, 4): (0, 9), (0x003FA9A8, 4): (0, 9), (0x003F7F84, 4): (0, 1),
          (0x003FB004, 4): (0, 1), (0x003FA23C, 4): (0, 77), (0x003FAFE8, 4): (0, 3), (0x003FAFFC, 4): (0, 3), (0x003FAFE2, 1): (0, 3)}


def put_actions(film):
    """O resto do estado: os itens até o limite, as tarefas da lista e os giros da tela de escolha."""
    rng, write = film.rng, film.write
    for i in range(32):
        write(BOUGHT + 4 * i, "2H", rng.randrange(52), rng.choice((0, 1, 1, 2, 0xFF)))
    write(0x00575CD0, "16s", b"Controle"), write(0x00575D50, "16s", b"Aperte START")
    full = rng.choice((0, 0xFF))
    for i in (3, 20, 31):  # o lugar do próximo item, já cheio: o jogo se recusa a usá-lo
        write(BOUGHT + 4 * i + 2, "H", full)
    for i in range(8):
        write(CHOICES + 0x60 + 4 * i, "i", rng.randrange(-1, 15)), write(SHOWN + 4 * i, "i", rng.choice((8, 9, -1)))
        write(0x004C0020 + 2 * i, "H", rng.choice((*EDGE_TURNS, 0x7FFF, 0x8000, rng.randrange(0x10000))))
    write(PACKS, "15I", *(0x01234560 + 16 * i for i in range(15)))  # ninguém os abre: quem é pedido já está na tela, ou não está liberado
    film.ram[LEVEL + 9:LEVEL + 19] = rng.choice((b"ebonus1", b"ebonus", b"e1l1", b"ebonu")).ljust(10, b"\0")
    tasks = sorted(rng.choice((10, 0x36, 0x37, 0x38, 200)) for _ in range(rng.randrange(5)))
    write(TASK_COUNT, "i", len(tasks)), write(0x003F733C, "i", rng.randrange(-1, len(tasks) + 1))
    for i, priority in enumerate(tasks):
        write(TASKS + 16 * i, "IiIi", 0x00100000 + 16 * i, priority, 0x003D2410, 0)


def settings(rng):
    """SET, CHEAT e os comandos de O a U -> os argumentos."""
    pick = lambda *values: rng.choice(values)
    slot = lambda first: f"{pick(1, 2)},{rng.randrange(15)},{first},{rng.randrange(1, 6)},{10 * rng.randrange(7) + rng.randrange(8)}"
    texts = ["text0", "text1", "text2", "nenhum"]
    return [*("SET_BRIGHTNESS,50 SET_DAMAGE_DISPLAY,1 SET_HUD,0 SET_HUD,1 SET_EXP_SPLIT,30 SET_LINE_SPACING,text0 SET_LINE_SPACING,nenhum,2 "
              "SET_PAD_VIBRATION,1 SET_SUBTITLESON,1 SET_TEXT_COLOR,text1 SET_NADA,1 CHEAT_ALL_HEROES CHEAT_CAPTURE_CAM,0 CHEAT_CAPTURE_CAM,1 "
              "CHEAT_INVULNERABLE,1 CHEAT_INVULNERABLE,0 CHEAT_SUPER_DAMAGE,1 CHEAT_SUPER_DAMAGE,0 CHEAT_UNLIMITED_ENERGY,1 CHEAT_UNLIMITED_ENERGY,0 "
              "CHEAT_NADA PDONE,0 PDONE,1 PLAY_SOUND,som_a PLAY_SOUND,som_b PLAY_SOUND,som_c PLAY_SOUND,som_z PLAY_FRONTEND_SOUND,menu "
              "PLAY_CINEMATIC,attract PLAY_CINEMATIC,0 PLAY_CINEMATIC,47 PRINT,oi REENTER_STATS REVERT_OPTIONS RESET_CONTROLLER RESTART_EPISODE SPACE_NEEDED "
              "RETRIEVE_HAVE_ITEM RETRIEVE_COSTUME SHOW_CREDITS,0 SHOW_CREDITS,1 START_IN_CREDITS START_IN_CREDITS SLOT_TO_SAVE,3 START_GAME,0,0 "
              "START_GAME,1,4 SWAP,1 SWAP,2 TOTAL_SAVE_SIZE UISTRING_TEAM UNPAUSE OOOO TTTT UUUU").split(),
            *(f"SET_LINE_SPACING,{pick('text0', 'text1')},{pick('', '  ')}{pick('1.5', '-0.1', '12.7', '1e1', '.3x', '')}" for _ in range(4)),
            *(f"SET_TEXT_COLOR,{pick('text0', 'text2', 'nenhum')},{pick('', '  ')}{pick(-1, 255, 2147483647, -2147483648, -128)}" for _ in range(4)),
            *(f"SET_{name},{value}" for name in ("MUSIC_VOLUME", "SFX_VOLUME") for value in (0, 70, 100, 33)),
            *["SET_PLAYERS,1"] * 8, *["SET_PLAYERS,2"] * 2, *["CHEAT_FREE_BOOSTS"] * 3, *["CHEAT_FREE_SHIELDS"] * 3, *["PREVIOUS_TEAM"] * 3,
            *(f"CHEAT_{name},{rng.randrange(6)}" for name in ("EXPERIENCE_LEVEL", "SUPERPOWER_LEVEL") for _ in range(5)), f"CHEAT_EXPERIENCE_LEVEL,{rng.randrange(6, 21)}",
            *(f"SLOT_BOOST,{slot(first)}" for first in range(1, 10)), *(f"SLOT_BOOST,{slot(first)}" for first in (4, 5, 6, 7, 8)),
            *(f"SLOT_BOOST,{player},{rng.randrange(15)},{first},{pick(1, 5)},{60 + rng.randrange(8)}" for player in (1, 2) for first in (5, 6)),
            *(f"USE_CREDIT,{player},{first}" for player in (1, 2) for first in range(1, 10)),
            *(f"SAVE_COSTUME,{hero},{pick(0, 1, 3, 255)}" for hero in (3, 3, rng.randrange(15))),
            *(f"SAVE_HAVE_ITEM,{item},{pick(1, 1, 1, 0, 256, 3)}" for item in range(1, 24)),
            *(f"{name},{pick(*texts)},{pick('frase', '  outra frase', 'xyz', 'abcd')}" for name in ("SCRIPTSTRINGS", "UISTRING") for _ in range(4)),
            *(f"UISTRING_CONCAT,{first},{pick(*texts)},{pick('fim', ' 12', '')},{pick('frase', 'xyz', 'abcd', 'oi')}" for first in (0, 1, 2, 1, 1, 0)),
            *(f"TEXT_DY,{text},{pick(5, ' -7', '0')}" for text in ("text0", "nenhum")),
            *(f"{name},{text}" for name in ("TEXT_QUERY", "TEXT_SCROLL_DOWN", "TEXT_SCROLL_UP") for text in (*texts, "text0", "text1", "text0", "text2")),
            "UNHIGHLIGHT_TEXT,text0", "UNHIGHLIGHT_TEXT,nenhum"]


SETTING_VARIED = {(ACTIVE, 4): (0, 1), (0x003F7D52, 1): (0, 1), (0x003F789E, 1): (0, 0, 1), (OBJECTIVE, 4): (1, 2), (BOUGHT_COUNT, 4): (0, 3, 31, 32),
                  (0x003F6E48, 4): range(6), (0x003FAB40, 4): (0, 7), (0x003FAB24, 4): (0, 1), (0x003F786C, 4): (0, 1), (0x003F6ECC, 4): (0, 1), (0x003F6E10, 4): (2, 4),
                  (0x003FA1A8, 4): (0, 1), (0x003F7F30, 4): (0, 1), (0x003FA9A8, 4): (0, 9), (0x003FA244, 4): (0, 384), (0x003F7588, POINTER): (0, PLAYERS),
                  (0x003FAB48, 4): (0, 1), (0x003F736C, 4): (0, 1, 200)}


def put_settings(film):
    """O estado de SET, CHEAT e O a U: heróis com as partes deles, o parceiro, poderes, sons e as melhorias até o limite."""
    ram, rng, write = film.ram, film.rng, film.write
    powers = [film.put(bytes(0x100) + name.ljust(0x40, b"\0")) for name in (b"~~Spunch", b"~~Heatv", b"~~Cold", b"~~Stance", b"~~PBolt", b"~~Cage", b"~~BShot", b"")]
    write(POWERS, "75I", *(0 if i % 9 == 0 else powers[i % 8] for i in range(75)))
    for i in range(2):
        write(PARTNERS + PARTNER_SIZE * i, "I", PARTNER_CLASS)
    for i in range(2):
        at = PLAYERS + PLAYER_SIZE * i
        flags = rng.getrandbits(40) & ~0x800000 | rng.choice((0, 0x800000))
        actor = film.put(struct.pack("<I", rng.choice((HERO_CLASS, HERO_CLASS, OTHER_CLASS))).ljust(0x50, b"\0") + struct.pack("<Q", flags) + bytes(0x4EC))
        write(actor + 0x368, "i", i), write(actor + 0x3D4, "2h", rng.choice((0, 9)), rng.choice((12, 20, 3)))
        write(at, "ib", rng.randrange(15), rng.randrange(1, 21))
        write(at + 6, "3b", 1, 2, 3), write(at + 0x60, "i", 9)
        write(at + 0xC, "f", rng.choice((0.0, 120.0, 55.5))), write(at + 0x14, "2i", 5, 6)
        write(at + 0x1C, "5f", *(rng.choice((1.0, 0.5, 1.25)) for _ in range(5)))
        write(at + 0x38, "2f", rng.choice((0.0, .5)), rng.choice((0.0, 1.5)))
        write(at + 0x6C, "2I", actor, rng.choice((0, PARTNERS, PARTNERS + PARTNER_SIZE)))
        write(at + 0x8C, "10i", *(v for k in range(5) for v in (rng.randrange(75) if k < 4 or film.chance(.5) else 0, rng.randrange(6))))
        running = RUNNING + 0x5AC * i
        ram[running:running + 0x5A8] = bytes(rng.choice((0, 1, 9)) for _ in range(0x5A8))
        write(running + 0x5A8, "I", at if film.chance(.7) else 0)
    names = [name for i in (0, 1) for name in [word(ram, POWER_NAMES + 40 * struct.unpack_from("<i", ram, PLAYERS + PLAYER_SIZE * i)[0] + 4 * k) for k in range(5)]]
    for at, name in zip(powers, names):  # os poderes de quem está em campo
        if name and film.chance(.8):
            text = bytes(ram[name:ram.index(0, name)])
            ram[at + 0x100:at + 0x120] = text.ljust(0x20, b"\0")
    for i in range(15):
        at = SHEETS + SHEET_SIZE * i
        write(at, "4Bi", rng.choice((0, 1, 1)), rng.randrange(256), rng.choice((0, 3, 255)), rng.choice((1, 1, 4, 20)), rng.choice((0, 1, 5, 9)))
        for k in range(9):
            write(at + 0x14 + 11 * k, "11B", rng.randrange(6), *(v for _ in range(5) for v in (rng.randrange(8), rng.randrange(8))))
    ram[HAVE_ITEM:HAVE_ITEM + 0x18] = bytes(rng.choice((0, 1, 7)) for _ in range(0x18))
    # Os itens; o 2 e o 3 podem ser as peças de escudo, contadas pela trapaça.
    for i in range(32):
        write(BOUGHT + 4 * i, "2H", rng.randrange(52), rng.choice((0, 1, 5, 0x20, 0xFF)))
    # Os sons do menu: três tipos, com lugares ocupados até o limite.
    pack = film.put(bytes(4 + 12 * 3))
    sounds = [film.put(bytes(0x3C) + bytes((kind, 0, 0, 0))) for kind in (0, 5, 120)]
    write(pack, "H", 3)
    for i, (name, data) in enumerate(zip((b"som_a", b"som_b", b"som_c"), sounds)):
        write(pack + 4 + 12 * i, "3I", film.put(name + b"\0"), data, 0)
    write(SOUND_LIST, "I", pack)
    ram[0x006978A0:0x00697908] = bytes(rng.choice((1, 3, 40)) for _ in range(0x68))
    busy, full = rng.choice((0, 5, 28)), film.chance(.2)
    for i in range(32):
        at = SOUNDS + 0x50 * i
        ram[at:at + 0x50] = bytes(0x50)
        write(at + 5, "b", 2)
        if full or i < busy:
            write(at + 4, "b", 1), write(at + 8, "I", rng.choice(sounds))
    write(0x003F7F78, "H", rng.choice((0, 127, 5)))
    write(0x003F7F88, "f", rng.choice((1.0, .25)))
    write(0x00575278, "I3f", 1, .5, .25, .75), write(0x00575278 + 0x10, "f9i", .125, *(rng.randrange(9) for _ in range(9)))
    write(0x00575278 + 0x84, "B", rng.choice((0, 1, 255)))
    write(0x004C2200, "I5f", 0, 1.0, 2.0, 3.0, 4.0, 12.5), write(0x004C2200 + 0x3C, "i", 1)
    team = rng.sample(range(15), 4)  # só quem não pode ser escolhido: pôr um herói na tela é com put_heroes
    write(TEAM, "4i", *team), write(CHOICES, "24i", *(rng.choice(team) for _ in range(24)))


def scrolled(rng, text):
    """O que muda num campo de texto antes de rolar: as linhas já roladas, a altura dele e a do texto."""
    height, box = rng.choice(((0.0, 1), (300.0, 1), (85.0, 1), (85.0, 1), (105.0, 1), (40.0, 1), (300.0, 0), (0.0, 0), (30.0005, 1)))
    real = lambda value: struct.unpack("<I", struct.pack("<f", value))[0]
    return [(text + 0x28, 4, box), (text + 0x20, 4, real(10.0)), (text + 0x24, 4, real(rng.choice((40.0, 40.0, 100.0)))), (text + 0x58, 4, rng.choice((0x20, 0x40, 0x60, 0x60, 0))),
            (text + 0x60, 1, rng.choice((0, 1, -1, -2, -3, -9, -128, 127))), (text + 0x74, 4, real(rng.choice((20.0, 20.0, 35.0, 0.0)))), (text + 0x7C, 4, real(height))]


def put_heroes(film, seed):
    """Sobre um savestate da tela de escolha: dá a cada herói uma roupa e um dos pacotes que estão na memória, com os arquivos
    renomeados para o que o jogo vai pedir. Devolve os comandos e o que muda antes de cada um."""
    ram, rng, write = film.ram, film.rng, film.write
    text = lambda at: bytes(ram[at:ram.index(0, at)])
    armoured = seed % 4 == 1  # no episódio 11, a Mulher-Maravilha está de armadura; o jogo o lê de dois lugares
    ram[LEVEL + 9:LEVEL + 19] = (b"e11l5" if armoured and seed % 8 == 1 else b"e1l1").ljust(10, b"\0")
    ram[EPISODES:EPISODES + 16] = (b"e11" if armoured else b"e01").ljust(16, b"\0")
    write(TEAM, "4i", 7, -1, -1, -1)
    packs = sorted({word(ram, PACKS + 4 * i) for i in range(15)} - {0})
    caped = [at for at in packs if b"cape16.vif" in pack_files(ram, at)]
    heroes = [(0, 1, 2, 6), (3, 6, 12, 13), (3, 4, 5, 2), (0, 1, 3, 6)][seed % 4]
    lumps = {word(ram, LUMPS + LUMP_SIZE * i + 0x10): LUMPS + LUMP_SIZE * i for i in range(word(ram, LUMP_COUNT))}
    others = [i for i in (4, 5, 8, 9, 10, 11) if i not in heroes][:len(packs) - len(caped)]
    owns = {pack: text(at) for pack, at in lumps.items()}
    for pack in packs:  # sem nenhum nome antigo, para um pacote não passar por outro
        write(lumps[pack], "16s", b"livre")
    if seed % 8 == 2:  # um arquivo avulso com o nome do pacote da armadura não conta como pacote
        at = next(at for pack, at in lumps.items() if pack not in packs)
        write(at, "16s", b"wwo_armd.lmp"), write(at + 0x14, "i", 1)
    for hero, pack in zip((*heroes[:len(caped)], *others), (*caped, *(at for at in packs if at not in caped))):
        sheet = SHEETS + SHEET_SIZE * hero
        write(sheet + 1, "B", ram[sheet + 1] & 0xF0 | (seed // 4 + hero) % 4)
        if hero == 3 and seed % 8 == 6:  # com o pacote da armadura na memória, é ela que vale
            write(lumps[pack], "16s", b"wwo_armd.lmp")
        machine = ee_interp.Machine(bytearray(ram))
        machine.hooks.update(strings(machine))
        name = b"wwo_armd.lmp" if hero == 3 and armoured else text_at(machine, machine.call(0x001BF978, 0, hero, 0, 0, gp=0x003FECF0))
        write(PACKS + 4 * hero, "I", pack)
        write(lumps[pack], "16s", name)
        small = hero == 13 or hero == 6 and ram[sheet + 1] & 0xF < 2
        changed = {owns[pack][:-3] + end: name[:-3] + end for end in (b"vif", b"tex")}
        if small:
            changed.update({b"cape16." + end: b"cape8." + end for end in (b"vif", b"tex")})
        extra = {3: b"lasso.", 6: b"tophat."}.get(hero)
        if extra and film.chance(.6):
            spare = [file for file in pack_files(ram, pack) if file.endswith(b".vag")][:2]
            changed.update(zip(spare, (extra + b"vif", extra + b"tex")))
        entries = []
        for i in range(struct.unpack_from("<H", ram, pack)[0]):
            at, data, rest = struct.unpack_from("<3I", ram, pack + 4 + 12 * i)
            new = changed.get(text(at), text(at))
            entries.append((new, at if new == text(at) else film.put(new + b"\0"), data, rest))
        for i, (_, *fields) in enumerate(sorted(entries)):
            write(pack + 4 + 12 * i, "3I", *fields)
    ready, orders = [*heroes[:len(caped)], *others], []
    for hero in (*ready, 7, *heroes[:len(caped)], *rng.sample(ready, 3)):
        if not orders or film.chance(.5):  # senão, no mesmo lugar do anterior
            player, picked = rng.randrange(2), rng.choice((0, 0, 3))
        orders.append((f"CHAR_VIEW,{player},{hero}", [(PICKED + 4 * player, 4, picked), (0x003FA1A8, 4, rng.randrange(2))]))
    return orders


def strings(machine):
    import port_flash_movies
    return port_flash_movies.text_library(machine)


def text_at(machine, at):
    return bytes(machine.ram[at:machine.ram.index(0, at)])


def put_commands(film, seed=None, kind=""):
    """Dois sprites com um comando em cada quadro; devolve as chamadas (sprite, quadro, com script). `kind`: "" pede dados do
    jogo, "actions" mexe nele, "heroes" põe um herói na tela de escolha e "settings" muda opções, trapaças e o resto."""
    from port_flash_scripts import MOVIE, push
    rng = film.rng
    acting, heroes, setting = kind == "actions", kind == "heroes", kind == "settings"
    if heroes:
        views = put_heroes(film, seed)
    else:
        put_state(film)
    if not heroes and seed is not None and seed % 2:
        put_directed(film, seed // 2)
    if acting:
        put_actions(film)
    if setting:
        put_settings(film)
    level = film.put(bytes(0x10))
    root, _ = film.plain(level, 0, holder=False)
    film.write(level + 8, "2I", root, root)
    node = film.put(struct.pack("<I", level).ljust(0x24, b"\0") + b"_level0".ljust(0x20, b"\0") + struct.pack("<3I", 0, 0, 0))
    film.write(MOVIE, "I", film.put(struct.pack("<I", node)))

    texts = {}

    def fields(sprite, names):
        last = sprite + 0xC4
        for name in names:
            text = film.text(rng.randrange(1, 5), name)
            texts.setdefault((sprite, name), text)
            item = film.put(struct.pack("<2I", text, 0))
            film.write(last, "I", item)
            last = item + 4

    def children(sprite, names):
        last, made = sprite + 0x88, []
        for name in names:
            child, held = film.plain(level, sprite)
            film.write(child + 0xC0, "I", film.string(name))
            if name in ARROWS:
                film.frames(child, [(label, 0) for label in ("on", "off", None)])
                film.write(child + 0x54, "4H", 3, 3, 2, 2)
            if name[1:] != "3":  # um sem nenhum texto
                fields(child, [field for field in ("text", "value", "name") if film.chance(.9)])
            last = film.link(last, child, held)
            made.append(child)
        return made

    inner = children(root, [*CHILDREN, *(ARROWS if setting and seed % 4 else ()), "tela"])[-1]
    messages = [f"Msg{i}" for i in range(1, 5)] if acting else ["msgTeam", ""] if setting else []
    fields(root, FIELDS + messages), fields(inner, FIELDS[::2] + messages)
    children(inner, [name for name in (*CHILDREN, *(ARROWS if setting else ())) if film.chance(.6)])
    calls, actors = [], [word(film.ram, PLAYERS + PLAYER_SIZE * i + 0x6C) for i in range(2)]
    for sprite in (root, inner)[:1 if heroes else 2]:
        orders = [f"GET_{name},{value}" if value or film.chance(.5) else f"GET_{name}" for name, values in GET.items() for value in values]
        orders += [f"UNICODE_{name}" for name in UNICODE if sprite == root or name not in ("FRONTEND", "PAUSE")]  # sem conferir se o filho existe
        if acting:
            orders = actions(rng)
        if setting:
            orders = settings(rng)
        if heroes:
            orders = [order for order, _ in views]
        else:
            rng.shuffle(orders)
        film.frames(sprite, [(None, film.order(4, script=film.assemble(push(f"CMD_{order}") + [(0x26,)]))) for order in orders])
        film.write(sprite + 0x54, "2H", len(orders), len(orders))
        for frame, order in enumerate(orders):
            pokes = [(*where, rng.choice(values)) for where, values in VARIED.items() if film.chance(.7)] if acting else []
            if setting:
                pokes = [(*where, rng.choice(values)) for where, values in SETTING_VARIED.items() if film.chance(.7)]
                pokes += [(PLAYERS + PLAYER_SIZE * i + 0x70, POINTER, rng.choice((0, 0, PARTNERS + PARTNER_SIZE * i))) for i in (0, 1)]
                pokes += [(pad + 4 * k, 4, rng.choice((0, 8))) for pad in (PADS, PADS + 0x38) for k in (2, 3, 4)]
                away = order.startswith(("SET_PLAYERS", "CHEAT_INV")) and rng.choice(((), (), (0,), (1,), (0, 1))) or ()  # no menu inicial não há ninguém em campo
                pokes += [(PLAYERS + PLAYER_SIZE * i + 0x6C, POINTER, 0 if i in away else actor) for i, actor in enumerate(actors)]
                if order == "PREVIOUS_TEAM":
                    pokes.append((OBJECTIVE, 4, rng.choice((1, 2))))
                if order.startswith("TEXT_") and (sprite, order.split(",")[1]) in texts:
                    pokes += scrolled(rng, texts[sprite, order.split(",")[1]])
            if heroes:
                pokes = views[frame][1]
            elif order.startswith("CHAR_VIEW"):  # quem se pede já está lá
                player, hero = map(int, order.split(",")[1:])
                pokes += [(PICKED + 4 * player, 4, rng.randrange(4))] + [(SHOWN + 16 * player + 4 * i, 4, hero) for i in range(4)]
            if order == "NEXT_TEAM":  # com três formações, o próximo objetivo já é outra coisa
                pokes.append((OBJECTIVE, 4, rng.randrange(2)))
            calls.append((sprite, frame, 1, pokes))
    if not heroes:
        rng.shuffle(calls)
    return calls
