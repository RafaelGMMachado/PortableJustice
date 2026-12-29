"""A triangulação das formas de um filme (FUN_00344540, biblioteca de Narkhede e Manocha): polígonos sorteados e o resultado
do original. No port ela é nativa (port/game/triangulate.cpp)."""
import math
import random
import struct

import ee_interp
import soft_doubles

FUNCTION, CODE, GP = 0x00344540, (0x00340258, 0x003446C0), 0x003FECF0
FOUND = 0x00400000 - 16216  # quantos triângulos
COUNTS, POINTS, TRIANGLES = 0x01FC4E00, 0x01FC5000, 0x01FC6000
SET_MEMORY, MESSAGE = 0x00374BEC, 0x00375A30
STEPS = 3_000_000  # um polígono sem fim no original
KINDS = 7
# O que nenhum polígono alcança, e por quê.
UNREACHABLE = (
    (0x00340270, 0x00340284), (0x003402B8, 0x003402CC),  # nós ou trapézios demais: o jogo para em 127 cantos
    (0x00340F28, 0x00340F2C), (0x0034107C, 0x003410A0),  # nó sem tipo
    (0x0034186C, 0x0034187C),                            # trapézio sem vizinho de baixo
    (0x003419CC, 0x003419D8), (0x00341E54, 0x0034229C),  # só o segundo vizinho de baixo: o primeiro é sempre o preenchido
    # Daqui para baixo, o que cerca de 700 polígonos sorteados nunca pediram; não há prova de que seja impossível.
    # diferença de altura negativa: as pontas comparadas já vêm em ordem
    (0x003404E4, 0x003404F8), (0x00341C24, 0x00341C30), (0x00341C8C, 0x00341C98), (0x003425FC, 0x00342608), (0x00342660, 0x0034266C),
    # árvore de trapézios incompleta: vizinho ou lado ausente onde os outros existem
    (0x0034116C, 0x00341174), (0x00341274, 0x00341278), (0x00341280, 0x00341288), (0x0034157C, 0x00341580), (0x003417C0, 0x003417C4), (0x003419F8, 0x003419FC),
    (0x00341B34, 0x00341B38), (0x00341BAC, 0x00341BB0), (0x00341D14, 0x00341D18), (0x00341DB0, 0x00341DB4), (0x00341E38, 0x00341E3C), (0x003424CC, 0x003424D0),
    (0x0034250C, 0x00342510), (0x00342584, 0x00342588), (0x00342B38, 0x00342B3C), (0x00342D2C, 0x00342D30), (0x00343590, 0x00343594), (0x0034359C, 0x003435A0),
    (0x00343670, 0x00343674), (0x00343734, 0x00343738), (0x00343748, 0x0034374C), (0x00343A20, 0x00343A30),
    # pedaço que termina no próprio canto em que começou
    (0x00344244, 0x00344258),
)
SEEDS = (452, 16, 122, 46, 171, 193, 37, *range(200, 240))  # os primeiros passam por tudo o que se alcança


def star(rng, count, x, y, size, whole, clockwise):
    turn, points = rng.random(), []
    for i in range(count):
        angle, far = 2 * math.pi * (i + turn + rng.random() * .8) / count, size * rng.uniform(.15, 1)
        points.append((x + far * math.cos(angle), y + far * math.sin(angle)))
    if whole:
        points = [(round(a), round(b)) for a, b in points]
    return points[::-1] if clockwise else points


