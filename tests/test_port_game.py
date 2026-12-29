"""port/game/game_tool: o quadro do jogo (lista de tarefas, passos de lógica e desenho) contra o código original.

Os dois lados recebem o mesmo caso. No original roda o trecho do laço principal que vai da leitura dos passos de
lógica ao desenho (FUN_001171a8, 0x00117A9C a 0x00117B0C). As tarefas "runwater", "gameSetObjectVis", "runObjects",
"drawObjects", "Script", "deathTask", "camera", "HUD Run" (port_hud.py), "HUD Draw" (port_hud_draw.py),
"drawParticles" (port_particle_draw.py), "drawFloorSprites" (port_floor.py), "gameDrawAutoMap" (port_automap.py) e a de desenho do cenário são as do jogo (port_world.py e port_models.py); as outras, os objetos e os scripts são falsos e só registram a chamada. A
cada quadro o teste compara a ordem das chamadas e as globais das tarefas portadas e do laço. A tarefa "camera"
também é a do jogo: ela lê a posição, a altura e o ângulo dos heróis nos mesmos objetos das outras tarefas, e o que
ela escreve (ponto, projeções e volumes de desenho) vale para as que vêm depois.
"""
import os
import random
import struct
import subprocess
import sys
import traceback
import unittest
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tests"))
import build_port  # noqa: E402
import ee_interp  # noqa: E402
import port_automap  # noqa: E402
import port_character_select  # noqa: E402
import port_flash_cases  # noqa: E402
import port_flash_draw  # noqa: E402
import port_floor  # noqa: E402
import port_ground  # noqa: E402
import port_hud  # noqa: E402
import port_hud_draw  # noqa: E402
import port_misc_sync  # noqa: E402
import port_models  # noqa: E402
import port_particle_draw  # noqa: E402
import port_paths  # noqa: E402
import port_poses  # noqa: E402
import port_world  # noqa: E402
import p2s_reader  # noqa: E402
import test_port_camera as camera  # noqa: E402
import test_port_objects as objects  # noqa: E402
import test_port_script as script  # noqa: E402

GP = objects.GP
DRAW_BUFFERS = 0x004D5C00, 0x0051A1C0  # 35000 * 8 bytes cada
# Savestates de outra pasta, um caminho por linha, só para o quadro inteiro: chefes, dois jogadores, cenas, muito chão.
EXTRA_LIST = ROOT / "local-data" / "savestates-extra.txt"
EXTRA = [Path(line) for line in EXTRA_LIST.read_text(encoding="utf-8").splitlines() if line] if EXTRA_LIST.is_file() else []
FRAME_START, FRAME_END, TIMER_READS = 0x00117A9C, 0x00117B0C, (0x00117AA8, 0x00117AF8)
PORTED = (0x001BB850, 0x00160310, 0x00183A58, 0x001831D8, 0x00171F18, 0x00162950, 0x0015F5F8, 0x00160430,
          0x0018BF70, 0x00172488, 0x001694A0, 0x001694F0, 0x0018A9F8, 0x0014BE00,
          0x00160408, 0x0015EC98, 0x001960E8, 0x00117188, 0x00110150,
          0x0032FC70, 0x0032FB58)  # na ordem de g_tasks
MOTOR, CARD_DONE, CARD_CLOSE, DARKEN, STRCPY = 0x0034B2F0, 0x0017A760, 0x00179DC0, 0x001B0AC8, 0x003750C0
LEVEL, LEVEL_SIZE = 0x00575A18, 19
MARKERS, MARKER_CODE, NESTED_STACK = 24, 0x01FC0000, 0x01FF0000
ADD_TASK, REMOVE_TASK, DEATH_NAME = 0x00148240, 0x001483D0, 0x003CDC78
TASK_COUNT, TASK_POSITION, TASKS = 0x003F7338, 0x003F733C, 0x00561580
STEP, STEP_MODE, STEP_EXTRA, LAST_VBLANKS = 0x003F7294, 0x003F7288, 0x003F729C, 0x003FAA88
IGNORE, IGNORE_LOCK, PAUSED, SCENE = 0x003F7874, 0x003F7878, 0x003F786C, 0x003F7D52
PADS, RAW_PADS = 0x005ECA50, 0x005CE798
WATER_ON, WATER_COUNT, WATERS, WATER_SIZE, GRID_SIZE = 0x003F7368, 0x003F853C, 0x003F8544, 0x12B0, 0x1290
STRENGTH, RADIUS, INTERVAL, COUNTDOWN, SEED = 0x003F8548, 0x003F854C, 0x003F8550, 0x003FB178, 0x003F7278
HERO_POSITION, HERO_HEIGHT = 0x00388870, 0x00388888  # os métodos do herói, no código original e no port
HERO_SLOTS = [camera.PLAYERS + 0x6C + 0xB8 * i for i in range(4)]


class EndOfFrame(Exception):
    pass


def fnv(data):
    value = 0x811C9DC5
    for byte in data:
        value = (value ^ byte) * 0x01000193 & 0xFFFFFFFF
    return value


def water_text(ram):
    """Os valores da tarefa "runwater", para o lado nativo; as superfícies vão com o mapa (port_world)."""
    word = lambda a: struct.unpack_from("<I", ram, a)[0]
    signed = lambda a: struct.unpack_from("<i", ram, a)[0]
    return [int(word(WATER_ON) != 0), word(STRENGTH), word(RADIUS), signed(INTERVAL), signed(COUNTDOWN), word(SEED),
            signed(WATER_COUNT)]


# O estado do fim de cada passo, na ordem de read_step_end: (endereço, formato do struct).
STEP_END = [(0x003FAC34, "i"), (0x003F75AC, "i"), (0x003FAACC, "i"), (0x003F75F4, "h"), (0x003FAC30, "h"),
            (0x003FAC32, "h"), (0x003FABC8, "i"), (0x003FABCC, "i"), (0x003FABD0, "i"), (0x003FABD4, "i"),
            *((a, "i") for a in (0x003FABD8, 0x003FABDC, 0x003FABE0, 0x003FABE4)), (0x003FAF8C, "i"),
            *((PADS + 0x38 * i + 0x28, "i") for i in range(2)), *((0x006D1140 + 4 * i, "i") for i in range(4)),
            (0x003F9EB0, "b"), (0x003F9EB1, "b"), (0x003FBF60, "B"), (0x003FBF61, "B"), (0x003FAC68, "b"),
            (0x003FAC69, "b"), (0x003F78C0, "i"), (0x003F78BF, "b"), (0x003F72B4, "i"),
            *((LEVEL + i, "b") for i in range(LEVEL_SIZE)), (0x003FAE2D, "b"),
            *((a, "i") for a in (0x003FAE40, 0x003FAE44, 0x003FAE48, 0x003FAE60, 0x003FAE64, 0x003FAE68, 0x003FAE6C))]


def step_end_values(ram, card_done):
    return [struct.unpack_from("<" + kind, ram, address)[0] for address, kind in STEP_END] + [card_done]


def put_random_step_end(ram, rng):
    """Estado que leva a todos os ramos: contagem de fim de jogo, vibração e a tarefa de morte."""
    put = lambda a, kind, value: struct.pack_into("<" + kind, ram, a, value)
    put(0x003FAC34, "i", int(rng.random() < .7))
    put(0x003F75AC, "i", rng.choice((0, 0, 1)))
    put(0x003FAACC, "i", rng.choice((0, 1)))
    put(0x003F75F4, "h", rng.choice((-1, 0, 1, 1, 2, 3)))
    for address in (0x003FAC30, 0x003FAC32):
        put(address, "h", rng.choice((-1, 0, 1, 5)))
    put(0x003FAF8C, "i", rng.choice((0, 1, 5)))
    for i in range(2):
        put(PADS + 0x38 * i + 0x28, "i", rng.choice((0, 0, 1, 2, 30)))
        put(0x006D1140 + 8 * i, "i", rng.choice((0, 0, 127)))
        put(0x006D1144 + 8 * i, "i", rng.choice((0, 1)))
        put(0x003F9EB0 + i, "b", rng.choice((1, 1, 2, 4)))
    put(0x003FAC68, "b", rng.choice((0, 0, 1, 2)))
    put(0x003F78C0, "i", rng.choice((0, 0x7C, 0x80)))
    name = rng.choice((b"", b"gotham"))
    ram[LEVEL:LEVEL + LEVEL_SIZE] = bytes(LEVEL_SIZE)
    ram[LEVEL + 9:LEVEL + 9 + len(name)] = name
    ram[LEVEL] = rng.choice((0, 0, ord("x")))
    put(0x003FAE2D, "b", rng.choice((0, 0, 1)))


# Leitura dos controles. O original lê pelo scePadRead; o port, do buffer de cada controle lógico.
PAD_ORDER, PAD_DATA, PAD_MODE_FLAG = 0x003FAF90, 0x006D1100, 0x003FBF68
PAD_SUMMARY, PAD_REPEAT, READ_STEPS, IGNORE_BUTTON = 0x005ECA28, 0x005ECAC0, 0x003F7E10, 0x003F7E0C
PAD_READ, PAD_MODES = 0x0034B0E8, (0x0034B238, 0x0034B3B8, 0x0034B540, 0x0034B5C0)
MEMSET, SPRINTF, STRCHR, STRCMP = 0x00374BEC, 0x00375CC8, 0x00374DD4, 0x00374F74
CONTROL_WORDS = (0x003F7E00, 0x003F7E04, IGNORE_BUTTON)


