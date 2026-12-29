"""Câmera do port (camera_tool) contra o código original, executado por tests/ee_interp.py.

A matemática é comparada número a número. Nos quadros, os dois lados recebem os mesmos blocos de memória (globais
e a estrutura da câmera), os mesmos heróis e caminhos falsos, e têm de terminar cada quadro com os mesmos bytes.
"""
import math
import random
import struct
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tests"))
import build_port  # noqa: E402
import ee_interp  # noqa: E402
import p2s_reader  # noqa: E402
import test_port_objects as objects  # noqa: E402

TASK, GP = 0x0015F5F8, 0  # FUN_0015f5f8; GP é lido do ELF
CAMERA_SIZE, CAMERA_POINTER, ACTOR_FIELD, PLAYERS = 0xD50, 0x003FABF8, 0x114, 0x006C2D60
CAMERA, VTABLE, ACTORS, PATHS = 0x01800000, 0x01810000, 0x01820000, 0x01830000
POSITION, HEIGHT = 0x01840000, 0x01840010
ACTOR_COUNT, ACTOR_SIZE = 6, 0x60
# Modos da câmera (+0x34): 1 segue os heróis, 2 a 6 e 11 são cenas e transições, 7 é o giro pelo segundo controle.
STATES = (1, 1, 1, 1, 2, 3, 4, 5, 6, 7, 11)
# Os savestates locais rodaram com o patch de tela larga do emulador, que troca a proporção em FUN_001bbe20
# (0,4667 por 0,6222). O port usa a do jogo: as duas instruções voltam a ser as do executável.
ASPECT = (0x001BBE70, 0x001BBE78)
MATH = ((0, 0x0036E610), (1, 0x0036DDA0), (2, 0x0036DEA0), (3, 0x0036E108))  # sqrtf, acosf, atan2f, powf


def bits(value):
    return struct.unpack("<I", struct.pack("<f", value))[0]


def elf_gp():
    """$gp do jogo: crt0 o carrega com lui/addiu; é o valor que o ELF guarda em .reginfo."""
    data = ee_interp.ELF.read_bytes()
    offset, count = struct.unpack_from("<I", data, 32)[0], struct.unpack_from("<H", data, 48)[0]
    for i in range(count):
        kind, _, _, at = struct.unpack_from("<4I", data, offset + 40 * i + 4)
        if kind == 0x70000006:
            return struct.unpack_from("<I", data, at + 20)[0]
    raise AssertionError("ELF sem .reginfo")


def unit(rng):
    while True:
        v = [rng.uniform(-1, 1) for _ in range(3)]
        length = math.sqrt(sum(x * x for x in v))
        if 0.1 < length <= 1:
            return [x / length for x in v]


def cross(a, b):
    return [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]


def floats(*values):
    return struct.pack(f"<{len(values)}f", *values)


def put_pads(ram, rng):
    """Os dois controles que a câmera lê (D_005ECA50) e a cópia resumida (D_005ECA28)."""
    for i in range(4):
        at = 0x005ECA50 + 0x38 * i
        buttons = [rng.choice((0, 0, 0x200, 0x400, 0x800, 0x200 | 0x400, rng.getrandbits(16))) for _ in range(3)]
        stick = [rng.choice((0.0, 0.0, 1.0, -1.0, rng.uniform(-1, 1), rng.uniform(-0.1, 0.1))) for _ in range(4)]
        struct.pack_into("<3i4f", ram, at + 0xC, *buttons, *stick)
    for i in range(2):
        struct.pack_into("<I4f", ram, 0x005ECA28 + 20 * i, rng.choice((0, 0x1000, 0x4000, rng.getrandbits(16))),
                         *(rng.uniform(-1, 1) for _ in range(4)))


