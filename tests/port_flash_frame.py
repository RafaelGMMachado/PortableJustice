"""A troca de quadro de um filme Flash (FUN_00332418), chamada direto, para test_port_flash."""
import bisect
import random
import struct

import ee_interp
import port_flash_commands
import port_flash_draw
from port_flash_movies import (LIBRARY, LIBRARY_SIZE, NAME, NEW_MEMORY, NEW_MEMORY_SIZE, SENTENCE, SPRINTF, TEXT_TABLE, Blocks, Movies, half, library_memory,
                               string, word)

GP, RUN_FRAME, MOVIE = 0x003FECF0, 0x00332418, 0x003FA164
STOPPED, TEXTS, SEED, FRAMES, PROPERTY, PLAYED = 0x003FA1AC, 0x003FA220, 0x003F7278, 0x003F72E0, 0x006D54D0, 0x003FBF54
RELEASE = 0x0032A900  # soltar um filme
SPRITES = 0x003FA21C  # quantos sprites os quadros criaram
TABLE, TABLE_CLASS = 0x01FC4F90, 0x01FC4A00
CLOCK, STACK_ROOM, STEPS = 0x0031C7C0, 0x10000, 2000000
# O que muda fora dos blocos: as globais da linha "quadro", a propriedade em texto, as respostas falsas do jogo e o estado
# da biblioteca de texto. E o que vem antes dos controles, onde o VIBRATE_CONTROLLER escreve sem jogador (-1); o port não escreve.
GLOBALS = ((TEXTS, 4), (STOPPED, 4), (0x005ECA40, 4), (SEED, 4), (PROPERTY, 0x80), (0x01FC4800, 0x800), (LIBRARY, LIBRARY_SIZE), (0x006E9A00, 0x400), (0x003B0450, 4))


class Endless(Exception):
    """Um script que não acaba. Acontece quando o jogo não responde a um comando: o filme pede então o quadro 0 menos 1, e o
    contador de 16 bits da FUN_00332028 nunca passa de 65535."""


def release_opened(machine):
    """Soltar só o filme que o próprio jogo criou (o que ele não conseguiu abrir); um montado à mão desfaz a chamada."""
    def release(song, flags, *_):
        if song < NEW_MEMORY:
            raise Endless
        stack = machine.registers[29] & 0xFFFFFFFF
        del machine.hooks[RELEASE]
        try:
            return machine.call(RELEASE, song, flags, gp=GP, stack=stack)
        finally:
            machine.hooks[RELEASE] = release
    machine.hooks[RELEASE] = release


