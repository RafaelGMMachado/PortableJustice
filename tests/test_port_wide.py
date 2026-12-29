"""port/app/camera.c: in 4:3 the matrices and planes of decomp/src; in a wider picture, more of the sides at the same height."""
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

MAIN = r"""
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <utility>
struct V3 { float x, y, z; };
struct Plane { float x, y, z, w; };
extern "C" {
V3 D_006BC8F0, D_006BEFC0[6], D_006BF068[6];
float D_006BC800[12], D_006BC830[16], D_006BC870[16], D_006BC8B0[16], D_003F8594 = 1024, D_003FB194 = 1800;
Plane D_006BEF60[6], D_006BF008[6];
uint8_t D_006C1DC8[6][3], D_006C1DE0[6][3];
int8_t D_003F8540;
extern float port_across;
extern int32_t port_camera_used;
void* FUN_00374bec(void* to, int32_t c, int32_t n) { return std::memset(to, c, n); }
void FUN_001bbe20(V3*, float*);
void port_game_camera(V3*, float*);
void port_particles(float*, float, float, float, float, float, float, float);
void original(V3*, float*);
int32_t port_sprite(int32_t);
float port_label(V3*, float*, V3*), FUN_00142558(V3*, float*, V3*);
int32_t FUN_0019c350(), FUN_0019c408();
int32_t port_left() { return 48; }
int32_t port_right() { return 592; }
}
struct Seen {
    float view[12], screen[16], guard[16], clip[16];
    Plane planes[12];
    uint8_t signs[36];
    V3 sides[12];
} seen;
Seen take() {
    Seen s;
    std::memcpy(s.view, D_006BC800, 48), std::memcpy(s.screen, D_006BC830, 64), std::memcpy(s.guard, D_006BC870, 64), std::memcpy(s.clip, D_006BC8B0, 64);
    std::memcpy(s.planes, D_006BEF60, 96), std::memcpy(s.planes + 6, D_006BF008, 96), std::memcpy(s.signs, D_006C1DC8, 18), std::memcpy(s.signs + 18, D_006C1DE0, 18);
    std::memcpy(s.sides, D_006BEFC0, 72), std::memcpy(s.sides + 6, D_006BF068, 72);
    return s;
}
int fail(const char* what) { return std::printf("%s\n", what), 1; }
float roll() { return std::rand() / float(RAND_MAX) * 2 - 1; }
int main() {
    std::srand(3);
    const float slope = 0.6f, length = std::sqrt(1 + slope * slope);
    for (V3* n : {D_006BEFC0, D_006BF068})
        n[0] = {1 / length, 0, slope / length}, n[1] = {-1 / length, 0, slope / length}, n[2] = {0, 1 / length, slope / length}, n[3] = {0, -1 / length, slope / length},
        n[4] = {0, 0, -1}, n[5] = {0, 0, 1};
    V3 position = {30, -20, 10};
    float turn[12] = {0.36f, 0.48f, -0.8f, -0.8f, 0.6f, 0, 0.48f, 0.64f, 0.6f, 0, 0, 0};
    original(&position, turn);
    const Seen normal = take();
    for (const float across : {1.0f, 0.75f}) {
        port_across = across;
        FUN_001bbe20(&position, turn);
        seen = take();
        if (std::memcmp(&seen, &normal, sizeof seen) || port_camera_used) return fail("a câmera dos menus mudou");
    }
    port_across = 1;
    port_game_camera(&position, turn);
    seen = take();
    if (std::memcmp(&seen, &normal, sizeof seen) || port_camera_used != 1) return fail("a câmera do jogo mudou em 4:3");
    if (FUN_0019c350() != 48 || FUN_0019c408() != 592) return fail("as margens mudaram em 4:3");
    for (const float across : {0.75f, 0.375f}) {  // 16:9 and 32:9
    port_across = across;
    port_game_camera(&position, turn);
    seen = take();
    if (std::memcmp(seen.sides, normal.sides, sizeof seen.sides) || std::memcmp(seen.view, normal.view, sizeof seen.view)) return fail("mudou o que é das outras câmeras");
    for (const auto [now, before] : {std::pair{seen.screen, normal.screen}, {seen.guard, normal.guard}, {seen.clip, normal.clip}})
        for (int n = 0; n < 16; ++n) {
            const float expected = n % 4 ? before[n] : before[n] * across;
            if (std::abs(now[n] - expected) > (n % 4 ? 0 : 1e-6f * std::abs(expected))) return std::printf("projeção errada: %d %g %g\\n", n, now[n], expected), 1;
        }
    int inside = 0, added = 0;
    for (int n = 0; n < 20000; ++n) {
        const V3 p = {position.x + 400 * roll(), position.y + 400 * roll(), position.z + 400 * roll()};
        const float* const v = seen.view;
        const float x = p.x * v[0] + p.y * v[3] + p.z * v[6] + v[9], z = p.x * v[2] + p.y * v[5] + p.z * v[8] + v[11];
        for (int set = 0; set < 12; set += 6)
            for (int side = 0; side < 2; ++side) {
                const Plane& q = seen.planes[set + side];
                const float distance = q.x * p.x + q.y * p.y + q.z * p.z + q.w, sign = side ? -1 : 1, wide = sign * x + slope / across * z;
                if (std::abs(wide) > 0.5f && (distance > 0) != (wide > 0)) return fail("plano lateral errado");
                inside += wide > 0, added += wide > 0 && sign * x + slope * z < 0;
            }
        for (int i : {2, 3, 4, 5, 8, 9, 10, 11})
            if (std::memcmp(&seen.planes[i], &normal.planes[i], sizeof(Plane))) return fail("outro plano mudou");
    }
    if (inside < 10000 || added < 1000) return fail("poucos casos");
    V3 at = {200, 90, -40}, wide, own;
    const float depth = port_label(&wide, D_006BC830, &at);
    if (FUN_00142558(&own, const_cast<float*>(normal.screen), &at) != depth || std::abs(wide.x - own.x) > 1e-4f * std::abs(own.x) || own.x == 0 || wide.y != own.y || wide.z != own.z)
        return fail("rótulo fora do lugar");
    if (port_sprite(200) != 200 * across || port_sprite(-200) != -200 * across) return fail("brilho com a largura errada");
    float particles[16], plain[16];
    port_particles(particles, 1, 0.5f, 1024, 1, 4095, 18, 1800);
    FUN_001bbe20(&position, turn);
    port_particles(plain, 1, 0.5f, 1024, 1, 4095, 18, 1800);
    if (particles[0] != 1024 * across || plain[0] != 1024 || std::memcmp(particles + 1, plain + 1, 60)) return fail("partículas fora da câmera");
    if (port_sprite(201) != 201) return fail("brilho dos menus mudou");
    if (port_camera_used) return fail("a câmera dos menus conta como a do jogo");
    if (FUN_0019c350() != (across == 0.75f ? -43 : -405) || FUN_0019c408() != (across == 0.75f ? 683 : 1045)) return fail("margens erradas");
    }
    return 0;
}
"""


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class CameraTest(unittest.TestCase):
    def test_camera(self):
        zig = build_port.compiler()
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            (tmp / "main.cpp").write_text(MAIN, encoding="utf-8")
            target = ["-target", "x86-windows-gnu", "-O1", "-w", "-msse2", "-mfpmath=sse"]
            sources = [(ROOT / "port/app/camera.c", []), (ROOT / "decomp/src/FUN_001bbe20.c", ["-DFUN_001bbe20=original"])]
            sources += [(ROOT / f"decomp/src/FUN_{name}.c", []) for name in ("00141fc8", "00142038", "001420d0", "00141430", "00142168", "00142318", "001b8028", "00142558")]
            objects = []
            for number, (source, flags) in enumerate(sources):
                objects.append(str(tmp / f"{number}.o"))
                subprocess.run([zig, "cc", *target, *flags, "-c", str(source), "-o", objects[-1]], check=True)
            subprocess.run([zig, "c++", *target, "-std=c++20", str(tmp / "main.cpp"), *objects, "-o", str(tmp / "t.exe")], check=True)
            result = subprocess.run([str(tmp / "t.exe")], capture_output=True, text=True, encoding="utf-8")
        self.assertEqual((result.returncode, result.stdout), (0, ""))


if __name__ == "__main__":
    unittest.main()