def put_camera(rng, state):
    camera = bytearray(CAMERA_SIZE)

    def put(offset, form, *values):
        struct.pack_into("<" + form, camera, offset, *values)

    def point(offset, spread=800.0, height=100.0):
        put(offset, "3f", rng.uniform(-spread, spread), rng.uniform(-spread, spread), rng.uniform(-height, height))

    def angle(offset):
        put(offset, "h", rng.randrange(-0x8000, 0x8000))

    point(0x18)
    point(0x24)
    put(0x34, "3i", state, rng.choice((0, 0, 0, 1, -1)), rng.randrange(-300, 301))
    put(0x40, "8i", rng.randrange(2), rng.randrange(2), rng.choice((0, 0, 0, 1)), rng.choice((0, 0, 1)),
        rng.randrange(3), rng.randrange(3), rng.randrange(2), rng.randrange(2))
    angle(0x64)
    put(0x66, "h", rng.randrange(0, 0x4000))
    put(0x68, "3h", *(rng.randrange(0x800, 0x3000) for _ in range(3)))
    put(0x6E, "h", rng.randrange(0, 0x4000))
    angle(0x78)
    put(0x7C, "3f", rng.uniform(100, 900), rng.random(), rng.random())
    put(0x88, "3f", rng.uniform(-100, 100), rng.choice((0.0, 0.0, 0.0, 0.04)), rng.random())
    put(0x94, "f", rng.choice((-1.0, rng.uniform(-100, 100))))
    put(0xA0, "6f", *(rng.uniform(200, 900) for _ in range(6)))
    put(0xB8, "4f", rng.choice((0.0, rng.random(), 0.0005)), rng.random(), rng.random(), rng.random())
    put(0xCC, "3f", *(rng.uniform(10, 200) for _ in range(3)))
    put(0xD8, "3f", *(rng.uniform(-200, -10) for _ in range(3)))
    put(0xEC, "f", rng.uniform(-50, 150))
    put(0xF0, "2b", rng.randrange(2), rng.choice((-1, 0, 1)))
    put(0xF8, "i", rng.choice((0, 0, 1)))
    angle(0xFC)
    point(0x100)
    put(0x10C, "i", rng.randrange(-200, 201))
    put(0x110, "f", rng.uniform(50, 400))
    put(ACTOR_FIELD, "i", rng.randrange(1, 5))
    put(0x118, "3i", rng.randrange(2), rng.choice((0, 0, 1)), rng.randrange(2))
    put(0x124, "f", rng.random())
    put(0x128, "4f", rng.choice((rng.random(), 0.99, 0.0)), rng.uniform(0.001, 0.05), rng.random(), rng.random())
    for offset in (0x138, 0x13A, 0x13C, 0x13E, 0x140, 0x142):
        angle(offset)
    put(0x148, "f", rng.uniform(100, 900))
    put(0x14C, "4b", rng.choice((1, 2, 3)), rng.randrange(8), rng.choice((0, 0, 1, 2)), rng.choice((0, 0, 0, 2)))
    put(0x150, "b", rng.randrange(3))
    point(0x154)
    for offset in (0x160, 0x16C):
        point(offset, 200.0)
    point(0x178)
    point(0x184)
    for i in range(8):
        at = 0x190 + 0x28 * i
        point(at)
        low = rng.randrange(-0x2000, 0x2000)
        put(at + 0xC, "3h", low, low + rng.randrange(0, 0x3000), rng.randrange(-0x8000, 0x8000))
        put(at + 0x12, "3bB", *(rng.randrange(-20, 21) for _ in range(3)), rng.randrange(8))
        camera[at + 0x16:at + 0x1C] = rng.choice((b"porta\0", b"Porta\0", b"saida\0"))
    put(0xD48, "2b", rng.randrange(9), rng.randrange(8))
    if state in (4, 11) or rng.random() < 0.2:  # perto do destino: os dois lados terminam a transição
        camera[0x184:0x190] = camera[0x178:0x184]
    return camera


def paths_text(paths):
    """Os caminhos como read_paths os lê."""
    out = [str(len(paths))]
    for name, closed, points in paths:
        out.append(" ".join(map(str, (name, len(points), closed, *(bits(v) for p in points for v in p)))))
    return "\n".join(out)


def saved_paths(ram):
    word = lambda a: struct.unpack_from("<I", ram, a)[0]
    paths = []
    for i in range(word(0x003F7850)):
        at = word(0x00575530 + 4 * i)
        name, count, closed, points = word(at), word(at + 4), word(at + 8), word(at + 0x14)
        paths.append((bytes(ram[name:ram.index(0, name)]).decode("latin-1"), closed,
                      [struct.unpack_from("<2f", ram, points + 0x40 * j) for j in range(count)]))
    return paths