def comb(rng, count):
    """Dentes para cima e para baixo."""
    count = max(count // 2, 2)
    tooth = lambda sign: [(10 * i + 3 * rng.random(), sign * rng.choice((5, 20, rng.uniform(5, 30)))) for i in range(count)]
    return tooth(1)[::-1] + tooth(-1)


def steps(rng, slanted, turned):
    """Degraus numa grade pequena, com cantos na mesma altura, e buracos retos."""
    count = rng.randrange(2, 9)
    outline = []
    for sign, order in ((-1, 1), (1, -1)):
        side = []
        for i in range(count):
            height = sign * rng.randrange(1, 5)
            side += [point for point in ((i, height), (i + 1, height)) if point not in side[-1:]]
        outline += side[::order]
    contours = [outline]
    if rng.random() < .6:
        for i in range(count):
            if rng.random() < .6:
                contours.append([(i + .25, -.5), (i + .25, .5), (i + .75, .5), (i + .75, -.5)] if rng.random() < .5 else
                                [(i + .5, -.5), (i + .25, 0), (i + .5, .5), (i + .75, 0)])
    if turned:
        contours = [[(-y, x) for x, y in contour] for contour in contours]
    if slanted:
        contours = [[(x + y * .5, y - x * .25) for x, y in contour] for contour in contours]
    return [[(10 * x, 10 * y) for x, y in contour] for contour in contours]


def polygon(seed):
    """Os contornos: o de fora no sentido anti-horário e os buracos no horário."""
    rng = random.Random(seed)
    kind, count = seed % KINDS, rng.choice((3, 4, 4, 5, 6, 8, 12, 20, 40, 90))
    if kind < 2:
        contours = [star(rng, count, 0, 0, 100, kind, False)]
    elif kind == 2:
        contours = [comb(rng, count)]
    elif kind < 5:
        contours = steps(rng, kind == 4, rng.random() < .5)
    else:
        contours = [[(x + (kind - 5) * rng.random(), y + (kind - 5) * rng.random()) for x, y in ((0, 0), (300, 0), (300, 200), (0, 200))]]
        contours += [star(rng, rng.choice((3, 4, 5, 9)), 40 + 70 * i, rng.uniform(60, 140), 30, kind == 5, True) for i in range(rng.randrange(1, 5))]
    if sum(map(len, contours)) > 126:
        contours = contours[:1]
    # O jogo guarda os pontos em float.
    return [[struct.unpack("<2f", struct.pack("<2f", *point)) for point in contour] for contour in contours]


def text(contours):
    words = [v for contour in contours for point in contour for v in struct.unpack("<4i", struct.pack("<2d", *point))]
    return " ".join(map(str, [len(contours), *map(len, contours), *words]))


def original(elf, contours, code, fast=True):
    """A linha que o port tem que dar, ou None se o original não acaba (contorno que se cruza)."""
    machine, taken = ee_interp.Machine(bytearray(elf)), 0
    if fast:
        soft_doubles.install(machine)
    fetch = machine.word

    def counted(at):
        nonlocal taken
        taken += 1
        if taken > STEPS:
            raise TimeoutError
        code.add(at)
        return fetch(at)

    def message(*_):
        raise TimeoutError

    def set_memory(to, value, size, *_):
        machine.ram[to:to + size] = bytes([value & 0xFF]) * size
        return to

    machine.word = counted
    machine.hooks[MESSAGE], machine.hooks[SET_MEMORY] = message, set_memory
    struct.pack_into(f"<{len(contours)}i", machine.ram, COUNTS, *map(len, contours))
    for i, point in enumerate(point for contour in contours for point in contour):
        struct.pack_into("<2d", machine.ram, POINTS + 16 * (i + 1), *point)
    try:
        machine.call(FUNCTION, len(contours), COUNTS, POINTS, TRIANGLES, gp=GP)
    except TimeoutError:
        return None
    found = struct.unpack_from("<i", machine.ram, FOUND)[0]
    return " ".join([str(found), *("%d,%d,%d" % struct.unpack_from("<3i", machine.ram, TRIANGLES + 12 * i) for i in range(found))])


def missing(elf, code):
    return [f"0x{at:08X}" for at in range(*CODE, 4) if at not in code and any(elf[at:at + 4]) and not any(a <= at < b for a, b in UNREACHABLE)]
