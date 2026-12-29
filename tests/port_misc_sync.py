"""A tarefa "gameMiscSync" (FUN_0015ec98) para test_port_game: pausa, segunda tela, códigos secretos, vídeo e checkpoint.

A tarefa é o código original. São falsos dos dois lados: o player Flash, a segunda tela, salvar e recarregar, a troca de
herói, calar os sons, juntar a memória e o banco de dados que os códigos consultam.
"""
import struct

import ee_interp
import port_particle_draw as effects
from port_hud_draw import value, word
from port_models import text_at

# Na ordem de g_blocks, em port/game/misc_sync.cpp.
BLOCKS = ((0x003FAC6A, 1), (0x003FAC6B, 1), (0x003FA1A0, 1), (0x003FA818, 1), (0x003F8054, 1), (0x003F8055, 1), (0x003A63E8, 0x18),
          *((a, 4) for a in (0x003F85F4, 0x003FA198, 0x003FA20C, 0x003FA224, 0x003FA210, 0x003FA158, 0x003FA1AC, 0x003FA164, 0x003FA1A8,
                             0x003FA1B0, 0x003FA1A4, 0x003FA1B8, 0x003FA0FC, 0x003FA1BC, 0x003FA1C0, 0x003F8050, 0x003FB000, 0x003F7178,
                             0x003F717C, 0x003F7180, 0x003F7184, 0x003F7188, 0x003FA9AC, 0x003FA9B0)),
          (0x00575258, 0x10), (0x00575268, 0x10), (0x003FA9B8, 8), (0x003A5460, 0x10), (0x003A5470, 0x10), (0x003A5450, 0x10),
          (0x006D05A0, 0x34 * 6), (0x003FAF90, 2), (0x003FAD8C, 4), (0x00575DD0, 0x80), (0x003A5CE0, 15 * 0x78))
FORMS = {b"Projected Free: %d KB\n", b"x:%d y:%d  Build: %s,  %s\n", b" Prog: %d  Heap %d KB  Free: %d KB", b"Sound RAM Free: %d KB\n"}
MENU, OPEN_SOUND, CLOSE_SOUND, CARDS, CHEATS, QUEUE = 0x003F6EFC, 0x003FA1D4, 0x003FA1D8, 0x006D05A0, 0x004C0120, 0x004C0124
MEMORY_END, HEAP, PROGRAM, BUFFER = 0x003FBF50, 0x005CE6F0, 0x00717874, 0x00716474
SOUND_BLOCKS, SOUND_COUNT, PLAYERS, PLAYER_SIZE = 0x00697D38, 0x003F7FA4, 0x006C2D60, 0xB8
START, SELECT, L1 = 0x800, 0x100, 4
AREA = 0x01DA0000  # pacote do menu e os dois sons
SEQUENCES = (0x003C9C80, 0x003C9D00)
SEEDS = 97
# Os casos: os códigos (0 a 15), a pausa aberta (16 a 39), a segunda tela, o jogo andando (42 a 67) e o fim da tarefa.
FIRST_PAUSE, SCREEN, PLAYING, ENDING, DYING = 16, 40, 42, 68, 60
SCENES = (28, 59, 64, 65, 91)  # uma cena começa no mesmo passo, antes da tarefa: já numa cena, ela nem roda
HEALING = {80: 9, 81: 9, 82: 9, 83: 9}  # o código que enche a vida, com um jogador sem ator ou sem vida
# Um caso por condição que os de cima não separam: (caso de partida, botões, [(endereço, formato, valor)]).
SINGLE = {
    84: (18, (START, 0), [(0x003F798C, "b", 1)]),  # carregando, a pausa não fecha
    85: (18, (START, 0), [(0x003FA198, "i", 1)]),  # nem com uma pergunta aberta
    86: (18, (START, 0), [(0x003FA174, "i", 1)]),  # nem por quem não abriu
    88: (40, (0, 0), [(0x003F7E90, "b", 1), (0x003F786C, "i", 1)]),  # a segunda tela acaba
    87: (42, (START, 0), [(0x003FAD58, "i", 1)]),
    89: (51, (0, START), [(0x003FABF0, "i", 1)]),  # o segundo jogador toma o lugar do parceiro
    90: (42, (SELECT, 0), [(0x003FABF4, "i", 1), (0x01000050, "Q", 0x900000)]),  # sem vida, a segunda tela não abre
    91: (42, (SELECT, 0), [(0x003FABF4, "i", 1)]),
    92: (69, (0, 0), [(0x003F6ECC, "i", 1)]),
    93: (11, (0x1000, 0), []),  # sem o L1, o botão não entra na sequência
    94: (18, (0, 0), [(CARDS + 0x34 * 5 + 0x14, "b", 1)]),
    95: (71, (0, 0), [(0x003F7E04, "i", 0x2000)]),
    96: (68, (0, 0), [(0x00575268, "b", 0)]),
}
CODE = tuple((start, start + 4 * count) for start, count in (
    (0x0015EC98, 449), (0x001113A8, 44), (0x00111370, 13), (0x00111458, 95), (0x001115D8, 69), (0x0019A390, 16), (0x001651B0, 34),
    (0x001A2EB8, 18), (0x00189F80, 9), (0x001CCD58, 26), (0x001A5FB0, 18), (0x00111750, 4), (0x00111780, 4), (0x00110DA8, 23),
    (0x00110E08, 76), (0x001C02C8, 27), (0x001C0338, 17), (0x003300F0, 57), (0x003301D8, 84), (0x0015F4D0, 16), (0x00119268, 95),
    (0x001197E0, 16), (0x001ACF48, 21), (0x001111E0, 32), (0x00110C68, 8), (0x00110C88, 42), (0x00110D30, 14), (0x00110D68, 8),
    (0x00110D88, 8), (0x0019BF68, 2), (0x001110E8, 62)))