def put_paths(ram, paths):
    for i, (name, closed, points) in enumerate(paths):
        at = PATHS + 0x1000 * i
        struct.pack_into("<I", ram, 0x00575530 + 4 * i, at)
        struct.pack_into("<3i", ram, at, at + 0x40, len(points), closed)
        struct.pack_into("<I", ram, at + 0x14, at + 0x80)
        ram[at + 0x40:at + 0x40 + len(name) + 1] = name.encode() + b"\0"
        for j, point in enumerate(points):
            ram[at + 0x80 + 0x40 * j:at + 0x88 + 0x40 * j] = floats(*point)


class World:
    """Um caso: os blocos de memória, a câmera, os atores e os caminhos, iguais para os dois lados."""

    def __init__(self, rng, blocks, state):
        self.ram = ee_interp.load_elf()
        ram = self.ram

        def put(address, form, *values):
            struct.pack_into("<" + form, ram, address, *values)

        def word(name, *values):
            put(int(name, 16), f"{len(values)}i", *values)

        def byte(name, *values):
            put(int(name, 16), f"{len(values)}b", *values)

        def rarely(value=1):
            return value if rng.random() < 0.04 else 0

        word("3F6DF8", rng.choice((0, 0, 1)))
        word("3F6DFC", rng.randrange(2))
        word("3F6ECC", rarely())
        word("3F6ED0", rng.choice((0, 0, 10)))
        word("3F7278", rng.randrange(1 << 31))
        word("3F72D0", rng.randrange(0x81))
        word("3F7368", 0 if rarely() else 1)
        word("3F736C", rng.randrange(100000))
        word("3F7370", rng.randrange(100000))
        word("3F786C", rarely())
        word("3F7870", rarely())
        word("3F7874", rng.choice((0, 0, 0, 5)))
        byte("3F78C8", rarely())
        byte("3F798C", rarely())
        byte("3F7D52", rarely())
        word("3F7F30", rng.randrange(2))
        byte("3F8540", rng.choice((0, 0, 1, 2, 3)))
        put(0x003F8594, "f", rng.choice((1024.0, rng.uniform(400, 1400))))
        byte("3F9EB0", 1, 1)
        word("3FAA60", rarely(0x2000000))
        word("3FAB24", rarely())
        put(0x003FABAC, "f", rng.uniform(0.2, 2.0))
        players = rng.choice((0, 1, 1, 2, 2, 2))
        word("3FABCC", players)
        word("3FABE0", *rng.sample(range(4), 2))
        word("3FABE8", *rng.sample(range(4), 2))
        word("3FABF0", players)
        word("3FABF4", players)
        word("3FAC00", rng.randrange(2))
        word("3FAC04", rng.randrange(2))
        put(0x003FAC08, "f", rng.choice((0.0, 0.0, rng.uniform(0, 8))))
        word("3FAC34", 0 if rarely() else 1)
        word("3FAC48", rarely())
        word("3FAD08", rarely(0x200), rarely(0x400))
        byte("3FAE29", rng.randrange(2))
        put(0x003FB194, "f", rng.uniform(-100, 100))
        byte("3FB1C8", 0, 1, 0, 1)
        for row in (0x00575A38, 0x00575A78):
            put(row, "16i", *(rng.choice((0, 0, rng.randrange(1, 200))) for _ in range(16)))
        forward = unit(rng)
        right = cross(forward, unit(rng))
        right = [x / math.sqrt(sum(v * v for v in right)) for x in right]
        up = cross(forward, right)
        for i in range(3):  # 3 x 3 por colunas (direita, cima, frente) e a posição
            put(0x006BC800 + 12 * i, "3f", right[i], up[i], forward[i])
        put(0x006BC824, "3f", *(rng.uniform(-500, 500) for _ in range(3)))
        put(0x006BC8F0, "3f", rng.uniform(-800, 800), rng.uniform(-800, 800), rng.uniform(-100, 100))
        for normals in (0x006BEFC0, 0x006BF068):
            for i in range(6):
                put(normals + 12 * i, "3f", *unit(rng))
        for i in range(4):
            at = PLAYERS + 0xB8 * i
            put(at + 0xC, "f", rng.choice((1.0, 1.0, 1.0, 0.0)))
            put(at + 0x6C, "i", i + 1)
        put_pads(ram, rng)

        self.camera = put_camera(rng, state)
        self.actors = []
        spread = rng.choice((50.0, 400.0, 2000.0))
        for i in range(ACTOR_COUNT):
            flags = 0x10000000 if rarely() else rng.getrandbits(16)
            self.actors.append((rng.randrange(-0x8000, 0x8000), flags,
                                [rng.uniform(-spread, spread), rng.uniform(-spread, spread), rng.uniform(0, 100)],
                                rng.uniform(20, 150)))
        self.paths = []
        for _ in range(rng.randrange(4)):
            points = [(rng.uniform(-900, 900), rng.uniform(-900, 900)) for _ in range(rng.randrange(2, 6))]
            self.paths.append((rng.choice(("Cambar", "cambar", "outro")), rng.randrange(2), points))
        word("3F7850", len(self.paths))
        self.blocks = blocks

    def text(self):
        """O caso como camera_tool o lê, sem a parte de cada quadro."""
        out = [f"{name} {self.ram[int(name[2:], 16):int(name[2:], 16) + size].hex()}" for name, size in self.blocks]
        out.append(self.camera.hex())
        for angle, flags, position, height in self.actors:
            out.append(" ".join(map(str, (angle, flags & 0xFFFFFFFF, flags >> 32, *map(bits, position),
                                          bits(height)))))
        out.append(paths_text(self.paths))
        return "\n".join(out)

    def frame_text(self, frame_counter):
        ram = self.ram
        return f"{ram[0x005ECA50:0x005ECA50 + 224].hex()} {ram[0x005ECA28:0x005ECA28 + 40].hex()} {frame_counter}"