def put_random_controls(ram, rng):
    """Arruma o estado da leitura na RAM e devolve os buffers do scePad: [(ligado, 32 bytes)] por controle."""
    put = lambda a, kind, value: struct.pack_into("<" + kind, ram, a, value)
    for i in range(2):
        put(PAD_ORDER + i, "b", rng.choice((0, 1, i, i)))
        put(PAD_MODE_FLAG + i, "b", 0)
        put(PADS + 0x38 * i + 4, "i", rng.choice((0, 1, 15)))
        put(PADS + 0x38 * i + 8, "i", rng.choice((0, 1, 300)))
        put(PAD_REPEAT + 8 * i, "I", rng.choice((0, 0x10, 0x800010)))
        put(PAD_REPEAT + 8 * i + 4, "i", rng.choice((0, 19, 20, 23)))
    put(CONTROL_WORDS[0], "i", rng.choice((0x120, 0x10)))
    put(CONTROL_WORDS[2], "i", rng.choice((0, 0, 1, 3)))
    put(READ_STEPS, "B", rng.choice((0, 1, 59, 60, 120, 196, 255)))
    data = []
    for _ in range(2):
        buttons = rng.choice((0xFFFF, 0xFFEF, 0xF7EF, rng.getrandbits(16)))  # no buffer, 0 = apertado
        sticks = [rng.choice((128, 128, 0, 255, 169, 88, rng.randrange(256))) for _ in range(4)]
        data.append((int(rng.random() < .85), bytes([0, 0x79, buttons >> 8, buttons & 0xFF, *sticks,
                                                     *(rng.randrange(256) for _ in range(24))])))
    return data


def control_values(ram, data):
    """Na ordem de read_controls."""
    value = lambda a, kind="i": struct.unpack_from("<" + kind, ram, a)[0]
    values = [value(PAD_ORDER, "b"), value(PAD_ORDER + 1, "b"), *(value(a) for a in CONTROL_WORDS),
              value(READ_STEPS, "B")]
    for i, (present, buffer) in enumerate(data):
        values += [*(value(PADS + 0x38 * i + k, "b") for k in range(4)),  # nome da porta, refeito a cada 60 passos
                   value(PADS + 0x38 * i + 4), value(PADS + 0x38 * i + 8), value(PAD_REPEAT + 8 * i),
                   value(PAD_REPEAT + 8 * i + 4), present, *buffer]
    return values


def camera_case(ram, blocks, camera_at, addresses, paths):
    """O que read_camera_case lê, tirado da RAM já montada: os blocos da câmera, a estrutura, os caminhos e a altura e
    o ângulo dos heróis. Os ponteiros para atores vão como o número do objeto."""
    numbers = {address: i for i, address in enumerate(addresses, 1)}
    copy = bytearray(ram[camera_at:camera_at + camera.CAMERA_SIZE])
    heroes = {struct.unpack_from("<I", ram, slot)[0] for slot in HERO_SLOTS}
    heroes.add(struct.unpack_from("<I", copy, camera.ACTOR_FIELD)[0])
    struct.pack_into("<I", copy, camera.ACTOR_FIELD, numbers.get(struct.unpack_from("<I", copy, camera.ACTOR_FIELD)[0], 0))
    out = []
    for name, size in blocks:
        start = int(name[2:], 16)
        data = bytearray(ram[start:start + size])
        for slot in HERO_SLOTS:
            if start <= slot < start + size:
                struct.pack_into("<I", data, slot - start, numbers.get(struct.unpack_from("<I", ram, slot)[0], 0))
        out.append(f"{name} {data.hex()}")
    out += [copy.hex(), camera.paths_text(paths)]
    listed = sorted(numbers[a] for a in heroes if a in numbers)
    out.append(str(len(listed)))
    for number in listed:
        address = addresses[number - 1]
        out.append(f"{number} {struct.unpack_from('<h', ram, address + 4)[0]} "
                   f"{struct.unpack_from('<I', ram, address + 0xC)[0]}")
    return "\n".join(out)


class Loop:
    """O que o caso acrescenta às três tarefas: passos, botões, lista de tarefas e o que as falsas fazem."""

    def __init__(self):
        self.mode, self.extra, self.vblanks, self.ignore, self.lock = 1, 0, 1, 0, 0
        self.pads = [[0, 0, 0] for _ in range(4)]  # segurado, apertado e solto: 2 filtrados e 2 brutos
        self.tasks = []    # (tarefa, prioridade, flags), na ordem de registro
        self.actions = []  # (tarefa falsa, chamada, tipo, valor, prioridade, flags)
        self.slots, self.results = [], []

    def text(self, case, water, state, frames):
        values = [v for slot in self.slots for v in slot] + [len(self.results), *self.results, *water]
        values += [self.mode, self.extra, self.vblanks, self.ignore, self.lock, *(v for p in self.pads for v in p)]
        for rows in (self.tasks, self.actions):
            values += [len(rows), *(v for row in rows for v in row)]
        values += state
        return " ".join([case.text(0).rsplit(" ", 1)[0], *map(str, values), str(frames)])