class FrameRun(Movies):
    geometry, limit, known = False, STEPS, GLOBALS
    stays_stopped = False  # se o pedido de sair da tela passa para a próxima chamada
    whole = True  # filmes que o jogo abriu; um montado à mão não tem tudo o que soltar percorre

    def __init__(self, ram):
        super().__init__(ram, Blocks(ram))
        struct.pack_into("<I", ram, TEXT_TABLE, TABLE)
        struct.pack_into("<I", ram, TABLE, TABLE_CLASS)
        struct.pack_into("<2I", ram, TABLE_CLASS + 8, 0, NAME)
        struct.pack_into("<2I", ram, TABLE_CLASS + 0x18, 0, SENTENCE)
        struct.pack_into("<I", ram, PLAYED, 0)
        ram[PROPERTY:PROPERTY + 0x80] = bytes(0x80)
        self.add(SPRITES, 4)
        self.movies(word(ram, MOVIE))
        port_flash_commands.add_state(self, alone=True)
        port_flash_commands.add_heroes(self)
        self.sprites = sorted(at for at, (size, *_) in self.draw.blocks.items() if at in self.seen and size == 0xC8)

    def text(self):
        """O começo do que run_movie_frames lê (port/game/flash_frame.cpp), antes de rodar o original; faltam as chamadas."""
        ram, out = self.ram, []
        signed = lambda at: ee_interp.signed(word(ram, at), 32)
        out += [signed(STOPPED), signed(TEXTS), signed(SEED), signed(FRAMES), word(ram, MOVIE), len(self.draw.merged())]
        for at, size, pointers, compared in self.draw.merged():
            out += [at, size, int(compared), bytes(ram[at:at + size]).hex(), len(pointers), *pointers]
        return " ".join(map(str, out))

    @staticmethod
    def calls_text(calls):
        """Cada chamada: sprite, quadro, com script e, se houver, a lista do que mudar antes (endereço, tamanho, valor)."""
        out = ["", len(calls)]
        for sprite, frame, run, *pokes in calls:
            pokes = pokes[0] if pokes else ()
            out += [sprite, frame, run, len(pokes), *(v for poke in pokes for v in poke)]
        return " ".join(map(str, out))

    def start(self, machine, call):
        return machine.call(RUN_FRAME, *call[:3], gp=GP)

    @staticmethod
    def pokes(call):
        return call[3:]

    def run(self, calls, code=None):
        """As linhas que o port tem que dar, três por chamada, e as chamadas que valem: as que não acabam são desfeitas.
        `code`: recebe o endereço das instruções que rodaram."""
        machine, events = ee_interp.Machine(self.ram), []
        fetch, steps, code = machine.word, 0, set() if code is None else code

        def counted(address):
            nonlocal steps
            steps += 1
            if steps > self.limit:
                raise Endless
            code.add(address)
            return fetch(address)

        machine.word = counted
        self.hook_movies(machine, events.append)
        self.hook_loading(machine, events.append)
        port_flash_commands.hook_actions(machine, events.append)
        machine.hooks[CLOCK] = lambda *_: 0
        if not self.whole:
            release_opened(machine)
        lines, valid, ram, known = [], [], self.ram, len(self.draw.merged())
        starts = [block[0] for block in self.draw.merged()]
        before = bytes(ram)
        stopped = word(ram, STOPPED)
        signed = lambda at: ee_interp.signed(word(ram, at), 32)
        for call in calls:
            pokes = self.pokes(call)
            events.clear()
            for at, size, value in pokes[0] if pokes else ():
                size = min(size, 4)
                ram[at:at + size] = (value & (1 << 8 * size) - 1).to_bytes(size, "little")
            steps, memory = 0, self.new_memory
            try:
                result = self.start(machine, call)
            except Endless:
                ram[:] = before
                self.new_memory = memory
                del self.draw.merged()[known:]
                continue
            valid.append(call)
            shown = bytes(ram[PROPERTY:ram.index(0, PROPERTY)]).decode("latin-1")
            lines.append(f"quadro {result} {signed(STOPPED)} {signed(TEXTS)} {word(ram, SEED)} {shown}")
            lines.append(" ".join(["eventos", *events]))
            after, changed = bytes(ram), {}
            for page in range(0, len(ram), 0x4000):
                if before[page:page + 0x4000] == after[page:page + 0x4000]:
                    continue
                for line in range(page, page + 0x4000, 0x40):
                    if before[line:line + 0x40] != after[line:line + 0x40]:
                        for at in range(line, line + 0x40, 4):
                            if before[at:at + 4] != after[at:at + 4]:
                                changed.update((byte, 0) for byte in range(at, at + 4) if before[byte] != after[byte])
            before = after
            blocks = self.draw.merged()
            starts += [block[0] for block in blocks[known:]]
            known, found = len(blocks), []
            for at in changed:  # em palavras contadas do começo de cada bloco, como print_console_changes
                block = bisect.bisect_right(starts, at) - 1
                start, size = blocks[block][:2]
                if block >= 0 and at < start + size:
                    at -= (at - start) % 4
                    value = f"{at:x}={int.from_bytes(after[at:min(at + 4, start + size)], 'little'):x}"
                    if not found or found[-1] != value:
                        found.append(value)
                else:
                    known_place = any(a <= at < a + size for a, size in self.known) or \
                        ee_interp.STACK - STACK_ROOM <= at < ee_interp.STACK
                    assert known_place, f"o original escreveu fora do que o teste conhece: 0x{at:X}"
            lines.append(" ".join(["mudou", *found]))
            if not self.stays_stopped:
                struct.pack_into("<I", ram, STOPPED, stopped)
        return lines, valid


# atoi, atoff e sprintf da biblioteca do console, que no port são nativas.
ATOI, ATOFF, BUFFER = 0x00376CC0, 0x00376CA0, 0x01FC4000