class SavedWorld(World):
    """O caso tirado de um savestate: a câmera, as globais e os caminhos são os do jogo; cada ator vira um falso
    com a posição e a altura que os métodos dele devolvem."""

    def __init__(self, ram, blocks, gp):
        self.ram, self.blocks = ram, blocks

        def word(address):
            return struct.unpack_from("<I", ram, address)[0]

        camera = word(CAMERA_POINTER)
        self.camera = bytearray(ram[camera:camera + CAMERA_SIZE])
        machine, self.actors, numbers = ee_interp.Machine(ram), [], {0: 0}

        def pointer(address):
            return 0x100000 <= address < len(ram) and address % 4 == 0

        def alive(actor):
            """Falso para vaga sem herói e para o ponteiro velho de um ator já liberado."""
            if not pointer(actor) or not pointer(word(actor)):
                return False
            return all(0x100000 <= word(word(actor) + 8 * slot + 4) < 0x400000 for slot in (1, 7))

        def number(actor):
            if not alive(actor):
                return 0
            if actor not in numbers:
                table = word(actor)
                values = []
                for slot in (1, 7):  # posição (devolve um ponteiro) e altura (devolve um float)
                    delta, _, function = struct.unpack_from("<hhI", ram, table + 8 * slot)
                    result = machine.call(function, actor + delta, gp=gp) & 0xFFFFFFFF
                    values.append(list(struct.unpack_from("<3f", ram, result)) if slot == 1
                                  else struct.unpack("<f", struct.pack("<I", machine.f0))[0])
                self.actors.append((struct.unpack_from("<h", ram, actor + 4)[0],
                                    struct.unpack_from("<Q", ram, actor + 0x50)[0], *values))
                numbers[actor] = len(self.actors)
            return numbers[actor]

        field = struct.unpack_from("<I", self.camera, ACTOR_FIELD)[0]
        struct.pack_into("<I", self.camera, ACTOR_FIELD, number(field))
        for i in range(4):
            at = PLAYERS + 0xB8 * i + 0x6C
            struct.pack_into("<I", ram, at, number(word(at)))
        self.actors += [(0, 0, [0.0, 0.0, 0.0], 0.0)] * (ACTOR_COUNT - len(self.actors))
        self.paths = saved_paths(ram)