UNREACHABLE = (
    (0x003301F0, 0x0033025C),  # fechar a pausa com uma pergunta aberta: a tarefa espera ela acabar
    (0x0015F4FC, 0x0015F500),  # fechar trocando o modo da câmera: a tarefa passa -1
    (0x0015F0DC, 0x0015F0E0),  # FUN_00181650 responde sempre 1
    (0x001C0374, 0x001C037C),  # roupa 0, que ninguém pede
    (0x00111184, 0x00111188),  # nenhum impulso: o código dá seis
    (0x001111C8, 0x001111CC),  # o fim da conta quando todos cabem: o único caso do código enche a lista
    # Desligar um código: a tarefa só liga.
    (0x00110C7C, 0x00110C88), (0x00110D10, 0x00110D20), (0x00110D5C, 0x00110D68), (0x00110D7C, 0x00110D88), (0x00110D9C, 0x00110DA8),
)


def buttons(number):
    """O que cada controle aperta no caso: (primeiro, segundo)."""
    if number in SINGLE:
        return SINGLE[number][1]
    number = HEALING.get(number, number)
    if number < 11:
        return ("last", number), 0
    if number < FIRST_PAUSE:
        return {11: (0x1000, 0x8000), 12: (L1, 0), 13: (0x2000, 0), 14: (0x3000, 0), 15: (0, 0x1000)}[number]
    if number < SCREEN:
        return (START, 0) if number % 3 != 2 else (0, START) if number % 2 else (0, 2 if number == 26 else 0)
    if number < PLAYING:
        return START, SELECT
    if number < ENDING:
        if number - PLAYING in (13, 17):
            return START, START
        return ((START, 0), (SELECT, 0), (0, START), (0, SELECT), (START, START), (SELECT, SELECT))[number % 6]
    return 0, 0


def held(number):
    """Segurado, apertado e solto antes do quadro. O L1 fica segurado para o código continuar."""
    number = HEALING.get(number, number) if number != 93 else 12
    return [L1 if number < FIRST_PAUSE and number != 12 else 0, 0, 0]


def sequence(number, elf_like):
    if number < 8:
        return struct.unpack_from("<4i", elf_like, SEQUENCES[0] + 16 * number)
    return struct.unpack_from("<8i", elf_like, SEQUENCES[1] + 32 * (number - 8))


def controls(data, number):
    out = []
    for (_, buffer), pressed in zip(data, buttons(number)):
        if isinstance(pressed, tuple):
            pressed = sequence(pressed[1], ee_interp.load_elf())[-1]
        pressed |= held(number)[0]
        out.append((1, bytes([0, 0x79, ~(pressed >> 8) & 0xFF, ~pressed & 0xFF, 128, 128, 128, 128, *buffer[8:]])))
    return out