def text_numbers(elf, count):
    """O texto do comando "textos" e o que o original dá: cada texto lido como inteiro e como float, e um número escrito."""
    rng, machine = random.Random(12), ee_interp.Machine(bytearray(elf))
    machine.ram.extend(bytes(NEW_MEMORY_SIZE))
    library_memory(machine)
    fixed = ["", "-", "+", ".", "-.", "1e", "1e+", "0x10", "inf", "nan", "  12abc", "\t-7.5", "2147483647", "2147483648", "-2147483649",
             "99999999999", "9223372036854775807", "9223372036854775808", "-99999999999999999999", "-0", ".5", "5.", "16777217", "16777219", "0.1", "1e10", "1E-7", "+3", "- 3", "1.000000", "3.4e38"]
    ties = [0.0078125, 0.0234375, 1000000.5, 1000001.5, 2.5e-7, 0.5, 100000.5, 1234565.0, -0.0078125, 0.0, 16777216.0, 1000000.0, 0.0001, 0.00010001]
    out, want = [count], []
    for i in range(count):
        digits = "".join(rng.choice("0123456789") for _ in range(rng.randrange(1, 12)))
        text = fixed[i] if i < len(fixed) else rng.choice(("", "", "-", " ")) + digits + rng.choice(
            ("", "", ".", "." + digits[::-1], "." + digits[:3] + "e-5", "e3", "abc", ".000000"))
        number = ties[i] if i < len(ties) else rng.choice((rng.uniform(-1, 1), rng.uniform(-500, 500), rng.uniform(-1e7, 1e7),
                                                           float(rng.randrange(1000)), rng.randrange(1000) / 64, rng.uniform(1, 10) * 10.0 ** rng.randrange(-12, 30),
                                                           10.0 ** rng.randrange(-8, 9) * (1 - 1e-7)))
        single = struct.pack("<f", number)
        machine.ram[BUFFER:BUFFER + len(text) + 1] = text.encode() + b"\0"
        integer = ee_interp.signed(machine.call(ATOI, BUFFER, gp=GP) or 0, 32)
        machine.call(ATOFF, BUFFER, gp=GP)
        real, written = machine.f0, []
        wide = struct.unpack("<q", struct.pack("<d", struct.unpack("<f", single)[0]))[0]
        for form in (b"%g\0", b"%f\0"):
            machine.ram[BUFFER:BUFFER + 3] = form
            machine.call(SPRINTF, BUFFER + 0x100, BUFFER, wide, gp=GP, wide=True)
            written.append(string(machine.ram, BUFFER + 0x100).decode())
        out += [len(text), *([text.encode().hex()] if text else []), struct.unpack("<i", single)[0]]
        want.append(f"{integer} {real} {' '.join(written)}")
    return " ".join(map(str, out)), want


FUNCTIONS = """00332418 00334b58 00331b40 00331da0 00331c70 00328630 00328880 00328910 00332028 00333438 00333550 00333668 00333780
00333c48 00333918 00333a78 00333b60 003339d8 00333350 00334050 00334110 00334370 003343e0 003338a8 00333ed8 00334858 003323c8 003323f0
00335250 00333e58 00333da8 003341f0 00334180 003342c0 00334508 003344a8 00334270 00332348 0032f128 00334590 00332088 00333310 00334898
00333330 00334a18 003321a0 0033d9d8 0033dad0 0033f840 0033f7b0 003332f0 00333fb0 00332e40 00332c18 00335578 0031c6a0 0032f228
00331ad0 00335370 00327ac8 0032ee78 00340050 0033ff40 00331e50 0033b0d0 00328930 0033fee0 0033fe38 0033e188 001a74d8 001a7560 001486b0
00148708"""
CODE = port_flash_draw.ranges(FUNCTIONS)
# O que esta tarefa não alcança: (início, fim).
UNREACHABLE = (
    (0x00331D5C, 0x00331D7C), (0x003325F4, 0x003325F8), (0x0033FE68, 0x0033FE7C), (0x00340000, 0x00340004), (0x0032868C, 0x00328690),  # sem memória
    # Os registros de textos do jogo, criados na partida.
    (0x001A74FC, 0x001A7500), (0x0033E3F4, 0x0033E404), (0x0033E474, 0x0033E484), (0x0033E598, 0x0033E5A8), (0x0033E618, 0x0033E628), (0x0033E670, 0x0033E680),
    # Ponteiro nulo: um valor tirado da pilha nunca é, porque a pilha vazia dá uma string vazia.
    (0x00331E70, 0x00331E7C), (0x00334000, 0x00334030), (0x00334218, 0x0033421C), (0x00334954, 0x00334958), (0x0032898C, 0x00328990), (0x0033E1D4, 0x0033E1D8),
    (0x00334710, 0x00334714),  # ponteiro que acabou de andar 3 letras
    (0x003323AC, 0x003323B0),  # os scripts só chamam a FUN_00332348 para continuar tocando
    (0x00334338, 0x0033433C),  # sorteio de 0 números: a divisão por zero para o console
    (0x0033E708, 0x0033E70C),  # a mesma condição já foi vista logo antes
)


def missing(elf, code):
    """As instruções da troca de quadro que não rodaram, fora os `nop` de alinhamento."""
    return port_flash_draw.missing(elf, code, CODE, UNREACHABLE)
