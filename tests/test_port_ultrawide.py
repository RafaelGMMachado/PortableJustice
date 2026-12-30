"""Wider than 4:3, the sides show what the console never did: the walls there need their textures (port/app/world_textures.cpp),
and a shield emblem in sight has to turn although no hero is within the reach the game gives it (port/app/camera.c)."""
import math
import os
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

# Uma peça do cenário cuja textura ainda não foi preparada: o desenho pede o preparo, e no PC ele acontece na hora.
PIECE = r"""
#include <cstdint>
#include <cstdio>
#include <cstring>
static int g_asked, g_ready;
extern "C" {
int8_t D_003F845C, D_003F8535;
int32_t D_003F736C, D_003FAA60;
uint8_t* D_003FAA68;
int8_t D_006A6800[8];
char* D_006B0440[8];
float D_006BC870[64], D_006BC800[64];
void FUN_001b34b0(uint8_t* texture, int32_t) { ++g_asked; if (g_ready) *reinterpret_cast<int32_t*>(texture + 0x14) = 0x100; }
int32_t dma_list_add(uint8_t*, int32_t, uint8_t*, int32_t, int32_t) { return 0; }
int32_t game_is_paused() { return 0; }
int32_t light_packet_ambient(void*, int32_t) { return 0; }
int32_t light_packet_nearest(void*, void*) { return 0; }
void water_draw_surface(void*, void*, int32_t) {}
void world_object_draw(void*, void*, int32_t) {}
void world_emitter_update(void*) {}
void world_light_update(void*) {}
// Montam a matriz e o pacote: aqui só interessa se a peça saiu.
void FUN_00162de0() {}
void FUN_001b9260() {}
void FUN_001b9ac8() {}
void FUN_001bd8e0() {}
void FUN_001bdac8() {}
void FUN_001741c0() {}
void FUN_001740c8() {}
void FUN_0011a3e0() {}
void FUN_001ba550(void*, void*, int32_t);
}
int main() {
    static uint8_t list[1 << 16], texture[0x40], piece[0x80];
    D_006B0440[0] = reinterpret_cast<char*>(texture);
    *reinterpret_cast<int16_t*>(piece + 0x34) = 1;  // o quadrado dela, que está carregado
    for (g_ready = 0; g_ready < 2; ++g_ready) {
        std::memset(texture, 0, sizeof texture);
        D_003FAA68 = list;
        FUN_001ba550(nullptr, piece, 0);
        std::printf("%d %d\n", g_asked, D_003FAA68 != list);
    }
}
"""
GAME = Path(os.environ.get("JLH_GAME", ROOT / "local-data/build/game-app/game.exe"))
STATE = ROOT / "local-data/build/game-app/frames/18/state.bin"
EMBLEM, HOME = 0x3C26B0, (1786, -3894, -78)  # a classe e o lugar de um emblema da fase e2l1
CREATE, HERO, ROOF = 0x2A3B68, 0x1B791C0, (2317, -4367, 0)  # a função do jogo que solta um emblema sobre um personagem; um herói; o telhado
FAR = (770, -4529, -30)  # outro ponto em que o emblema está à vista, mais longe dele
HEROES = 0x5CE810
ACTIVE = 0x10
# Os endereços das posições dos dois heróis, nesta fase.
FIRST, SECOND = (0x1B791F8, 0x1B7924C, 0x1B79258, 0x1B7940C, 0x1B7960C), 0x1B78978


def bits(value):
    return "%X" % struct.unpack("<I", struct.pack("<f", value))[0]


def place(frame, x, y, z):
    """Põe os dois heróis num telhado da fase."""
    at = [(base, (x, y, z)) for base in FIRST] + [(SECOND, (x + 54, y + 56, z))]
    return " ".join(f"{frame}:{base + 4 * i:X}={bits(value)}" for base, point in at for i, value in enumerate(point))


def grey(path):
    """Pontos da cor do fundo nos cantos de cima: (esquerdo, direito)."""
    magic, size, _, pixels = path.read_bytes().split(b"\n", 3)
    width = int(size.split()[0])
    count = lambda left: sum(all(abs(pixels[at + i] - 52) <= 8 for i in range(3))
                             for y in range(200) for at in range(3 * (y * width + left), 3 * (y * width + left + 200), 3))
    return count(0), count(width - 200)


class PieceTest(unittest.TestCase):
    def test_a_piece_is_drawn_as_soon_as_its_texture_is_ready(self):
        """Sem isso a peça falta por um quadro: com a imagem larga isso se vê como uma piscada."""
        zig = build_port.compiler()
        with tempfile.TemporaryDirectory() as folder:
            tmp = Path(folder)
            (tmp / "main.cpp").write_text(PIECE, encoding="utf-8")
            target = ["-target", "x86-windows-gnu", "-O1", "-w", "-msse2", "-mfpmath=sse"]
            subprocess.run([zig, "cc", *target, "-c", str(ROOT / "decomp/src/FUN_001ba550.c"), "-o", str(tmp / "piece.o")], check=True)
            subprocess.run([zig, "c++", *target, str(tmp / "main.cpp"), str(tmp / "piece.o"), "-o", str(tmp / "t.exe")], check=True)
            result = subprocess.run([str(tmp / "t.exe")], capture_output=True, text=True)
        # Sem a textura: pede e não desenha. Preparada no pedido: desenha neste mesmo quadro.
        self.assertEqual((result.returncode, result.stdout.split()), (0, ["1", "0", "2", "1"]))