def put_random_misc(ram, rng):
    """O estado da tarefa quando ela roda junto com as outras."""
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    names = [word(ram, OPEN_SOUND), word(ram, CLOSE_SOUND)]
    put(AREA, "2H6I", 2, 0, names[0], AREA + 0x40, 0, names[1], AREA + 0x80, 0)
    for i in range(2):
        ram[AREA + 0x40 * (i + 1) + 0x3C] = rng.choice((0, 3, 101))
    put(MENU, "I", AREA)
    for at, size in BLOCKS:
        if size == 4:
            put(at, "i", rng.choice((0, 0, 1)))
    put(0x003FA158, "i", rng.randrange(1, 1 << 20))
    put(0x003FA9B0, "f", rng.choice((0.0, .5)))
    put(0x003FAC6A, "2b", rng.choice((0, 1)), rng.choice((0, 0, 1, 2, 5)))
    put(0x003FA1A0, "b", rng.choice((0, 1)))
    put(0x003F85F4, "i", 0)
    for i in range(6):
        ram[CARDS + 0x34 * i:CARDS + 0x34 * (i + 1)] = bytes(0x34)
    ram[0x00575258:0x00575278] = bytes(32)
    ram[0x003A5450:0x003A5480] = bytes(48)
    ram[CHEATS + 1:CHEATS + 0x24] = bytes(0x23)
    put(MEMORY_END, "I", rng.choice((0x02000000, 0x07EFFC00)))
    put(HEAP, "i", rng.randrange(1 << 23))
    count = rng.choice((0, 3, 200))
    put(SOUND_COUNT, "i", count)
    for i in range(count):
        put(SOUND_BLOCKS + 20 * i + 12, "i", rng.randrange(1, 9000 if count > 100 and rng.random() < .5 else 20000))
    for at in (0x003F75B8,):
        put(at, "i", rng.choice((0, 0, 0, 1, 2)))


