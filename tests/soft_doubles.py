"""As contas em double do console são funções da libgcc. Aqui o Python faz as mesmas contas (as duas arredondam para o mais
próximo) para o interpretador andar mais rápido; `test_doubles` de test_port_flash confere as duas."""
import random
import struct

import ee_interp

CELL, STUB = 0x01FC4D00, 0x01FC4D20  # livres nos savestates: o resultado e o retorno
ADD, SUBTRACT, MULTIPLY, DIVIDE, COMPARE = 0x00344F40, 0x00344F98, 0x00345000, 0x003452A8, 0x00345528


def value_of(bits):
    return struct.unpack("<d", struct.pack("<Q", bits & (1 << 64) - 1))[0]


def install(machine):
    """Um hook só devolve 32 bits: ele guarda o double na memória e volta por um trecho que o lê para $v0."""
    struct.pack_into("<6I", machine.ram, STUB, 0x3C080000 | CELL >> 16, 0xDD020000 | CELL & 0xFFFF, 0xDD1F0000 | CELL + 8 & 0xFFFF,
                     0, 0x03E00008, 0)

    def operation(run):
        def hook(*_):
            registers = machine.registers
            struct.pack_into("<dQ", machine.ram, CELL, run(value_of(registers[4]), value_of(registers[5])), registers[31] & 0xFFFFFFFF)
            registers[31] = STUB
        return hook

    def compare(*_):
        a, b = value_of(machine.registers[4]), value_of(machine.registers[5])
        return (a > b) - (a < b)

    for address, run in ((ADD, lambda a, b: a + b), (SUBTRACT, lambda a, b: a - b), (MULTIPLY, lambda a, b: a * b),
                         (DIVIDE, lambda a, b: a / b if b else float("nan"))):
        machine.hooks[address] = operation(run)
    machine.hooks[COMPARE] = compare


def differences(elf, count):
    """As contas sorteadas em que o Python e o jogo não dão os mesmos bits."""
    slow, fast = ee_interp.Machine(bytearray(elf)), ee_interp.Machine(bytearray(elf))
    install(fast)
    rng, wrong = random.Random(1), []
    some = lambda: rng.choice((rng.uniform(-1000, 1000), float(rng.randrange(-20, 20)), rng.uniform(-1, 1) * 2.0 ** rng.randrange(-60, 60), 0.0))
    for _ in range(count):
        a = some()
        b = rng.choice((some(), a, -a, a * (1 + 2.0 ** -52)))
        bits = [int.from_bytes(struct.pack("<d", value), "little") for value in (a, b)]
        for address in (ADD, SUBTRACT, MULTIPLY, DIVIDE, COMPARE):
            if address == DIVIDE and not b:
                continue
            results = [machine.call(address, *bits, gp=0x003FECF0, wide=True) for machine in (slow, fast)]
            results = [(r > 0) - (r < 0) for r in results] if address == COMPARE else [machine.v0 & (1 << 64) - 1 for machine in (slow, fast)]
            if results[0] != results[1]:
                wrong.append((hex(address), a, b, *map(hex, results)))
    return wrong