class Original:
    """A tarefa no código do jogo, com a memória de um caso."""

    def __init__(self, world, gp):
        self.world, self.gp, self.log = world, gp, ""
        ram = world.ram
        ram[CAMERA:CAMERA + CAMERA_SIZE] = world.camera
        struct.pack_into("<I", ram, CAMERA_POINTER, CAMERA)
        for slot, function in ((1, POSITION), (7, HEIGHT)):
            struct.pack_into("<hhI", ram, VTABLE + 8 * slot, 0, 0, function)
        for i, (angle, flags, position, height) in enumerate(world.actors):
            at = ACTORS + ACTOR_SIZE * i
            struct.pack_into("<Ih", ram, at, VTABLE, angle)
            struct.pack_into("<Q", ram, at + 0x50, flags)
            ram[at + 0x20:at + 0x30] = floats(*position, height)
        put_paths(ram, world.paths)
        self.pointers(self.to_address)
        self.machine = ee_interp.Machine(ram)
        self.machine.hooks = {
            POSITION: lambda this, *_: this + 0x20,
            HEIGHT: self.height,
            0x00374BEC: self.memset,
            0x001B0AC8: self.darken,
            0x0034B2F0: self.motor,
            0x0010A8F8: lambda *_: self.note(" camera-livre"),
            0x0015F3A0: lambda index, *_: self.note(f" texto{index}"),
        }

    def note(self, text):
        self.log += text

    def height(self, this, *_):
        self.machine.fregs[0] = self.machine.word(this + 0x2C)

    def memset(self, to, value, size, *_):
        memory, at = (self.machine.pad, to - ee_interp.SCRATCHPAD) if to >= ee_interp.SCRATCHPAD \
            else (self.world.ram, to)
        memory[at:at + size] = bytes((value & 0xFF,)) * size
        return to

    def darken(self, x, y, width, height, *_):
        layer, colour = self.machine.registers[8] & 0xFFFFFFFF, self.machine.registers[9] & 0xFFFFFFFF
        values = [ee_interp.signed(v, 32) for v in (x, y, width, height, layer)]
        self.note(" escuro" + ",".join(map(str, (*values, colour))))

    def motor(self, port, slot, data, *_):
        self.note(f" motor{port}:{slot},{self.world.ram[data]},{self.world.ram[data + 1]}")
        return 1

    def pointers(self, convert):
        for at in [CAMERA + ACTOR_FIELD] + [PLAYERS + 0x6C + 0xB8 * i for i in range(4)]:
            struct.pack_into("<I", self.world.ram, at, convert(struct.unpack_from("<I", self.world.ram, at)[0]))

    @staticmethod
    def to_address(index):
        return ACTORS + ACTOR_SIZE * (index - 1) if index else 0

    @staticmethod
    def to_index(address):
        return (address - ACTORS) // ACTOR_SIZE + 1 if address else 0

    def frame(self, counter):
        """Roda um quadro e devolve o registro e os blocos, com os ponteiros como número de ator."""
        self.log = ""
        struct.pack_into("<i", self.world.ram, 0x003F736C, counter)
        self.machine.call(TASK, gp=self.gp)
        self.pointers(self.to_index)
        ram = self.world.ram
        state = {name: bytes(ram[int(name[2:], 16):int(name[2:], 16) + size]) for name, size in self.world.blocks}
        state["camera"] = bytes(ram[CAMERA:CAMERA + CAMERA_SIZE])
        self.pointers(self.to_address)
        return self.log, state