@unittest.skipUnless(GAME.exists() and STATE.exists(), "sem o jogo construído ou sem o estado")
class UltrawideTest(unittest.TestCase):
    def run_game(self, folder, frames, steps, wide, *more):
        pad = "".join(f"{at}:CROSS {at + 6}: " for at in range(200, 1300, 60))  # os avisos do começo da fase
        done = subprocess.run([str(GAME), str(STATE), "--frames", str(frames), "--levels", "10:e2l1", "--pad", pad, "--do", steps, "--wide", wide, *more],
                              cwd=ROOT, capture_output=True, timeout=600)
        self.assertEqual(done.returncode, 0, done.stderr[-600:])

    def test_the_walls_at_the_sides_are_there(self):
        # A câmera atravessa para a esquerda: os heróis são levados um pouco por vez.
        steps = " ".join(place(f, 2317 - max(0, min(f - 1700, 600)), -4367, 0 if f <= 1500 else -60)
                         for f in [1450, 1452, 1454, 1456, *range(1466, 2050, 12)])
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as folder:
            self.run_game(folder, 2041, steps, "21:9", "--picture", str(Path(folder) / "p_"), "--every", "60")
            seen = {frame: grey(Path(folder) / f"p_{frame}.ppm") for frame in (1860, 1920, 1980, 2040)}
        for frame, (left, right) in seen.items():
            self.assertLess(max(left, right), 2000, f"quadro {frame}: fundo à vista nos cantos {seen}")

    def test_an_empty_square_does_not_stop_the_copies(self):
        """Todo quadrado com textura até duas colunas e duas fileiras da câmera tem que estar na memória, mesmo depois de um vazio."""
        steps = " ".join(place(f, 2347, -4491, -24) for f in range(1450, 1500, 4))
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as folder:
            dump = Path(folder) / "ram.bin"
            self.run_game(folder, 1800, steps, "21:9", "--dump", str(dump))
            ram = dump.read_bytes()
        value = lambda kind, address: struct.unpack_from(kind, ram, address - 0x100000)[0]
        world = value("<I", 0x3F7368)
        size, first, last, cells = value("<f", world + 0x68), value("<i", world + 0x58), value("<i", world + 0x5C), value("<I", world + 0x64)
        column, row = (math.floor(value("<f", 0x6BC900 + 4 * i) / size) + 50 for i in range(2))
        near = [r * 100 + c for r in range(row - 2, row + 3) for c in range(column - 2, column + 3) if first <= r * 100 + c <= last]
        entry = lambda cell: (value("<i", cells + 8 * (cell - first)), value("<i", cells + 8 * (cell - first) + 4))
        self.assertTrue(any(entry(cell)[0] == 0 and entry(cell)[1] for cell in near), "o caso do quadrado vazio não apareceu")
        missing = [(cell % 100, cell // 100) for cell in near if all(entry(cell)) and value("<b", 0x6A6800 + cell) == -1]
        self.assertEqual(missing, [], f"câmera em {(column, row)}: quadrados sem textura")

    def test_the_building_two_rows_back_is_there(self):
        # O ponto em que a câmera fica duas fileiras antes do prédio do fundo, chegando de longe: ele faltava até ela passar mais perto.
        steps = " ".join(place(f, 3060, -4610, -36) for f in range(1450, 1500, 4))
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as folder:
            dump = Path(folder) / "ram.bin"
            self.run_game(folder, 1800, steps, "21:9", "--dump", str(dump))
            ram = dump.read_bytes()
        value = lambda kind, address: struct.unpack_from(kind, ram, address - 0x100000)[0]
        world = value("<I", 0x3F7368)
        size, first, cells = value("<f", world + 0x68), value("<i", world + 0x58), value("<I", world + 0x64)
        column, row = (math.floor(value("<f", 0x6BC900 + 4 * i) / size) + 50 for i in range(2))
        self.assertEqual((column, row), (54, 43))
        back = (row + 2) * 100 + column  # o quadrado dele
        self.assertNotEqual(value("<i", cells + 8 * (back - first)), 0)
        self.assertNotEqual(value("<b", 0x6A6800 + back), -1)

    def emblem(self, wide, spot=ROOF, between=(600, 800)):
        # O perfil do estado já coletou o emblema: o jogo cria outro no lugar dele, sobre um herói que vai até lá e volta no mesmo quadro.
        there = " ".join(f"1600:{FIRST[0] + 4 * i:X}={bits(value)}" for i, value in enumerate((HOME[0], HOME[1], HOME[2] - 25)))
        steps = " ".join(place(f, *spot) for f in range(1450, 1500, 4)) + f" {there} 1600:{CREATE:X}({HERO:X}) {place(1600, *spot)}"
        with tempfile.TemporaryDirectory(dir=ROOT / "local-data/tmp") as folder:
            dump = Path(folder) / "ram.bin"
            self.run_game(folder, 1800, steps, wide, "--dump", str(dump))
            ram = dump.read_bytes()
        value = lambda kind, address: struct.unpack_from(kind, ram, address - 0x100000)[0]
        found = [at + 0x100000 for at in range(0, len(ram) - 0xA0, 4) if struct.unpack_from("<I", ram, at)[0] == EMBLEM
                 and all(abs(value("<f", at + 0x100000 + 0x88 + 4 * i) - HOME[i]) < 30 for i in range(2))]
        self.assertEqual(len(found), 1)
        nearest = min(math.dist(HOME, [value("<f", HEROES + 12 * hero + 4 * i) for i in range(3)]) for hero in range(2))
        self.assertTrue(between[0] < nearest < between[1], f"os heróis não ficaram à distância esperada do emblema: {nearest:.0f}")
        return value("<I", found[0] + 0x50) & ACTIVE

    def test_the_emblem_in_sight_turns(self):
        self.assertTrue(self.emblem("21:9"))
        self.assertTrue(self.emblem("21:9", FAR, (1080, 1250)))
        self.assertFalse(self.emblem("4:3"), "em 4:3 o alcance é o do jogo")


if __name__ == "__main__":
    unittest.main()