def settle(ram, rng, number, addresses, camera_at):
    """Os casos só desta tarefa: tudo o que ela lê, com um ramo por caso."""
    if number in SINGLE:
        base, _, changes = SINGLE[number]
        settle(ram, rng, base, addresses, camera_at)
        struct.pack_into("<I", ram, 0x005ECAC0, held(number)[0])
        for at, form, v in changes:
            struct.pack_into("<" + form, ram, at, v)
        return
    put = lambda a, form, *values: struct.pack_into("<" + form, ram, a, *values)
    byte = lambda a, v: put(a, "b", v)
    for at in (0x003F75B8, 0x003FAC4C, 0x003FAC48, 0x003FA198, 0x003FA20C, 0x003FA210, 0x003FA1B0, 0x003FA1A8, 0x003F6DF8, 0x003FB000,
               0x003F72B4, 0x003FAD58, 0x003F6ECC, 0x003F75AC, 0x003F85F4, 0x003F6ED0, 0x003FA174, 0x003FAB24, 0x003F6E08, 0x003F7878, 0x003FAF8C, 0x003F786C):
        put(at, "i", 0)
    for at in (0x003F798C, 0x003F7D52, 0x003FAC6B, 0x003F7E90, 0x003F78BF):
        byte(at, 0)
    put(0x003F85F8, "i", 2)
    put(0x003FABC8, "i", 0)
    put(0x003FABF0, "i", 2)
    put(0x003F736C, "i", 5)
    put(camera_at + 0x34, "i", 1)
    put(0x003FAF90, "2b", 0, 1)
    put(0x003FB1C8, "2b", 0, 1)
    put(0x003F7E0C, "i", 0)
    put(0x003F9EB0, "2b", 1, 1)  # sem multitap
    for i in range(2):  # o que já estava apertado
        put(0x005ECAC0 + 8 * i, "Ii", held(number)[0], 0)
    for i in range(2):
        at = PLAYERS + PLAYER_SIZE * i
        put(at + 0x70, "I", 0)
        put(addresses[i] + 0x50, "Q", 0x100000)
        put(at + 0xC, "2f", 10.0, 90.0)
        put(at + 0x44, "2f", 5.0, 80.0)
        put(at + 0x6C, "I", addresses[i])
    # O que a tarefa zera ou guarda começa com outro valor.
    put(0x003F8050, "i", 7)
    put(0x003F8054, "2b", 7, 7)
    byte(0x003FA1A0, 7)
    ram[0x003A5460:0x003A5464] = ram[0x003FA9B8:0x003FA9BC] = b"abc\0"
    byte(CHEATS, 0)
    healing, number = number, HEALING.get(number, number)
    if healing != number:
        who = PLAYERS + PLAYER_SIZE * (healing % 2) + 0x6C
        if healing < 82:
            put(who, "I", 0)
        else:
            put(addresses[healing % 2] + 0x50, "Q", 0x900000)
    if number < SCREEN:
        put(0x003FAC4C, "i", 1)
        put(0x003F786C, "i", 1)
        byte(0x003F7E90, 1)
    if number < FIRST_PAUSE:
        done = sequence(number, ram)[:-1] if number < 11 else ((0x1000,) * 7 if number in (11, 14) else (0x8000, 0x1000, 0x8000))
        byte(CHEATS + 1, len(done))
        put(QUEUE, f"{len(done)}i", *done)
        if number == 2:  # uma das roupas já é do jogador
            ram[0x003A5CE0 + 1] = 0xFF
        if number == 5:  # os impulsos: sobram dois lugares para itens novos
            put(0x003FAD8C, "i", 30)
        if number == 15:
            put(PLAYERS + 0x6C, "I", 0)
    elif number < SCREEN:
        n = number - FIRST_PAUSE
        put(0x003FA174, "i", int(number % 3 == 2))
        if n in (0, 2, 3, 6):  # fechar
            put(0x003FA210, "i", int(n == 0))
            put(0x003FA1B0, "i", int(n in (0, 3)))
            put(0x003FA1A8, "i", int(n == 6))
        if n == 4:
            put(0x003FA198, "i", 1)
        if n == 7:
            byte(0x003F798C, 1)
        if n == 5:
            put(0x003FA20C, "i", 1)
        if n == 9:
            put(0x003F6DF8, "i", 1)
            put(0x003FB000, "i", 1)
        if n >= 8:  # a tela de depuração
            if n % 2:
                put(0x003FB000, "i", 1)
            else:
                byte(CARDS + 0x34 * (n % 6) + 0x14, 1)
            put(0x003FABC8, "i", {13: -1, 14: 2}.get(n, n % 2))
            if n == 15:
                put(PLAYERS + PLAYER_SIZE + 0x6C, "I", 0)
            position = [rng.uniform(1, 3000) * (-1) ** (n // 4 + k) for k in range(2)]
            for at in addresses[:2]:
                put(at + 0x38, "2f", *position)
            if n % 3 == 1:  # a memória do som estoura
                put(SOUND_COUNT, "i", 200)
                put(SOUND_BLOCKS + 12, "i", 0x200000)
            put(MEMORY_END, "I", 0x07EFFC00 if n % 4 == 2 else 0x02000000)
            put(HEAP, "i", 0x02000000 if n % 5 == 0 else 0x500000)
    elif number < PLAYING:
        put(0x003FAC48, "i", 1)
    elif number < ENDING:
        n = number - PLAYING
        put(0x003FABF4, "i", n // 2 % 3)
        if n >= 6:
            put(0x003FABF0, "i", (1, 1, 2, 0)[n % 4] if n != 7 else 2)
        if n in (7, 8, 9, 10, 11, 12):  # um dos dois é o parceiro do computador
            put(PLAYERS + PLAYER_SIZE * (n % 2) + 0x70, "I", effects.word(ram, 0x003F6EFC) and put_partner(ram))
        for blocked, (at, kind, v) in {13: (0x003F72B4, "i", 1), 14: (0x003F6ED0, "i", 1), 15: (0x003FAD58, "i", 1), 16: (0x003F75B8, "i", 3),
                                       19: (camera_at + 0x34, "i", 4), 20: (0x003FAB24, "i", 1), 21: (0x003F6E08, "i", 1),
                                       24: (0x003FA1A4, "i", 0), 4: (camera_at + 0x34, "i", 5),
                                       5: (camera_at + 0x34, "i", 6)}.items():
            if n == blocked:
                put(at, kind, v)
        if n != 24:
            put(0x003FA1A4, "i", 1)
        put(0x003FA1A8, "i", n // 2 % 2)
        if n in (1, 25):  # sem ator, ou sem vida
            if n == 1:
                put(PLAYERS + 0x6C, "I", 0)
            put(addresses[0] + 0x50, "Q", 0x900000)
    else:
        n = number - ENDING
        put(0x003FAD58, "i", 1)
        films = (b"cs00", b"cs40", b"cs25", b"attract", b"cs18", b"cs30twst", b"cs19")
        if n < 9:
            put(0x00575258, "16s", films[n % 7])
            put(0x00575268, "16s", b"legenda" if n % 2 else b"")
            put(0x00575A18 + 9, "10s", {1: b"e11l5", 2: b"e11l5", 3: b"attract"}.get(n, b"gotham"))
            if n == 7:
                put(0x003F6ECC, "i", 1)
            if n == 8:
                put(0x003F736C, "i", -9)
        byte(0x003FAC6B, n % 4)
        put(0x003F75AC, "i", int(n % 3 == 0))
        if n in (5, 9, 10, 11):  # os prêmios pendentes
            put(0x003F85F4, "i", 1)
            byte(CHEATS, {5: 0, 9: 8, 10: 0x20, 11: 0x28}[n])


def sync(case, ram, addresses):
    """Leva ao caso o que `settle` mudou nos objetos."""
    for one, at in zip(case.objects, addresses):
        one[:3] = struct.unpack_from("<3I", ram, at + 0x38)
        one[3] = struct.unpack_from("<Q", ram, at + 0x50)[0]


def put_partner(ram):
    """Um parceiro como os de port_hud_draw."""
    from port_hud_draw import TABLE
    struct.pack_into("<2I", ram, AREA + 0x100, TABLE + 0x200, 1)
    return AREA + 0x100


def missing(elf, code):
    """As instruções da tarefa que não rodaram, fora as que não rodam nunca e os `nop` de alinhamento."""
    return [f"0x{at:08X}" for start, end in CODE for at in range(start, end, 4)
            if at not in code and word(elf, at) and not any(a <= at < b for a, b in UNREACHABLE)]


class MiscSync:
    def __init__(self, ram, watched=False, screen=0):
        """`screen`: o que a segunda tela responde. `watched`: anota em `code` o que rodou."""
        self.ram, self.watched, self.screen, self.code = ram, watched, screen, set()
        table = word(ram, MENU)
        entries = [struct.unpack_from("<2I", ram, table + 4 + 12 * i) for i in range(value(ram, table, "H"))]
        entries = {text_at(ram, name): data for name, data in entries}
        self.sounds = [entries[text_at(ram, word(ram, at))] for at in (OPEN_SOUND, CLOSE_SOUND)]

    def text(self):
        """Como read_misc_sync."""
        ram = self.ram
        out = [bytes(ram[at:at + size]).hex() for at, size in BLOCKS]
        out += [v for at in self.sounds for v in (at, ram[at + 0x3C])]
        end = word(ram, MEMORY_END)
        free = end - BUFFER - 0x40000 - 0x1400
        out += [self.screen, PROGRAM, free, free + (ee_interp.signed(0xFA100400, 32) if end == 0x07EFFC00 else 0), value(ram, HEAP, "i")]
        count = value(ram, SOUND_COUNT, "i")
        out += [count, *(value(ram, SOUND_BLOCKS + 20 * i + 12, "i") for i in range(count))]
        return " ".join(map(str, out))

    def hook(self, machine, note):
        hooks, signed = machine.hooks, lambda v: ee_interp.signed(v, 32)

        def fake(address, name, count=0, skip=0):
            def run(*arguments):
                note(name + ",".join(str(signed(v)) for v in arguments[skip:skip + count]))
            hooks[address] = run

        def open_flash(which, a, b, *_):
            note(f"flash-abre{signed(which)}")
            note(f"com{signed(a)},{signed(b)}")

        def screen(*_):
            note("tela")
            return self.screen

        hooks[0x0032F710], hooks[0x001A6068] = open_flash, screen
        for address, name, *rest in ((0x0032F6C0, "flash-para", 1), (0x0032FB00, "flash-fecha", 1), (0x0019A260, "salva", 1),
                                     (0x0019BA58, "recarrega"), (0x00165D68, "ao-menu"), (0x00149230, "troca-heroi"),
                                     (0x001A5210, "silencio"), (0x0017C618, "junta-memoria")):
            fake(address, name, *rest)
        for i in range(2):  # o método que destrói o parceiro
            partner = word(self.ram, PLAYERS + PLAYER_SIZE * i + 0x70)
            if partner:
                table = word(self.ram, partner)
                if not word(self.ram, table + 0x1C):
                    struct.pack_into("<2I", self.ram, table + 0x18, 0, AREA + 0x200)
                delta = value(self.ram, table + 0x18, "h")
                hooks[word(self.ram, table + 0x1C)] = lambda this, *_: note(f"sai{signed(this - delta)}")
        if self.watched:
            effects.watch(machine, CODE, self.code)

    def state(self):
        """Como print_misc_sync."""
        return " ".join(["diversos", *(bytes(self.ram[at:at + size]).hex() for at, size in BLOCKS)])