@unittest.skipUnless(build_port.compiler(), "zig não está no PATH")
class CameraTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tool = build_port.build_tool("camera_tool")

    def native(self, command, text=""):
        result = subprocess.run([str(self.tool), command], input=text, capture_output=True, text=True, timeout=600)
        self.assertEqual(result.returncode, 0, result.stdout[-2000:] + result.stderr)
        return result.stdout

    def test_selftest(self):
        self.assertIn("resultado: ok", self.native("selftest"))

    def run_case(self, world, rng, frames, gp, pads=put_pads):
        header, expected, inputs = world.text(), [], []  # antes de o original pôr endereços nos ponteiros
        original = Original(world, gp)
        counter = rng.randrange(100000)
        for frame in range(frames):
            if frame:
                pads(world.ram, rng)
            inputs.append(world.frame_text(counter + frame))
            expected.append(original.frame(counter + frame))
        output = self.native("run", f"{frames}\n{header}\n" + "\n".join(inputs) + "\n").splitlines()
        width = len(world.blocks) + 2
        self.assertEqual(len(output), width * frames)
        for frame, (log, state) in enumerate(expected):
            lines = output[width * frame:width * (frame + 1)]
            self.assertEqual(lines[0], f"quadro {frame}{log}")
            for line in lines[1:]:
                name, value = line.split()
                value = bytes.fromhex(value)
                if value != state[name]:
                    differences = [(hex(i), state[name][i:i + 4].hex(), value[i:i + 4].hex())
                                   for i in range(0, len(value), 4) if value[i:i + 4] != state[name][i:i + 4]]
                    self.fail(f"quadro {frame}, {name}: {len(differences)} palavras (posição, original, port) "
                              f"{differences[:8]}")
        return expected

    def block_list(self):
        return [(name, int(size)) for name, size in (line.split() for line in self.native("blocks").splitlines())]

    @unittest.skipUnless(ee_interp.ELF.is_file(), "sem o executável local")
    def test_frames_match_the_original_code(self):
        blocks, gp = self.block_list(), elf_gp()
        seen = set()
        for seed in range(330):
            state = STATES[seed % len(STATES)]
            rng = random.Random(seed)
            with self.subTest(seed=seed, state=state):
                for log, after in self.run_case(World(rng, blocks, state), rng, 4, gp):
                    seen.update(word.rstrip("0123456789,:-") for word in log.split())
                    mode = struct.unpack_from("<i", after["camera"], 0x34)[0]
                    if mode != state:
                        seen.add(f"{state}>{mode}")
        for expected in ("escuro", "motor", "4>1", "5>1", "6>1"):
            self.assertIn(expected, seen, "os casos não passaram por este caminho")

    @unittest.skipUnless(ee_interp.ELF.is_file(), "sem o executável local")
    def test_math_matches_the_original_code(self):
        rng = random.Random(4)
        edges = [0.0, -0.0, 1.0, -1.0, 0.5, -0.5, 2.0, 0.95, 0.93, 1.0000001, -1.0000001, 1e-9, 1e9, 3.0]

        def number(low, high):
            choice = rng.randrange(6)
            if choice == 0:
                return rng.choice(edges)
            if choice == 1:
                return rng.uniform(-1, 1) * 10.0 ** rng.randrange(-8, 9)
            return rng.uniform(low, high)

        cases = []
        for _ in range(1500):
            cases.append((0, abs(number(0, 1e6)), 0.0))
            cases.append((1, number(-1, 1), 0.0))
            cases.append((2, number(-500, 500), number(-500, 500)))
            base, power = abs(number(0, 2)), rng.choice((number(0.05, 4), 2.0, 0.95, 1.0))
            if base and power * math.log2(base) >= 126:  # estouro: fora do que o port refaz
                power = 0.95
            cases.append((3, base, power))
        cases = [(f, bits(x), bits(y)) for f, x, y in cases]
        answers = [int(v) for v in self.native("math", "".join(f"{f} {x} {y}\n" for f, x, y in cases)).split()]
        machine, gp = ee_interp.Machine(ee_interp.load_elf()), elf_gp()
        wrong = []
        for (function, x, y), answer in zip(cases, answers, strict=True):
            machine.call(dict(MATH)[function], gp=gp, floats=(x, y))
            if machine.f0 != answer:
                wrong.append((function, hex(x), hex(y), "original", hex(machine.f0), "port", hex(answer)))
        self.assertEqual(wrong[:20], [], f"{len(wrong)} de {len(cases)}")


    @unittest.skipUnless(ee_interp.ELF.is_file() and objects.SAVESTATES, "sem o executável ou sem savestates")
    def test_savestates(self):
        blocks, gp, ran, moved = self.block_list(), elf_gp(), 0, 0
        original_code = ee_interp.load_elf()
        for number, path in enumerate(objects.SAVESTATES):
            ram = bytearray(p2s_reader.Savestate(path).ee_ram())
            ram[slice(*ASPECT)] = original_code[slice(*ASPECT)]
            if not struct.unpack_from("<I", ram, CAMERA_POINTER)[0]:
                continue
            for name, pads in (("parado", lambda *_: None), ("controles", put_pads)):
                with self.subTest(path.name, pads=name):
                    world = SavedWorld(bytearray(ram), blocks, gp)
                    frames = self.run_case(world, random.Random(number), 30, gp, pads)
                    ran += 1
                    moved += frames[0][1]["D_006BC8F0"] != frames[-1][1]["D_006BC8F0"]
        self.assertGreater(ran, 0, "nenhum savestate tem câmera")
        self.assertGreater(moved, 0, "a câmera não se mexeu em nenhum savestate")

if __name__ == "__main__":
    unittest.main()