class Original:
    """O trecho do laço principal sobre a RAM já preparada por test_port_objects."""

    @staticmethod
    def name(task):
        """O nome só importa na tarefa de morte, que a do mapa procura na lista."""
        return DEATH_NAME if task < len(PORTED) and PORTED[task] == 0x00162950 else 0

    def __init__(self, base, loop, data, markers=(), card_done=0, blocks=(), world=None, hud=None, draw=None, effects=None, floor=None, chart=None, misc=None, routes=None, select=None, flash=None):
        self.base, self.loop, self.machine, self.card_done = base, loop, base.machine, card_done
        self.blocks, self.world = blocks, world  # blocos da câmera e mapa, comparados a cada quadro
        self.hud, self.draw, self.effects, self.floor, self.chart, self.misc, self.routes, self.select, self.flash = hud, draw, effects, floor, chart, misc, routes, select, flash
        self.data = data
        word, put, ram, hooks = self.machine.word, self.machine.set_word, self.machine.ram, self.machine.hooks
        # Tarefas falsas: as do jogo ainda não portadas e, depois delas, endereços sem código.
        self.tasks = [*PORTED, *markers, *(MARKER_CODE + 16 * i for i in range(len(markers), MARKERS))]
        self.calls, self.left = [0] * MARKERS, list(loop.results)
        for number in range(MARKERS):
            hooks[self.tasks[len(PORTED) + number]] = lambda *_, number=number: self.marker(number)
        for address, name in ((0x001816E0, "cena"), (CARD_CLOSE, "cartao!")):
            hooks[address] = lambda *_, name=name: self.base.events.append(name)
        hooks[MOTOR], hooks[CARD_DONE], hooks[DARKEN], hooks[STRCPY] = (self.motor, self.card, self.darken,
                                                                         self.strcpy)
        hooks[PAD_READ], hooks[MEMSET], hooks[SPRINTF] = self.read_pad, self.memset, self.sprintf
        hooks[STRCHR], hooks[STRCMP] = self.strchr, self.strcmp
        hooks[0x0010A8F8] = lambda *_: self.base.events.append("camera-livre")
        hooks[0x0015F3A0] = lambda index, *_: self.base.events.append(f"texto{index}")
        for address in PAD_MODES:
            hooks[address] = lambda *_: 0
        hooks[0x00175118] = hooks[0x00376BE0] = lambda *_: 0  # antes do trecho; atexit
        hooks[FRAME_END] = self.stop
        world.hook(self.machine, lambda event: self.base.events.append(event))
        hud.hook(self.machine, lambda event: self.base.events.append(event))
        world.hud_images = {*draw.blocks, *flash.textures}
        world.effect_textures = effects.textures
        draw.hook(self.machine, lambda event: self.base.events.append(event))
        effects.hook(self.machine, lambda event: self.base.events.append(event))
        floor.hook(self.machine)
        chart.hook(self.machine, lambda event: self.base.events.append(event))
        misc.hook(self.machine, lambda event: self.base.events.append(event))
        routes.hook(self.machine)
        select.hook(self.machine)
        flash.hook(self.machine, lambda event: self.base.events.append(event))
        for address in TIMER_READS:  # só mede o tempo gasto
            put(address, 0)
        self.scripts = [script.NULL_SCRIPT, script.FAKE, script.FAKE + 4]
        self.ids = {0: 0, **{address: i for i, address in enumerate(self.scripts)}}
        for address in self.scripts:
            put(address, script.FAKE + 0x20)
        put(script.FAKE + 0x20 + 0x14, script.SET_TIME)
        put(script.FAKE + 0x20 + 0x2C, script.RUN)
        hooks[script.SET_TIME] = lambda this, time, *_: self.base.events.append(
            f"t{self.ids[this]}:{ee_interp.signed(time, 32)}")
        hooks[script.RUN] = self.run_script
        self.machine.call(0x00171EA0, gp=GP)  # monta o agendador, se ainda não existe
        for i, (wait, which, function, time) in enumerate(loop.slots):
            element = script.THREADS + 0x5C + 20 * i
            put(script.THREADS + 4 + 4 * i, wait)
            put(element, self.scripts[which] if which else 0)
            put(element + 4, function)
            struct.pack_into("<H", ram, element + 12, time)
        ram[script.THREADS] = 0
        put(TASK_COUNT, 0)
        put(TASK_POSITION, 0)
        for task, priority, flags in loop.tasks:
            self.machine.call(ADD_TASK, self.tasks[task], priority, self.name(task), flags, gp=GP)
        for address, value in ((STEP_MODE, loop.mode), (LAST_VBLANKS, loop.vblanks), (IGNORE, loop.ignore),
                               (IGNORE_LOCK, loop.lock), (STEP, 0)):
            put(address, value)
        ram[STEP_EXTRA] = loop.extra & 0xFF
        for i, values in enumerate(loop.pads):
            struct.pack_into("<3I", ram, (PADS, RAW_PADS)[i // 2] + 0x38 * (i % 2) + 0xC, *values)

    def signed(self, address):
        return ee_interp.signed(self.machine.word(address), 32)

    def stop(self, *_):
        raise EndOfFrame

    def motor(self, port, slot, data, *_):
        self.base.events.append(f"motor{port}:{slot},{self.machine.ram[data]},{self.machine.ram[data + 1]}")
        return 1

    def read_pad(self, port, slot, to, *_):
        present, buffer = self.data[(to - PAD_DATA) // 32]
        if not present:
            return 0
        self.machine.ram[to:to + 32] = buffer
        return 32

    def memset(self, to, value, size, *_):
        memory, at = (self.machine.pad, to - ee_interp.SCRATCHPAD) if to >= ee_interp.SCRATCHPAD \
            else (self.machine.ram, to)
        memory[at:at + size] = bytes([value & 0xFF]) * size
        return to

    def sprintf(self, to, form, first, second, *_):
        ram = self.machine.ram
        form = self.string(form)
        if form in port_misc_sync.FORMS:  # os da tela de depuração
            values = [self.machine.registers[6 + i] & 0xFFFFFFFF for i in range(form.count(b"%"))]
            kinds = [form[i + 1:i + 2] for i in range(len(form)) if form[i:i + 1] == b"%"]
            self.put_string(to, form % tuple(self.string(v) if kind == b"s" else ee_interp.signed(v, 32) for v, kind in zip(values, kinds)))
            return
        if form.count(b"%") == 1 and form.count(b"%d") == 1 and form != b"%d":  # os nomes dos avisos de controle
            self.put_string(to, form % first)
            return
        if form == b"%s%d":  # o nome de um impulso
            self.put_string(to, self.string(first) + b"%d" % second)
            return
        text = self.string(first) + form[2:] if form.startswith(b"%s") else \
            {b"%d": b"%d" % first, b"%d-%c": b"%d-%c" % (first, second & 0xFF)}[form]
        self.put_string(to, text)

    def strchr(self, address, letter, *_):
        at = self.string(address).find(bytes([letter]))
        return 0 if at < 0 else address + at

    def strcmp(self, a, b, *_):
        a, b = self.string(a), self.string(b)
        return (a > b) - (a < b)

    def string(self, address):
        memory, at = port_world.World.where(self.machine, address)
        return bytes(memory[at:memory.index(0, at)])

    def put_string(self, address, text):
        memory, at = port_world.World.where(self.machine, address)
        memory[at:at + len(text) + 1] = text + b"\0"

    def card(self, *_):
        self.base.events.append("cartao?")
        return self.card_done

    def darken(self, x, y, width, height, *_):
        layer, colour = (self.machine.registers[i] & 0xFFFFFFFF for i in (8, 9))
        self.base.events.append(f"escuro{x},{y},{width},{height},{layer},{colour}")

    def strcpy(self, to, source, *_):
        self.put_string(to, self.string(source))
        return to

    def run_script(self, this, function, *_):
        self.base.events.append(f"r{self.ids[this]}:{ee_interp.signed(function, 32)}")
        return self.left.pop(0) if self.left else -1

    def marker(self, number):
        self.base.events.append(f"m{number}:{self.signed(STEP)},{self.signed(PADS + 0x10)},"
                                f"{self.signed(RAW_PADS + 0x38 + 0x14)}")
        call, self.calls[number] = self.calls[number], self.calls[number] + 1
        for who, when, kind, value, priority, flags in self.loop.actions:
            if (who, when) != (number, call):
                continue
            if kind == 0:
                self.machine.call(REMOVE_TASK, self.tasks[value], gp=GP, stack=NESTED_STACK)
            elif kind == 1:
                self.machine.call(ADD_TASK, self.tasks[value], priority, self.name(value), flags, gp=GP, stack=NESTED_STACK)
            elif kind == 2:
                self.machine.set_word(PAUSED, value)
            else:
                self.machine.ram[SCENE] = value & 0xFF

    def camera_state(self):
        """Como print_camera: os blocos e a estrutura, com os ponteiros para atores como número do objeto."""
        ram, numbers = self.machine.ram, self.base.ids
        number = lambda a: struct.pack("<I", numbers.get(struct.unpack_from("<I", ram, a)[0], 0))
        lines = []
        for name, size in self.blocks:
            start = int(name[2:], 16)
            data = bytearray(ram[start:start + size])
            for slot in HERO_SLOTS:
                if start <= slot < start + size:
                    data[slot - start:slot - start + 4] = number(slot)
            lines.append(f"{name} {data.hex()}")
        at = self.machine.word(camera.CAMERA_POINTER)
        data = bytearray(ram[at:at + camera.CAMERA_SIZE])
        data[camera.ACTOR_FIELD:camera.ACTOR_FIELD + 4] = number(at + camera.ACTOR_FIELD)
        return [*lines, f"camera {data.hex()}"]

    def run(self, frames):
        machine, signed, lines = self.machine, self.signed, []
        word, ram = machine.word, machine.ram
        for _ in range(frames):
            self.base.events = ["eventos"]
            before, particles = self.world.light_snapshot(), self.world.particles.snapshot()
            windows, panel = self.hud.snapshot(), self.draw.snapshot()
            self.world.packets.clear()
            try:
                machine.call(FRAME_START, gp=GP)
            except EndOfFrame:
                pass
            lines += self.base.state()
            fields = [word(SEED), signed(COUNTDOWN), signed(INTERVAL)]
            for i in range(signed(WATER_COUNT)):
                water = word(WATERS) + WATER_SIZE * i
                fields.append(f"{signed(water + 0x1294)},{fnv(ram[water:water + GRID_SIZE]):08x}"
                              if word(water + 0x12A0) else "-")
            lines.append(" ".join(map(str, ["agua", *fields])))
            fields = [signed(objects.FRAME), signed(STEP), signed(PAUSED), ee_interp.signed(ram[SCENE], 8),
                      signed(IGNORE), signed(TASK_POSITION)]
            fields += [f"{signed(pad + 0x10)},{signed(pad + 0x14)}"
                       for base in (PADS, RAW_PADS) for pad in (base, base + 0x38)]
            lines.append(" ".join(map(str, ["laco", *fields])))
            tasks = [TASKS + 16 * i for i in range(word(TASK_COUNT))]
            lines.append(" ".join(["tarefas", *(
                f"{self.tasks.index(word(t))},{signed(t + 4)},{signed(t + 12)}" for t in tasks)]))
            fields = [f"script {ee_interp.signed(ram[script.THREADS], 8)}"]
            for i in range(script.SLOTS):
                element = script.THREADS + 0x5C + 20 * i
                fields.append(f"{signed(script.THREADS + 4 + 4 * i)},{self.ids[word(element)]},{signed(element + 4)},"
                              f"{word(element + 12) & 0xFFFF}")
            lines.append(" ".join(fields))
            pair = lambda a, step=4: f"{signed(a)},{signed(a + step)}"
            half = lambda a: struct.unpack_from("<h", ram, a)[0]
            byte = lambda a: ee_interp.signed(ram[a], 8)
            fields = ["fim", *(signed(a) for a in (0x003FABC8, 0x003FABCC, 0x003FABD0, 0x003FABD4, objects.PAD_COUNT)),
                      pair(0x003FABD8), pair(0x003FABE0), pair(objects.PAD_PLAYERS), half(0x003F75F4),
                      f"{half(0x003FAC30)},{half(0x003FAC32)}", signed(0x003FAF8C)]
            fields += [f"{signed(PADS + 0x38 * i + 0x28)},{pair(0x006D1140 + 8 * i)}" for i in range(2)]
            fields += [f"{ram[0x003FBF60]},{ram[0x003FBF61]}", byte(0x003FAC68), byte(0x003FAC69), signed(0x003F78C0),
                       byte(0x003F78BF), signed(0x003F72B4), bytes(ram[LEVEL:LEVEL + LEVEL_SIZE]).hex()]
            fields += [signed(a) for a in (0x003FAE40, 0x003FAE44, 0x003FAE48, 0x003FAE60, 0x003FAE64, 0x003FAE68,
                                           0x003FAE6C)]
            lines.append(" ".join(map(str, fields)))
            hexes = [bytes(ram[a:a + size]).hex() for a, size in
                     ((PADS, 0x38), (PADS + 0x38, 0x38), (RAW_PADS, 0x38), (RAW_PADS + 0x38, 0x38),
                      (PAD_SUMMARY, 40), (PAD_REPEAT, 16))]
            lines.append(" ".join(map(str, ["controles", ram[READ_STEPS], signed(IGNORE_BUTTON), *hexes])))
            lines += self.camera_state()
            lines.append(self.world.state(objects.BUFFER))
            light, models = self.world.models.state()
            lines += [*self.world.light_state(), light, *self.world.particles.state(), *models, self.world.ground.state(), *self.hud.state(), self.draw.state(), self.effects.state(), self.floor.state(), self.chart.state(), self.misc.state(), *self.routes.state().split("\n"), self.select.state(), *self.flash.state().split("\n")]
            only_hud = {task for task, *_ in self.loop.tasks} == {PORTED.index(0x001694A0), PORTED.index(0x001694F0)}
            self.hud.note(windows, only_hud)
            self.draw.note(panel, self.world.packets, {method for method, _ in self.hud.chosen}, only_hud)
            self.hud.end_frame()
            machine.set_word(port_hud_draw.FIELD, word(port_hud_draw.FIELD) + 1)
            self.world.note_lights(before)
            self.world.particles.note(particles)
            machine.set_word(port_world.VBLANK, word(port_world.VBLANK) + 1)  # o vblank, que é uma interrupção
        return lines + self.base.lists()


def random_loop(rng, steps=None):
    loop = Loop()
    loop.mode, loop.extra = rng.choice((0, 1, 1)), rng.choice((-1, 0, 1, 2))
    loop.vblanks = rng.choice((0, 1, 2, 3, 4))
    if steps:
        loop.mode, loop.extra = 1, steps - 1
    loop.ignore, loop.lock = rng.choice((0, 0, 1, 2, 60)), rng.choice((0, 0, 1))
    held = rng.choice((0, 0x00F00000, 0x00100000, 0x1000, 0x80000000))
    loop.pads = [[held if i < 2 and rng.random() < .7 else 0, rng.getrandbits(16), rng.getrandbits(16)]
                 for i in range(4)]
    loop.slots, loop.results = script.random_slots(rng.randrange(1 << 20))
    return loop


def random_tasks(rng, loop):
    """As cinco tarefas em qualquer ordem, com falsas no meio, prioridades repetidas e mudanças na lista."""
    drawing = PORTED.index(0x0018A9F8), PORTED.index(0x0014BE00), PORTED.index(0x00160408), PORTED.index(0x0015EC98), PORTED.index(0x001960E8), PORTED.index(0x00117188), PORTED.index(0x00110150), PORTED.index(0x0032FC70), PORTED.index(0x0032FB58)  # entram depois, com outro sorteio (random_frames)
    chosen = [*(i for i in range(len(PORTED)) if i not in drawing), *rng.sample(range(len(PORTED), len(PORTED) + MARKERS), 10)]
    rng.shuffle(chosen)
    flags = lambda task: 1 if task in (3, PORTED.index(0x00160430), PORTED.index(0x001694F0)) else 0 if task < len(PORTED) else rng.choice((0, 0, 1, 2, 3, 4))
    loop.tasks = [(task, rng.choice((0, 0, 10, 10, 11, 125, -5)), flags(task)) for task in chosen]
    everyone = [i for i in range(len(PORTED) + MARKERS) if i not in drawing]
    for marker in chosen:
        if marker < len(PORTED):
            continue
        marker -= len(PORTED)
        for _ in range(rng.choice((0, 1, 2))):
            kind = rng.choice((0, 0, 1, 1, 2, 3))
            task = marker + len(PORTED) if rng.random() < .4 else rng.choice(everyone)  # ela mesma ou outra
            value = task if kind < 2 else rng.choice((0, 0, 1))
            loop.actions.append((marker, rng.randrange(6), kind, value, rng.choice((0, 10, 125)), flags(task)))


# Globais que a câmera divide com os outros subsistemas: ficam com o valor do caso.
SHARED = {f"D_{a:08X}" for a in (
    0x3F7278, 0x3F72B4, 0x3F7368, 0x3F736C, 0x3F786C, 0x3F6ECC, 0x3F798C, 0x3F7D52, 0x3F7874, 0x3FABCC, 0x3FABE0,
    0x3FABE8, 0x3FABF4, 0x3FB1C8, 0x3F9EB0, 0x3FBF60, 0x3FAC08, 0x5ECA50, 0x5ECA28, 0x6C2D60, 0x6D1140, 0x6BC8F0,
    0x6BEF60, 0x6BF008, 0x6C1DC8, 0x6C1DE0)}
CAMERA_AT = 0x01800000


def put_random_camera(ram, case, rng, blocks, state):
    """Estado, caminhos e heróis da câmera, perto dos objetos do caso. Devolve os caminhos."""
    world = camera.World(rng, blocks, state)
    for name, size in blocks:
        if name not in SHARED:
            start = int(name[2:], 16)
            ram[start:start + size] = world.ram[start:start + size]
    struct.pack_into("<i", ram, camera.CAMERA_POINTER, CAMERA_AT)
    data = world.camera
    struct.pack_into("<I", data, camera.ACTOR_FIELD, objects.OBJECTS + objects.OBJECT_STEP * (data[camera.ACTOR_FIELD] - 1))
    ram[CAMERA_AT:CAMERA_AT + camera.CAMERA_SIZE] = data
    camera.put_paths(ram, world.paths)
    struct.pack_into("<i", ram, 0x003F7850, len(world.paths))
    # A câmera olha as quatro vagas de herói; o caso ocupa no máximo duas, e as outras são só dela.
    for slot, number in zip(HERO_SLOTS[len(case.players):], rng.sample(range(len(case.objects)), 4)):
        struct.pack_into("<I", ram, slot, objects.OBJECTS + objects.OBJECT_STEP * number)
        struct.pack_into("<f", ram, slot - 0x60, rng.choice((1.0, 1.0, 0.0)))  # vida, em +0xC da vaga
    centre = struct.unpack_from("<3f", ram, objects.REFERENCE)
    struct.pack_into("<3f", ram, 0x006BC8F0, *centre)
    for number in range(len(case.objects)):
        address = objects.OBJECTS + objects.OBJECT_STEP * number
        angle, _, position, height = world.actors[number % camera.ACTOR_COUNT]
        near = [centre[i] + position[i] / 4 for i in range(2)] + [centre[2]]
        struct.pack_into("<h", ram, address + 4, angle)
        struct.pack_into("<f", ram, address + 0xC, height)
        struct.pack_into("<3f", ram, address + 0x38, *near)
    return world.paths


def use_hero_methods(ram, case):
    """Os objetos falsos do original com a posição e a altura no lugar em que o herói as tem, lidas pelos métodos
    do jogo. O lado nativo recebe as mesmas posições pelo caso."""
    table = objects.CODE + 0x1000
    struct.pack_into("<I", ram, table + 8 * 1 + 4, HERO_POSITION)
    struct.pack_into("<I", ram, table + 8 * 7 + 4, HERO_HEIGHT)
    for number, record in enumerate(case.objects):
        address = objects.OBJECTS + objects.OBJECT_STEP * number
        record[:3] = struct.unpack_from("<3I", ram, address + 0x38)


def put_random_water(ram, rng):
    """Gotas inventadas: força, raio, intervalo e sorteio."""
    put = lambda a, *values: struct.pack_into(f"<{len(values)}I", ram, a, *(v & 0xFFFFFFFF for v in values))
    put(WATER_ON, int(rng.random() < .9))
    put(STRENGTH, objects.bits(rng.uniform(1, 3000)), objects.bits(rng.uniform(.3, 12)), rng.choice((0, 1, 2, 30)))
    put(COUNTDOWN, rng.choice((-1, 0, 1, 5)))
    put(SEED, rng.getrandbits(32))


# Os casos não dependem uns dos outros: rodam em alguns processos, com o executável já compilado.
WORKERS = max(1, min(4, (os.cpu_count() or 1) // 2))
RANDOM_SEEDS, LIGHT_SEEDS, PARTICLE_SEEDS, MODEL_SEEDS, HUD_SEEDS, EFFECT_SEEDS = 56, 16, 16, 24, 40, 32
HUD_END = RANDOM_SEEDS + LIGHT_SEEDS + PARTICLE_SEEDS + MODEL_SEEDS + HUD_SEEDS
EFFECTS_END = HUD_END + EFFECT_SEEDS
FLOOR_END = EFFECTS_END + port_floor.SEEDS
CHART_END = FLOOR_END + port_automap.SEEDS
MISC_END = CHART_END + port_misc_sync.SEEDS
ALL_SEEDS = MISC_END + port_flash_cases.SEEDS


def run_case(job):
    """Roda um caso num processo do conjunto: (o que ele cobriu, None) ou (None, a diferença)."""
    exe, method, arguments = job
    test = GameTest()
    test.exe = exe
    if not hasattr(run_case, "elf"):
        run_case.elf = ee_interp.load_elf()
    test.elf = run_case.elf
    try:
        return getattr(test, method)(*arguments), None
    except AssertionError as error:
        return None, str(error)
    except Exception:  # sem isto o conjunto para e não se sabe em que caso
        return None, traceback.format_exc()


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class GameTest(unittest.TestCase):
    maxDiff = 3000

    @classmethod
    def setUpClass(cls):
        cls.exe = build_port.build_tool("game_tool")
        cls.elf = ee_interp.load_elf() if ee_interp.ELF.is_file() else None

    def native(self, command, text=""):
        result = subprocess.run([str(self.exe), command], input=text, capture_output=True, text=True,
                                encoding="utf-8", timeout=60)
        self.assertEqual(result.returncode, 0, result.stdout[-2000:] + result.stderr)
        return result.stdout.splitlines()

    def compare(self, case, loop, original, water, state, frames):
        want = original.run(frames)
        got = self.native("run", loop.text(case, water, state, frames))
        for number, (a, b) in enumerate(zip(got, want)):
            self.assertEqual(a, b, f"linha {number}")
        self.assertEqual(len(got), len(want))
        return want

    def test_sine_and_cosine_match_the_original(self):
        """Todos os quartos de volta até 50 radianos, a vizinhança deles e os números mínimos."""
        rng, angles = random.Random(1), [0, 0x80000000, 1, 0x31FFFFFF, 0x32000000, 0x3E999999, 0x3E99999A, 0x3F480000, 0x3F480001,
                                         0x3F490FD8, 0x3F490FD9, 0x4016CBE3, 0x4016CBE4]
        for turn in range(1, 32):
            near = objects.bits(turn * 1.5707963267948966)
            angles += [near + step for step in (-0x101, -17, -1, 0, 1, 16, 0x100)]
        angles += [objects.bits(rng.uniform(0, 49)) for _ in range(1500)]
        angles += [angle ^ 0x80000000 for angle in angles]
        got = self.native("sine", f"{len(angles)} " + " ".join(str(ee_interp.signed(a, 32)) for a in angles))
        machine = ee_interp.Machine(bytearray(self.elf))
        for angle, line in zip(angles, got, strict=True):
            want = []
            for function in (0x0036D338, 0x0036D168):
                machine.call(function, gp=GP, floats=(angle,))
                want.append(machine.f0)
            self.assertEqual(line, "{} {}".format(*want), f"ângulo 0x{angle:08X}")

    def test_wide_conversions_match_the_original(self):
        text, want = port_flash_draw.wide_conversions(self.elf, 4000, GP)
        self.assertEqual(self.native("conversoes", text), want)

    def test_selftest(self):
        self.assertNotIn("FALHOU", "\n".join(self.native("selftest")))

    def camera_blocks(self):
        return [(name, int(size)) for name, size in (line.split() for line in self.native("blocks"))]

    def hud_globals(self):
        return [(name, int(size), int(kind)) for name, size, kind in (line.split() for line in self.native("hud-globals"))]

    def run_all(self, method, cases):
        """Os casos em paralelo; devolve o que cada um cobriu."""
        covered = []
        with ProcessPoolExecutor(WORKERS) as pool:
            for arguments, (stats, error) in zip(cases, pool.map(run_case, [(self.exe, method, c) for c in cases])):
                with self.subTest(method, case=arguments):
                    if error:
                        self.fail(error)
                    covered.append(stats)
        return covered

    def random_frames(self, seed):
        seen, blocks = set(), self.camera_blocks()
        many_lights = RANDOM_SEEDS <= seed < RANDOM_SEEDS + LIGHT_SEEDS
        only_flash = seed >= MISC_END  # só o desenho dos filmes
        only_misc = CHART_END <= seed < MISC_END  # só a pausa e o resto da gameMiscSync
        only_chart = FLOOR_END <= seed < CHART_END  # só o mapa da fase
        only_floor = EFFECTS_END <= seed < FLOOR_END  # só os sprites do chão
        only_effects = HUD_END <= seed < EFFECTS_END  # só o desenho das partículas
        only_drawing = only_effects or only_floor or only_chart or only_misc or only_flash
        only_hud = HUD_END - HUD_SEEDS <= seed < HUD_END
        many_models = seed >= RANDOM_SEEDS + LIGHT_SEEDS + PARTICLE_SEEDS and not only_hud and not only_drawing
        many_emitters = seed >= RANDOM_SEEDS + LIGHT_SEEDS and not many_models and not only_hud and not only_drawing
        only_world = seed >= RANDOM_SEEDS and not only_hud and not only_drawing
        rng, case = random.Random(seed), objects.random_case(seed)
        loop = random_loop(rng)
        random_tasks(rng, loop)
        death_in_scene = seed % 8 == 3 and not only_world and not only_hud and not only_drawing
        if only_world:  # espaço no buffer de desenho para todas
            case.capacity, case.filled = 100000, 0
        if only_effects:
            case.capacity, case.filled = 100000, port_particle_draw.filled(seed - HUD_END)
            case.draw = int(seed - HUD_END != port_particle_draw.DRAWING_OFF)
        if only_chart:
            case.capacity, case.filled = 100000, 90000 if seed % 16 == 6 and seed < FLOOR_END + 48 else 0  # sem espaço, o mapa não é desenhado
            case.players = [(i + 1, objects.bits(50.0), 0) for i in range(1 if seed == FLOOR_END + 27 else 2)]
            for i, one in enumerate(case.objects):  # muitos inimigos, e os dois heróis
                one[3] = one[3] & ~0x980008 | rng.choice((0x80000, 0x80000, 0x880000, 0, 0x80008)) if i > 1 else one[3] & ~8 | 0x100000
            case.pads = [seed & 1, seed + 1 & 1, 0, 1]
        elif not only_world and not only_hud and seed % 3:  # o mapa também roda: ele lê os controles sem filtro, e só há dois
            case.pads = [pad % 2 for pad in case.pads]
        if only_floor:
            case.capacity, case.filled = 100000, 0
        if only_flash:
            case.capacity, case.filled = 100000, {12: 96500, 18: 1}.get((seed - MISC_END) % 24, 0)  # quase sem espaço, as formas não saem
            case.players, case.pads = [(i + 1, objects.bits(50.0), 0) for i in range(2)], [0, 1, 0, 1]
        if only_misc:
            case.capacity, case.filled, case.pads = 100000, 0, [0, 1, 0, 1]
            case.players = [(i + 1, objects.bits(50.0), 0) for i in range(2)]
        if only_hud:  # os dois jogadores de sempre, com os controles 0 e 1
            case.capacity, case.filled = (100000, {0: 96900, 4: 97500}.get(seed % 9, 0))
            case.players = [(i + 1, objects.bits(50.0), 0) for i in range(rng.choice((1, 2, 2)))]
            case.pads = [*rng.choice(((0, 1), (1, 0))), 0, 1]
        if death_in_scene:
            case.pauses, case.scene = [0, 0, 0], 0
            case.players = case.players or [(1, objects.bits(0.0), 0)]
            case.players = [(actor or 1, health, busy) for actor, health, busy in case.players]
            loop.mode, loop.extra = 1, 0
            loop.actions = [(task - len(PORTED), 0, 3, 1, 0, 0) for task, _, flags in loop.tasks
                            if task >= len(PORTED) and not flags & 1]
        moved = port_automap.place(case, random.Random(seed), seed - FLOOR_END) if only_chart else {}
        base = objects.fake_original(self.elf, case)
        put_random_water(base.machine.ram, rng)
        for actor, *_ in case.players:  # atores mortos (bit 23) saem da lista de jogadores ativos
            if only_chart and ((seed - FLOOR_END) % 16 == 9 or seed >= FLOOR_END + 64):  # os dois jogam: sem ninguém, a tarefa sai logo
                continue
            if actor and (death_in_scene or only_hud and seed % 6 in (2, 4) or rng.random() < .5):
                address = objects.OBJECTS + objects.OBJECT_STEP * (actor - 1) + 0x50
                flags = struct.unpack_from("<Q", base.machine.ram, address)[0] | 0x800000
                if only_hud and seed % 6 in (2, 4):  # só os vivos têm menu de poderes e aviso de controle
                    flags ^= 0x800000
                struct.pack_into("<Q", base.machine.ram, address, flags)
                case.objects[actor - 1][3] = flags
        put_random_step_end(base.machine.ram, rng)
        data = put_random_controls(base.machine.ram, rng)
        if only_chart:
            data = port_automap.controls(random.Random(seed), data, seed - FLOOR_END)
        if only_misc:
            data = port_misc_sync.controls(data, seed - CHART_END)
        if death_in_scene:
            for address, kind, value in ((0x003FAC34, "i", 1), (0x003F75AC, "i", 0), (0x003F75F4, "h", 1),
                                         (0x003FAE2D, "b", 0)):
                struct.pack_into("<" + kind, base.machine.ram, address, value)
        state_number = camera.STATES[seed % len(camera.STATES)]
        ram = base.machine.ram
        paths = put_random_camera(ram, case, rng, blocks, state_number)
        for number, place in moved.items():
            struct.pack_into("<3I", ram, base.addresses[number - 1] + 0x38, *place)
        if only_chart:
            struct.pack_into("<I", ram, port_world.MAP_POINTER, int(seed != FLOOR_END + 12))
        use_hero_methods(ram, case)
        focus = {1: "controle", 2: "poderes", 3: "aberta", 4: "controle", 5: "chefe"}.get(seed % 6, "aberta" if seed % 9 == 4 else None) if only_hud else None
        splash = seed % 4 == 1 and not only_world and not only_hud and not only_drawing
        if splash or only_world:  # só a tarefa do cenário, sem pausa
            struct.pack_into("<I", ram, WATER_ON, 1)
            for address in objects.PAUSES:
                struct.pack_into("<I", ram, address, 0)
            ram[objects.SCENE] = 0
            if splash:  # e o próximo sorteio dispara o respingo
                struct.pack_into("<I", ram, SEED, port_world.splash_seed(rng))
            loop.tasks, loop.actions = [(PORTED.index(0x00160430), 30, 1)], []
            if many_models:
                loop.tasks.insert(0, (PORTED.index(0x00172488), 12, 0))
            if many_emitters:
                loop.tasks.insert(0, (PORTED.index(0x0018BF70), 15, 0))
        count = port_world.put_random_world(ram, rng, struct.unpack_from("<3f", ram, objects.REFERENCE), splash)
        centre = struct.unpack_from("<3f", ram, objects.REFERENCE)
        port_world.put_random_lights(ram, random.Random(seed), count, centre, many_lights)
        port_world.put_random_emitters(ram, random.Random(seed), count, centre, many_emitters)
        disk = port_world.put_random_models(ram, random.Random(seed), count, centre, many_models)
        if only_world:
            struct.pack_into("<b", ram, port_world.DRAW, 1)
        if splash or only_world:
            case.pauses, case.scene = [0, 0, 0], 0
            struct.pack_into("<I", ram, 0x003F7870, 0)
        port_particle_draw.put_random_effects(ram, random.Random(seed), seed - HUD_END if only_effects else None)
        port_floor.put_random_floor(ram, random.Random(seed), seed - EFFECTS_END if only_floor else None)
        port_automap.put_random_automap(ram, random.Random(seed), seed - FLOOR_END if only_chart else None, base.addresses, CAMERA_AT)
        port_misc_sync.put_random_misc(ram, random.Random(seed))
        world = port_world.World(ram, port_world.MAP, count, disk)
        hud_rng = random.Random(seed)
        plans, enemies = port_hud.put_random_hud(ram, hud_rng, only_hud)
        fakes = port_hud_draw.put_random_draw(ram, hud_rng, only_hud, port_hud.ENEMY_NAMES[:-2] + port_hud.ENEMY_NAMES[-1:],
                                              focus, seed // 6 % 4)
        if focus == "controle":  # sem o primeiro controle, e às vezes sem nenhum
            data[0], data[1] = (0, data[0][1]), (int(seed % 4 == 3), data[1][1])
        if focus == "chefe":
            port_hud_draw.put_boss(ram, enemies, hud_rng)
        port_flash_cases.put_random_flash(ram, random.Random(seed), base.addresses, seed - MISC_END if only_flash else None)
        hud = port_hud.Hud(ram, plans, enemies)
        draw = port_hud_draw.HudDraw(ram, self.hud_globals(), {a: i for i, a in enumerate(base.addresses, 1)}, fakes)
        if only_hud:  # só ela, com um passo por quadro
            loop.tasks, loop.actions, loop.mode, loop.extra = [(PORTED.index(0x001694A0), 50, 0), (PORTED.index(0x001694F0), 50, 1)], [], 1, 0
            case.pauses, case.scene = [0, 0, 0], 0
            case.scene = ram[objects.SCENE] = int(seed % 6 == 1)  # numa cena, o aviso de controle vale para o primeiro
            case.pauses[1] = int(seed % 5 == 0)  # a pausa não para a tarefa, só uma das contagens
            for address, paused in zip(objects.PAUSES, case.pauses):
                struct.pack_into("<I", ram, address, paused)
        if only_chart:
            port_automap.settle(ram, rng, seed - FLOOR_END, CAMERA_AT)
        if only_misc:
            port_misc_sync.settle(ram, random.Random(seed), seed - CHART_END, base.addresses, CAMERA_AT)
            port_misc_sync.sync(case, ram, base.addresses)
            loop.ignore, loop.lock, loop.pads = 0, 0, [port_misc_sync.held(seed - CHART_END) for _ in range(4)]
        chart = port_automap.AutoMap(ram, base.addresses, watched=only_chart)
        misc = port_misc_sync.MiscSync(ram, watched=only_misc, screen=seed % 2)
        routes, select = port_paths.PathTask(ram, seed), port_character_select.CharacterSelect(ram, None if only_flash else seed)
        flash = port_flash_draw.FlashDraw(ram, draw, world, {a: i for i, a in enumerate(base.addresses, 1)}, watched=only_flash, invented=random.Random(seed))
        effects = port_particle_draw.Effects(ram, only_effects, more=[*chart.textures, *flash.glow])
        floor = port_floor.Floor(ram, only_floor)
        drawing = (PORTED.index(0x0018A9F8), 65, 1)
        if only_effects:  # metade com a tarefa que anda o relógio delas
            loop.tasks, loop.actions, loop.mode, loop.extra = [drawing], [], 1, 0
            if seed % 2:
                loop.tasks.insert(0, (PORTED.index(0x0018BF70), 15, 0))
            case.pauses, case.scene = [0, 0, int(seed % 5 == 0)], 0
            ram[objects.SCENE] = 0
            for address, paused in zip(objects.PAUSES, case.pauses):
                struct.pack_into("<I", ram, address, paused)
        elif only_flash:
            loop.tasks, loop.actions, loop.mode, loop.extra = [(PORTED.index(0x0032FB58), 998, 0), (PORTED.index(0x0032FC70), 1010, 1)], [], 1, int((seed - MISC_END) // 6 % 3 == 0)
            case.pauses, case.scene = [0, 0, 0], 0
            ram[objects.SCENE] = 0
            for address in objects.PAUSES:
                struct.pack_into("<I", ram, address, 0)
        elif only_misc:
            loop.tasks, loop.actions, loop.mode, loop.extra = [(PORTED.index(0x0015EC98), 1, 0)], [], 1, 0
            if seed - CHART_END in port_misc_sync.SCENES:
                loop.tasks.insert(0, (len(PORTED), 0, 0))
                loop.actions = [(0, 0, 3, 1, 0, 0)]
            if seed - CHART_END == port_misc_sync.DYING:
                loop.tasks.append((PORTED.index(0x00162950), 90, 1))
            case.pauses = [struct.unpack_from("<i", ram, address)[0] for address in objects.PAUSES]
            case.scene = struct.unpack_from("<b", ram, objects.SCENE)[0]
        elif only_floor or only_chart:
            only = (PORTED.index(0x0014BE00), 28, 1) if only_floor else (PORTED.index(0x00160408), 80, 1)
            loop.tasks, loop.actions, loop.mode, loop.extra = [only], [], 1, 0
            if seed == FLOOR_END + 26:  # com a tarefa de morte na lista, o mapa some
                loop.tasks.append((PORTED.index(0x00162950), 90, 1))
            case.pauses, case.scene = [0, 0, int(seed % 5 == 0)], 0  # com pausa, as ondas não crescem
            if only_chart and seed % 8 == 3:  # numa cena, não importa quem a câmera segue
                case.scene = 1
            ram[objects.SCENE] = case.scene
            for address, paused in zip(objects.PAUSES, case.pauses):
                struct.pack_into("<I", ram, address, paused)
        elif not only_world and not only_hud and not splash and seed % 3:
            loop.tasks += [(PORTED.index(0x0014BE00), 28, 1), (PORTED.index(0x00160408), 80, 1), drawing, (PORTED.index(0x0015EC98), 1, 0), (PORTED.index(0x001960E8), 1005, 1), (PORTED.index(0x00117188), 1000, 0), (PORTED.index(0x00110150), 900, 1), (PORTED.index(0x0032FB58), 998, 0), (PORTED.index(0x0032FC70), 1010, 1)]
            case.cost *= 2  # os pacotes do jogo sempre deixam o buffer alinhado em 16 bytes; os dos objetos falsos, não
        # Em três de cada quatro casos só de filmes, eles ficam parados, para o desenho pegá-los como foram montados. E, quando a tela vai fechar, um
        # filme montado à mão não tem o que soltar (ver test_task, em test_port_flash).
        if struct.unpack_from("<I", ram, 0x003FA1AC)[0] or only_flash and (seed - MISC_END) // len(port_flash_cases.KINDS) % 4 != 1:
            loop.tasks = [task for task in loop.tasks if task[0] != PORTED.index(0x0032FB58)]
        water = water_text(base.machine.ram)
        card_done = rng.choice((0, 1))
        if death_in_scene:  # e o memory card já respondeu: a tarefa de morte fecha o que estava aberto
            card_done = 1
        original = Original(base, loop, data, card_done=card_done, blocks=blocks, world=world, hud=hud, draw=draw, effects=effects, floor=floor, chart=chart, misc=misc, routes=routes, select=select, flash=flash)
        state = step_end_values(base.machine.ram, card_done) + control_values(base.machine.ram, data)
        state.append(camera_case(base.machine.ram, blocks, CAMERA_AT, base.addresses, paths))
        state += [world.text(), hud.text(), draw.text(), effects.text(), floor.text(), chart.text(), misc.text(), routes.text(), select.text(), flash.text()]
        want = self.compare(case, loop, original, water, state, 24 if many_emitters else 8 if only_hud else 4)  # 24: as partículas chegam a morrer
        for line in want:
            if line.startswith("eventos"):
                seen |= {e.rstrip("0123456789:,-+") for e in line.split()}
        return {"seen": seen, "changed": len({line for line in want if line.startswith("tarefas")}) > 1,
                "followed": len({line for line in want if line.startswith("D_006BC8F0 ")}) > 1,
                "lit": splash and port_world.lit(base.machine.ram),
                "lights": world.ran, "taken": world.taken, "outside": world.outside,
                "particles": world.particles.done, "models": world.models.ran, "ground": world.ground.ran, "hud": hud.ran, "draw": draw.ran, "effects": effects.code, "floor": floor.code, "chart": chart.code, "misc": misc.code,
                "skipped": routes.skipped(), "late": routes.late(), "select": select.code, "flash": flash.code}

    def test_frames_match_the_original_code(self):
        if self.elf is None:
            self.skipTest("sem o executável do jogo em local-data/target")
        covered = self.run_all("random_frames", [(seed,) for seed in range(ALL_SEEDS)])
        total = lambda name: sum(stats[name] for stats in covered)
        seen = set().union(*(stats["seen"] for stats in covered))
        self.assertLessEqual({"u", "x", "d", "r", "t", "m", "cena", "motor", "escuro", "cartao?",
                              "cartao!", "som", "textura", "ambiente", "luzes",
                              "gs", "ceu", "ceu-fecha"}, seen)
        self.assertGreater(total("changed"), 5, "a lista de tarefas quase não mudou no meio dos quadros")
        self.assertGreater(total("followed"), 10, "a câmera quase não se mexeu")
        self.assertGreater(total("lit"), 0, "nenhum respingo acendeu a água")
        # As luzes pulsantes: os cinco modos (e um que não existe), o brilho, a troca de dono e a lista de fora do mapa.
        self.assertLessEqual({0, 1, 2, 3, 4, 5, "brilho", "luz mudou"}, set().union(*(s["lights"] for s in covered)))
        self.assertGreater(total("taken"), 0, "nenhuma luz tomou a vaga de outra")
        self.assertGreater(total("outside"), 0, "nenhuma luz caiu fora do mapa")
        self.assertLessEqual({"mapa", "respingo", "morreu", "tipo novo", "tipo livre", "sem blocos", "bloco devolvido",
                              "relógio deu a volta", "espaço fechado"}, set().union(*(s["particles"] for s in covered)))
        self.assertLessEqual(port_models.COVERED, set().union(*(s["models"] for s in covered)))
        self.assertLessEqual({"chão", "sem chão"}, set().union(*(s["ground"] for s in covered)))
        self.assertLessEqual(port_hud.COVERED, set().union(*(s["hud"] for s in covered)))
        self.assertLessEqual(port_hud_draw.COVERED, set().union(*(s["draw"] for s in covered)))
        self.assertEqual(port_particle_draw.missing(self.elf, set().union(*(s["effects"] for s in covered))), [],
                         "instruções do desenho das partículas que nenhum caso rodou")
        self.assertEqual(port_floor.missing(self.elf, set().union(*(s["floor"] for s in covered))), [],
                         "instruções do desenho do chão que nenhum caso rodou")
        self.assertEqual(port_automap.missing(self.elf, set().union(*(s["chart"] for s in covered))), [],
                         "instruções do mapa da fase que nenhum caso rodou")
        self.assertEqual([at for at in port_character_select.missing(self.elf, set().union(*(s["select"] for s in covered))) if at > "0x00110318"], [],
                         "instruções da escolha de personagem que nenhum caso rodou")
        self.assertEqual(port_flash_draw.missing(self.elf, set().union(*(s["flash"] for s in covered))), [],
                         "instruções do desenho dos filmes que nenhum caso rodou")
        self.assertGreater(total("skipped"), 10, "a fila de rotas quase nunca andou")
        self.assertGreater(total("late"), 2, "a fila de rotas quase nunca ficou para depois por falta de tempo")
        self.assertEqual(port_misc_sync.missing(self.elf, set().union(*(s["misc"] for s in covered))), [],
                         "instruções da gameMiscSync que nenhum caso rodou")

    def savestate_frames(self, number, steps):
        blocks, original_code = self.camera_blocks(), self.elf
        ram = bytearray(p2s_reader.Savestate([*objects.SAVESTATES, *EXTRA][number]).ee_ram())
        for patched in (camera.ASPECT, port_particle_draw.ASPECT):
            ram[slice(*patched)] = original_code[slice(*patched)]
        word = lambda a: struct.unpack_from("<I", ram, a)[0]
        saved = [struct.unpack_from("<IiIi", ram, TASKS + 16 * i) for i in range(word(TASK_COUNT))]
        markers = [t[0] for t in saved if t[0] not in PORTED]
        order = [*PORTED, *markers]
        case, addresses, nodes = objects.saved_case(ram)
        case.cost = 2  # os pacotes do jogo sempre deixam o buffer alinhado em 16 bytes
        loop = random_loop(random.Random(number), steps)
        loop.slots = script.saved_slots(ram)
        loop.tasks = [(order.index(function), priority, flags) for function, priority, _, flags in saved]
        copy = bytearray(ram)
        data = put_random_controls(copy, random.Random(number))
        water = water_text(copy)
        word_in = lambda a: struct.unpack_from("<I", copy, a)[0]
        camera_at = word_in(camera.CAMERA_POINTER)
        # O jogo aponta para o buffer de desenho pelo espelho sem cache (0x30000000), que o interpretador não tem. Aqui os
        # quadros se somam no mesmo buffer, e um só não basta: o caso começa no primeiro dos dois, que são vizinhos.
        self.assertIn(word_in(objects.BUFFER) & 0x01FFFFFF, DRAW_BUFFERS)
        struct.pack_into("<I", copy, objects.BUFFER, DRAW_BUFFERS[0])
        numbers = {address: i for i, address in enumerate(addresses, 1)}
        # Vagas sem herói e o ponteiro velho do ator da câmera: nulos dos dois lados.
        for slot in (*HERO_SLOTS, camera_at + camera.ACTOR_FIELD):
            actor = word_in(slot)
            if actor not in numbers:
                struct.pack_into("<I", copy, slot, 0)
                continue
            table = word_in(actor)
            self.assertEqual((word_in(table + 8 + 4), word_in(table + 56 + 4)),
                             (HERO_POSITION, HERO_HEIGHT), "herói de outra classe")
            case.objects[numbers[actor] - 1][:3] = struct.unpack_from("<3I", copy, actor + 0x38)
        base = objects.Original(copy, case, addresses, nodes)
        world, hud = port_world.World(copy), port_hud.Hud(copy)
        draw = port_hud_draw.HudDraw(copy, self.hud_globals(), numbers)
        chart = port_automap.AutoMap(copy, addresses, objects.reaches(copy, case, addresses))
        effects, floor = port_particle_draw.Effects(copy, saved=True, more=[*chart.textures, word_in(0x003FAC20)]), port_floor.Floor(copy)
        misc, routes = port_misc_sync.MiscSync(copy, screen=number % 2), port_paths.PathTask(copy)
        select = port_character_select.CharacterSelect(copy)
        flash = port_flash_draw.FlashDraw(copy, draw, world, numbers)
        original = Original(base, loop, data, markers, 1, blocks, world, hud, draw, effects, floor, chart, misc, routes, select, flash)
        state = step_end_values(copy, 1) + control_values(copy, data)
        state.append(camera_case(copy, blocks, camera_at, addresses, camera.saved_paths(copy)))
        state += [world.text(), hud.text(), draw.text(), effects.text(), floor.text(), chart.text(), misc.text(), routes.text(), select.text(), flash.text()]
        # Os quadros se somam no buffer de desenho, e um filme ocupa muito dele.
        want = self.compare(case, loop, original, water, state, 8 if flash.shown else 30)
        events = [line for line in want if line.startswith("eventos")]
        return {"moved": len({line for line in want if line.startswith("D_006BC8F0 ")}) > 1,
                "drawn": sum(line.count(" gs") for line in events), "lakes": sum(line.count(" gs3,") for line in events),
                "drops": len({line.split()[1] for line in want if line.startswith("agua")}) > 1, "lights": world.ran,
                "particles": world.particles.done, "windows": sum(line.count(" janela10:") for line in events),
                "swooshes": effects.loads[port_particle_draw.VU], "frames": 8 if flash.shown else 30, "drawing": int(case.draw != 0), "floor": floor.drawn(), "chart": chart.drawn(),
                "pauses": sum(line.count(" flash-abre") for line in events), "resumes": sum(line.count(" flash-fecha") for line in events),
                "screens": sum(line.count(" tela") for line in events),
                "closed": sum(line.count(" janela1:") for line in events)}

    def ground_points(self, number):
        """A altura do terreno em pontos do mapa de um savestate (a colisão da fase) ou, de -1 para baixo, inventado."""
        rng = random.Random(number)
        if number < 0:
            ram, at = bytearray(self.elf), port_world.MAP
            port_ground.put_random_ground(ram, rng, at, [rng.uniform(-3000, 3000) for _ in range(3)])
        else:
            ram = bytearray(p2s_reader.Savestate(objects.SAVESTATES[number]).ee_ram())
            at = struct.unpack_from("<I", ram, port_world.MAP_POINTER)[0]
        ground = port_ground.Ground(ram, at)
        points = ground.points(rng, 150)
        text = ground.text() + [len(points), *(v for p in points for v in struct.unpack("<4i", struct.pack("<4f", *p)))]
        want = [str(h) for h in ground.heights(ee_interp.Machine(ram), points, GP)] + [ground.state()]
        got = self.native("ground", " ".join(map(str, text)))
        self.assertEqual(got, want)
        return {"ground": len(set(want))}

    def test_ground_of_invented_maps(self):
        if self.elf is None:
            self.skipTest("sem o executável do jogo em local-data/target")
        self.assertGreater(sum(s["ground"] for s in self.run_all("ground_points", [(-i,) for i in range(1, 25)])), 500)

    def test_ground_of_savestates(self):
        if self.elf is None or not objects.SAVESTATES:
            self.skipTest("sem o executável ou sem savestates em local-data")
        covered = self.run_all("ground_points", [(i,) for i in range(len(objects.SAVESTATES))])
        self.assertGreater(sum(s["ground"] for s in covered), 200, "quase todas as alturas são iguais")

    def pose_steps(self, number):
        """As poses dos personagens de um savestate ou, de -1 para baixo, inventadas."""
        rng = random.Random(number)
        ram = bytearray(self.elf if number < 0 else p2s_reader.Savestate(objects.SAVESTATES[number]).ee_ram())
        blends = port_poses.put_random_blends(ram, rng) if number < 0 else port_poses.saved_blends(ram)
        poses = port_poses.Poses(ram, blends)
        steps = poses.random_steps(rng, 24 if number < 0 else 4 * len(blends), number < 0)
        want = poses.run(ee_interp.Machine(ram), steps, GP)
        got = self.native("pose", " ".join(map(str, poses.text(steps))))
        for i, (a, b) in enumerate(zip(got, want)):
            self.assertEqual(a, b, f"passo {i // 3}")
        self.assertEqual(len(got), len(want))
        return {"poses": poses.ran}

    def test_invented_poses(self):
        if self.elf is None:
            self.skipTest("sem o executável do jogo em local-data/target")
        covered = self.run_all("pose_steps", [(-i,) for i in range(1, 41)])
        self.assertLessEqual(port_poses.COVERED, set().union(*(s["poses"] for s in covered)))

    def test_poses_of_savestates(self):
        if self.elf is None or not objects.SAVESTATES:
            self.skipTest("sem o executável ou sem savestates em local-data")
        covered = self.run_all("pose_steps", [(i,) for i in range(len(objects.SAVESTATES))])
        self.assertLessEqual({"buffer da fila", "uma camada", "várias camadas", "64 ossos", "chaves andaram",
                              "chaves recomeçaram"}, set().union(*(s["poses"] for s in covered)))

    def path_steps(self, number):
        """Pedidos de caminho sobre uma grade inventada ou, de -1 para baixo, a de um savestate."""
        rng = random.Random(number)
        ram = bytearray(self.elf if number >= 0 else p2s_reader.Savestate([*objects.SAVESTATES, *EXTRA][-number - 1]).ee_ram())
        paths = port_paths.Paths(ram, rng, number if number >= 0 else None, watched=number >= 0)
        steps, want = [], [(-1, paths.before)]
        for step in range(port_paths.STEPS):
            steps.append(paths.random_step(step))
            want += [(step, line) for line in paths.play(*steps[-1])]
        got = self.native("caminhos", paths.text(steps))
        for a, (step, b) in zip(got, want):
            self.assertEqual(a, b, f"passo {step}")
        self.assertEqual(len(got), len(want))
        return {"paths": paths.code, "walks": sum(line.count(" anda") for _, line in want), "long": sum(line.count(",") > 9 for _, line in want if line.startswith("eventos"))}

    def test_character_spin(self):
        if self.elf is None:
            self.skipTest("sem o executável do jogo em local-data/target")
        text, want, code = port_character_select.spins(self.elf, 300, GP)
        self.assertEqual(self.native("escolha", text), want)
        self.assertEqual([at for at in port_character_select.missing(self.elf, code) if at < "0x00110318"], port_character_select.OPENING)

    def test_doubles(self):
        """As contas em double da busca de caminhos, que o console faz por software."""
        if self.elf is None:
            self.skipTest("sem o executável do jogo em local-data/target")
        rng, machine = random.Random(1), ee_interp.Machine(bytearray(self.elf))
        pairs = [(float(n), .5) for n in (0, 1, 2, 576, 1152, 2880)]
        pairs += [(rng.uniform(0, 10.0 ** rng.randrange(1, 12)), rng.uniform(-1e6, 1e6)) for _ in range(300)]
        text, want = [len(pairs)], []
        for pair in pairs:
            words = struct.unpack("<4i", struct.pack("<2d", *pair))
            text += words
            line = []
            for function, values in ((0x0036DC90, pair[:1]), (0x00344F40, pair), (0x00345630, pair[1:])):
                line.append(port_paths.call_double(machine, function, *values))
            want.append(f"{line[0]:016x} {line[1]:016x} {ee_interp.signed(line[2], 32)}")
        self.assertEqual(self.native("doubles", " ".join(map(str, text))), want)

    def test_invented_paths(self):
        if self.elf is None:
            self.skipTest("sem o executável do jogo em local-data/target")
        covered = self.run_all("path_steps", [(i,) for i in range(port_paths.SEEDS)])
        self.assertEqual(port_paths.missing(self.elf, set().union(*(s["paths"] for s in covered))), [], "instruções dos caminhos que nenhum caso rodou")

    def test_paths_of_savestates(self):
        if self.elf is None or not objects.SAVESTATES:
            self.skipTest("sem o executável ou sem savestates em local-data")
        covered = self.run_all("path_steps", [(-1 - i,) for i in range(len(objects.SAVESTATES) + len(EXTRA))])
        self.assertGreater(sum(s["long"] for s in covered), 20, "quase nenhum caminho ficou pronto nas fases")

    def test_savestates(self):
        if self.elf is None or not objects.SAVESTATES:
            self.skipTest("sem o executável ou sem savestates em local-data")
        covered = self.run_all("savestate_frames", [(i, steps) for i in range(len(objects.SAVESTATES)) for steps in (1, 2)])
        local = len(objects.SAVESTATES)
        covered += self.run_all("savestate_frames", [(local + i, 1) for i in range(len(EXTRA))])
        total = lambda name: sum(stats[name] for stats in covered)
        self.assertGreater(total("drops"), 0, "nenhum savestate pingou gotas")
        self.assertGreater(total("moved"), 0, "a câmera não se mexeu em nenhum savestate")
        self.assertGreater(total("drawn"), 0, "nenhum savestate montou pacotes do cenário")
        self.assertGreater(total("lakes"), 0, "nenhum savestate desenhou água")
        self.assertGreater(total("windows"), 0, "nenhum savestate atualizou uma janela da HUD")
        self.assertGreater(total("closed"), 0, "nenhum savestate fechou uma janela da HUD")
        for stats in covered:  # na abertura, o jogo está com o desenho desligado
            self.assertEqual(stats["swooshes"], stats["frames"] * stats["drawing"], "as partículas não foram desenhadas em todo quadro")
        self.assertGreater(total("drawing"), 20, "quase nenhum savestate tem o desenho das partículas")
        self.assertGreater(total("floor"), 0, "nenhum savestate desenhou os sprites do chão")
        self.assertGreater(total("chart"), 0, "nenhum savestate desenhou o mapa da fase")
        self.assertGreater(total("pauses"), 0, "nenhum savestate abriu a pausa")
        self.assertGreater(total("screens"), 0, "nenhum savestate rodou a segunda tela")
        self.assertLessEqual({1, "brilho", "luz mudou"}, set().union(*(s["lights"] for s in covered)),
                             "nenhum savestate rodou as luzes pulsantes")
        # Os tipos das fases já estão em uso nos savestates: vaga nova, só nos casos inventados.
        self.assertLessEqual({"mapa", "morreu", "bloco devolvido"},
                             set().union(*(s["particles"] for s in covered)), "nenhum savestate soltou partículas")


if __name__ == "__main__":
    unittest.main()
