// camera_tool: a tarefa "camera" (FUN_0015f5f8) com heróis e caminhos falsos.
//   camera_tool selftest     a câmera parada, seguindo um herói e pausada
//   camera_tool blocks       os blocos de memória que um caso leva e devolve, com o tamanho de cada um
//   camera_tool run < caso   quadros da tarefa
//   camera_tool math < caso  as funções de matemática, um número por vez
// O formato dos casos está em tests/test_port_camera.py. O que é provisório está em camera.hpp.
#include "../../decomp/include/function_names.h"
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

#include "camera.hpp"
#include "case_io.hpp"
#include "ee_float.hpp"
#include "libc.hpp"

using namespace jlh::game;

extern "C" {
void task_camera();
float lib_sqrtf(float x);
float lib_acosf(float x);
float lib_atan2f(float y, float x);
float lib_powf(float x, float y);
}

namespace {

constexpr int kActors = 6;

// O que a câmera lê de um ator: a posição e a altura pela vtable, o ângulo e as flags.
struct Actor {
    const VtableEntry* vtable;
    int16_t angle;
    uint8_t pad6[0x4A];
    uint64_t flags;
    Vec3 position;
    float height;
};
static_assert(offsetof(Actor, angle) == 4 && offsetof(Actor, flags) == 0x50);
const Vec3* actor_position(void* self) { return &static_cast<Actor*>(self)->position; }
float actor_height(void* self) { return static_cast<Actor*>(self)->height; }
const VtableEntry g_actor_vtable[8] = {
    {}, {0, 0, reinterpret_cast<void*>(actor_position)}, {}, {}, {}, {}, {},
    {0, 0, reinterpret_cast<void*>(actor_height)}};
Actor g_actors[kActors];

// --- ponteiros ------------------------------------------------------------------------------------------------
// Nos casos, um ponteiro para ator vai como o número dele mais 1 (0 = nulo).
void to_pointer(void* field) {
    uint32_t index;
    std::memcpy(&index, field, 4);
    Actor* actor = index >= 1 && index <= kActors ? &g_actors[index - 1] : nullptr;
    std::memcpy(field, &actor, 4);
}
void to_index(void* field) {
    Actor* actor;
    std::memcpy(&actor, field, 4);
    const uint32_t index = actor ? static_cast<uint32_t>(actor - g_actors) + 1 : 0;
    std::memcpy(field, &index, 4);
}
// --- casos ----------------------------------------------------------------------------------------------------
void read_hex(void* data, size_t size) {
    static char text[8192];
    if (!g_ok || std::scanf("%8191s", text) != 1 || std::strlen(text) != size * 2) {
        g_ok = false;
        return;
    }
    const auto digit = [](char c) { return c <= '9' ? c - '0' : c - 'a' + 10; };
    for (size_t i = 0; i < size; ++i)
        static_cast<uint8_t*>(data)[i] = static_cast<uint8_t>(digit(text[2 * i]) << 4 | digit(text[2 * i + 1]));
}

void read_actors() {
    for (Actor& actor : g_actors) {
        actor.vtable = g_actor_vtable;
        actor.angle = static_cast<int16_t>(next());
        actor.flags = next_wide();
        actor.position = next_vec3();
        actor.height = next_float();
    }
}

int run_case() {
    const int32_t frames = next(1, 100000);
    read_camera();
    read_actors();
    read_paths();
    for (int32_t frame = 0; g_ok && frame < frames; ++frame) {
        // Os controles e o relógio mudam a cada quadro.
        read_hex(D_005ECA50, sizeof D_005ECA50);
        read_hex(D_005ECA28, sizeof D_005ECA28);
        D_003F736C = next();
        if (!g_ok) break;
        convert_actors(to_pointer);
        g_log.clear();
        task_camera();
        convert_actors(to_index);
        std::printf("quadro %d%s\n", frame, g_log.c_str());
        print_camera();
    }
    if (!g_ok) std::fprintf(stderr, "caso incompleto ou inválido\n");
    return g_ok ? 0 : 2;
}

int run_math() {
    int function;
    unsigned a, b;
    while (std::scanf("%d %u %u", &function, &a, &b) == 3) {
        const float x = __builtin_bit_cast(float, a), y = __builtin_bit_cast(float, b);
        float result = 0;
        if (function == 0) result = lib_sqrtf(x);
        if (function == 1) result = lib_acosf(x);
        if (function == 2) result = lib_atan2f(x, y);
        if (function == 3) result = lib_powf(x, y);
        std::printf("%u\n", bits(result));
    }
    return 0;
}

// --- selftest -------------------------------------------------------------------------------------------------
template <typename T>
T& field(int offset) {
    return *reinterpret_cast<T*>(g_camera + offset);
}

int selftest() {
    D_003FABF8 = reinterpret_cast<Camera*>(g_camera);
    D_003F7368 = 1;
    D_003FABF4 = D_003FABF0 = 1;
    D_003FAC34 = 1;
    static Actor hero;
    hero.vtable = g_actor_vtable;
    hero.position = {100.0f, 200.0f, 0.0f};
    D_006C2D60[0].actor = reinterpret_cast<jlh::game::Object*>(&hero);
    D_006C2D60[0].health = 1.0f;
    // Base da câmera: x para a direita, z (profundidade) para +y do mundo.
    const float base[12] = {1, 0, 0, 0, 0, 1, 0, -1, 0, 0, 0, 500};
    std::memcpy(D_006BC800, base, sizeof base);
    field<int32_t>(0x34) = 1;    // modo: segue os heróis
    field<int32_t>(0x5C) = 1;    // ligada
    field<float>(0x7C) = 500.0f;  // distância máxima
    field<float>(0x94) = -1.0f;  // sem plano

    D_003F7D52 = 1;
    task_camera();
    check(D_006BC8F0[0] == 0.0f && D_006BC8F0[1] == 0.0f, "com a cena no comando, a tarefa não roda");
    D_003F7D52 = 0;
    for (int i = 0; i < 600; ++i) task_camera();
    check(std::abs(D_006BC8F0[0] - 100.0f) < 1.0f && std::abs(D_006BC8F0[1] - 200.0f) < 1.0f,
          "o ponto da câmera chega ao herói");
    D_003F786C = 1;
    hero.position.x = 400.0f;
    const float before = D_006BC8F0[0];
    task_camera();
    check(D_006BC8F0[0] != 400.0f && field<int32_t>(0x5C) == 0, "pausado, a câmera é desligada");
    D_003F786C = 0;
    for (int i = 0; i < 600; ++i) task_camera();
    check(std::abs(D_006BC8F0[0] - 400.0f) < 1.0f && D_006BC8F0[0] > before, "ao voltar, segue o herói de novo");
    return finish();
}

}  // namespace

int main(int argc, char** argv) {
    use_ee_float_rounding();
    const std::string command = argc > 1 ? argv[1] : "";
    if (command == "selftest") return selftest();
    if (command == "run") return run_case();
    if (command == "math") return run_math();
    if (command == "blocks") {
        print_block_sizes();
        return 0;
    }
    std::fprintf(stderr, "uso: camera_tool selftest | blocks | run | math\n");
    return 2;
}
