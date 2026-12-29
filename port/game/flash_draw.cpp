// A tarefa "flashPlayerDraw" (FUN_0032fc70). Percorrer o filme, somar matrizes e cores, as máscaras, as formas, os bitmaps, os
// textos, o texto rolante do menu principal, os retratos da pausa e os personagens da tela de escolha são o C de decomp/src.
//
// O filme vem do caso como blocos da memória do console (console_memory.hpp), com as tabelas de métodos trocadas pelas daqui.
//
// Provisório:
// - o quadro de um sprite e os scripts dele rodam (flash_frame.cpp), com as fronteiras anotadas lá;
// - a simulação da capa (FUN_00319dd0), que roda na VU0, só registra a chamada: a malha não se mexe;
// - a matriz do herói que veste a capa (FUN_00259510) vem do caso: os métodos do herói não foram portados;
// - desenhar um modelo (FUN_00180560, em world.cpp) é do renderizador.
#include "../../decomp/include/function_names.h"
#include "flash_draw.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <vector>

#include "case_io.hpp"
#include "character_select.hpp"
#include "console_memory.hpp"
#include "fake_objects.hpp"
#include "flash_frame.hpp"
#include "flash_load.hpp"
#include "misc_sync.hpp"
#include "particle_draw.hpp"
#include "models.hpp"
#include "pose.hpp"

namespace {
struct ColourKey {
    uint16_t a, start;
};
// Um filme aberto na pilha de contexto (FUN_0032a688).
struct Context {
    void* movie;
    float matrix[6], colour[8];
    int32_t flags;
    void* node;
};
static_assert(sizeof(Context) == 0x44);
struct Colour {
    float v[8];
    int32_t used;
};
constexpr int kContexts = 128;
}  // namespace

extern "C" {
int16_t D_003FA0F8;                    // até que profundidade a máscara corrente vale
int32_t D_003FA110, D_003FA114;        // zerados a cada quadro
uint32_t D_003FA170;                   // o relógio dos filmes
Context D_006D18D0[kContexts];
Context* D_003FC014 = D_006D18D0;
int32_t D_003FC018, D_003FC01C;
float D_006D18A8[4], D_006D18B8[6];    // a máscara e a matriz da forma que está sendo desenhada
Colour D_003AA4B0;                     // a última cor somada
int32_t D_003FAAF4;                    // letras já escritas pelo texto com quebra de linha
// Retratos da pausa.
int32_t D_003F8038[2], D_003F8058, D_003F8064;
void *D_003F8040[2], *D_003F8048[2];   // o acessório do herói e o material dele (hipótese)
int16_t D_003F8060[2];
float D_003F8068;                      // o relógio do brilho dos pontos do modelo
void* D_003FAC20;                      // a textura dele
uint16_t D_003FB1C4;                   // a cor dele: vermelho e verde; o azul vem depois
uint8_t D_003FB1C6;
alignas(8) uint8_t D_0069DDC0[2][0x28];  // as animações dos dois
float D_0069DE10[2][3];                // de onde vem a luz
uint64_t D_0069DE50[2];
// Personagens da tela de escolha: quatro por jogador.
alignas(8) uint8_t D_004BFD80[2][4][0x28];
extern uint64_t D_004BFFC0[2][4];      // estes, em sequência, em flash_commands.cpp
extern int32_t D_004C0000[2][4], D_004C0100[2][4];
extern int16_t D_004C0030[2][4];
int16_t D_003F6E20[2];
extern void *D_004C0060[2][4], *D_004C0080[2][4], *D_004C00A0[2][4], *D_004C00C0[2][4], *D_004C00E0[2][4];
int32_t D_003FA948;
uint32_t D_003A57E0[0x80];             // os pontos ligados do modelo, um bit cada
ColourKey D_003FAF10;
jlh::game::SceneLight D_005760A0;      // a luz da fase, guardada enquanto a dos personagens vale
int32_t D_00498810;                    // só o endereço importa
extern char D_004C2200[0x5C];
extern int32_t* D_003FA160;

void ClothBase_v3();
VtableEntry D_003C6F48[6], D_003B1AD0[6];   // a capa de um herói e o pano em que ela se baseia
void ClothBase_destroy();
extern volatile int32_t D_003F72E0;
float lib_floatdisf(int64_t value);
int64_t lib_fixsfdi(float value);
}

namespace jlh::game {
namespace {

void missing_cape_method() {
    std::fprintf(stderr, "capa: método sem versão no port\n");
    std::abort();
}

// FUN_00319dd0: um passo da simulação da capa.
void step_cape(void* self, const float* motion, float step, float before, float amount) {
    // As medidas dela, sem os ponteiros.
    const auto* bytes = static_cast<const uint8_t*>(self);
    g_log += " capa" + std::to_string(console_value(self)) + "," + std::to_string(pose_hash(bytes + 0x300, 0x9C)) + "," +
             std::to_string(pose_hash(bytes + 0x3A8, 0x28)) + "," + std::to_string(motion ? pose_hash(motion, 48) : 0);
    for (const float value : {step, before, amount}) g_log += "," + std::to_string(bits(value));
}

VtableEntry g_pool_class[4];
constexpr uint32_t kCapeClass = 0x003C6F48, kClothClass = 0x003B1AD0;

struct Global {
    void* address;
    size_t size;
    std::initializer_list<int> pointers;
};
#define DATA(name) {&name, sizeof name, {}}
#define TWO(name) {&name, sizeof name, {0, 4}}
#define EIGHT(name) {&name, sizeof name, {0, 4, 8, 12, 16, 20, 24, 28}}
const Global kGlobals[] = {
    DATA(D_003FA0F8), DATA(D_003FA110), DATA(D_003FA114), DATA(D_003FA170), DATA(D_003FC018), DATA(D_003FC01C),
    {&D_003FC014, 4, {0}}, DATA(D_006D18A8), DATA(D_006D18B8), DATA(D_003AA4B0), DATA(D_003FAAF4),
    DATA(D_003FA220), {const_cast<int32_t*>(&D_003F72E0), 4, {}}, DATA(D_006D54D0),
    {D_004C2200, sizeof D_004C2200, {0, 0x58}},
    DATA(D_003F8038), DATA(D_003F8058), DATA(D_003F8064), TWO(D_003F8040), TWO(D_003F8048), DATA(D_003F8060), DATA(D_003F8068),
    DATA(D_003FB1C4), DATA(D_003FB1C6), DATA(D_0069DE10), DATA(D_0069DE50),
    DATA(D_004BFFC0), DATA(D_004C0000), DATA(D_004C0100), DATA(D_004C0030), DATA(D_003F6E20),
    EIGHT(D_004C0060), EIGHT(D_004C0080), EIGHT(D_004C00A0), EIGHT(D_004C00C0), EIGHT(D_004C00E0),
    DATA(D_003FA948), DATA(D_003A57E0), DATA(D_003FAF10), DATA(D_005760A0),
};
#undef DATA
#undef TWO
#undef EIGHT

// Vetores com ponteiros em cada elemento: a pilha de contexto e as animações dos personagens.
struct Array {
    void* address;
    size_t count, size;
    std::initializer_list<int> pointers;
};
const Array kArrays[] = {
    {D_006D18D0, kContexts, sizeof(Context), {0, 0x40}},
    {D_0069DDC0, 2, 0x28, {0, 8, 0xC}},
    {D_004BFD80, 8, 0x28, {0, 8, 0xC}},
};

float g_actor_matrix[12];
struct Actor {
    int32_t number;
};
std::vector<Actor> g_actors;

template <typename Convert>
void each_pointer(const Array& array, uint8_t* bytes, Convert convert) {
    for (size_t i = 0; i < array.count; ++i)
        for (const int at : array.pointers) convert(bytes + i * array.size + at);
}
void print_bytes(const std::vector<uint8_t>& bytes) {
    std::printf(" ");
    for (const uint8_t byte : bytes) std::printf("%02x", byte);
}
int32_t movie_from(int32_t original) {
    const auto address = static_cast<uint32_t>(original);
    return has_console_block(address) ? static_cast<int32_t>(reinterpret_cast<uintptr_t>(native_address(address))) : original;
}

}  // namespace

void add_flash_regions() {
    add_movie_classes();
    add_movie_loader();
    for (VtableEntry* table : {D_003C6F48, D_003B1AD0})
        for (int i = 0; i < 6; ++i) table[i].function = reinterpret_cast<void*>(missing_cape_method);
    D_003C6F48[2].function = reinterpret_cast<void*>(ClothBase_destroy);  // solta
    D_003C6F48[3].function = reinterpret_cast<void*>(ClothBase_v3);
    D_003C6F48[4].function = reinterpret_cast<void*>(step_cape);
    add_console_region(kCapeClass, D_003C6F48, sizeof D_003C6F48);
    add_console_region(kClothClass, D_003B1AD0, sizeof D_003B1AD0);
    g_pool_class[2].function = reinterpret_cast<void*>(grow_movie_pool);
    g_pool_class[3].function = reinterpret_cast<void*>(release_movie_slab);
    add_console_region(0x01FC4E00, g_pool_class, sizeof g_pool_class);  // onde o teste põe a tabela falsa
    add_console_region(0x006D18D0, D_006D18D0, sizeof D_006D18D0);
    add_console_region(0x0069DDC0, D_0069DDC0, sizeof D_0069DDC0);
    add_console_region(0x004BFD80, D_004BFD80, sizeof D_004BFD80);
}

void read_flash_draw() {
    for (const Global& global : kGlobals) {
        auto* bytes = static_cast<uint8_t*>(global.address);
        read_bytes(bytes, global.size);
        for (const int at : global.pointers) to_native(bytes + at);
    }
    for (const Array& array : kArrays) {
        auto* bytes = static_cast<uint8_t*>(array.address);
        read_bytes(bytes, array.count * array.size);
        each_pointer(array, bytes, to_native);
    }
    // De quem são as poses e as chaves que não são dos objetos do cenário.
    for (int32_t count = next(0, 4096); g_ok && count > 0; --count) {
        PoseBuffer* buffer = pose_buffer(next());
        void* owner = native_address(static_cast<uint32_t>(next()));
        if (g_ok) buffer->owner = owner;
    }
    for (int32_t count = next(0, 4096); g_ok && count > 0; --count) {
        PoseState* state = pose_state(next());
        void* owner = native_address(static_cast<uint32_t>(next()));
        void* stream = native_address(static_cast<uint32_t>(next()));
        if (!g_ok) return;
        state->owner = static_cast<AnimationSlot*>(owner);
        state->stream = static_cast<const uint8_t*>(stream);
    }
    D_003FAC20 = particle_texture_from(static_cast<uint32_t>(next()));
    g_actors.assign(next(0, 4), Actor{});
    for (Actor& actor : g_actors) {
        actor.number = next(1, static_cast<int32_t>(g_objects.size()));
        if (!g_ok) return;
        Object& object = g_objects[actor.number - 1];
        for (void** field : {&object.cape, &object.model, &object.material}) *field = native_address(static_cast<uint32_t>(next()));
        object.cape_time = next_float();
        object.cape_time_used = next_float();
        const int32_t player = next(0, 1);
        const int32_t kind = next();
        std::memcpy(&D_006C2D60[player], &kind, 4);
    }
    for (float& value : g_actor_matrix) value = next_float();
    // Quem guarda um filme: o que está na tela, o da pausa e o dos menus.
    D_003FA164 = movie_from(D_003FA164);
    D_003FA158 = movie_from(D_003FA158);
    D_003FA160 = reinterpret_cast<int32_t*>(static_cast<uintptr_t>(static_cast<uint32_t>(movie_from(static_cast<int32_t>(reinterpret_cast<uintptr_t>(D_003FA160))))));
}

void print_flash_draw() {
    std::printf("filme");
    for (const Global& global : kGlobals) {
        const auto* start = static_cast<const uint8_t*>(global.address);
        std::vector<uint8_t> bytes(start, start + global.size);
        for (const int at : global.pointers) to_original(&bytes[at]);
        print_bytes(bytes);
    }
    std::printf("\nvetores");
    for (const Array& array : kArrays) {
        const auto* start = static_cast<const uint8_t*>(array.address);
        std::vector<uint8_t> bytes(start, start + array.count * array.size);
        each_pointer(array, bytes.data(), to_original);
        print_bytes(bytes);
    }
    for (const Actor& actor : g_actors) {
        const Object& object = g_objects[actor.number - 1];
        std::printf(" %d,%d,%u", actor.number, object.angle, bits(object.cape_time_used));
    }
    std::printf("\n");
    print_console_blocks();
}

// As conversões entre float e inteiro de 64 bits: os bits de cada valor da entrada.
int32_t run_wide_conversions() {
    for (int32_t count = next(0, 1 << 20); g_ok && count > 0; --count) {
        const auto value = static_cast<int64_t>(next_wide());
        const float number = next_float();
        std::printf("%u %lld\n", bits(lib_floatdisf(value)), static_cast<long long>(lib_fixsfdi(number)));
    }
    return g_ok ? 0 : 1;
}

}  // namespace jlh::game

using namespace jlh::game;

extern "C" {

void FUN_00259510(void* actor, float* matrix) {
    g_log += " heroi" + std::to_string(static_cast<Object*>(actor) - g_objects.data() + 1);
    std::memcpy(matrix, g_actor_matrix, sizeof g_actor_matrix);
}

// Da libgcc: __floatdisf e __fixsfdi.
float lib_floatdisf(int64_t value) {
    // A conta da libgcc: passa por double e arredonda duas vezes para o mais próximo (o port corta em direção ao zero). O bit
    // que ela liga antes, para a primeira não atrapalhar a segunda, falha com números negativos grandes: também é repetido.
    constexpr int64_t kLimit = int64_t{1} << 53;
    if (!(-kLimit < value && value < kLimit) && value & 0x7FF) value |= 0x800;
    uint64_t left = value < 0 ? 0 - static_cast<uint64_t>(value) : static_cast<uint64_t>(value);
    int shift = 0;
    for (const int kept : {53, 24}) {
        int drop = 0;
        while (left >> drop >> kept) ++drop;
        if (!drop) continue;
        const uint64_t rest = left & ((uint64_t{1} << drop) - 1), half = uint64_t{1} << (drop - 1);
        left >>= drop;
        if (rest > half || (rest == half && left & 1)) ++left;
        shift += drop;
    }
    const float result = __builtin_ldexpf(static_cast<float>(left), shift);
    return value < 0 ? -result : result;
}
int64_t lib_fixsfdi(float value) {
    // Fora do limite, o que a conta da libgcc dá: com sinal, a magnitude sem sinal negada.
    const float size = value < 0 ? -value : value;
    const uint64_t whole = size < 18446744073709551616.0f ? static_cast<uint64_t>(size) : ~uint64_t{0};
    return static_cast<int64_t>(value < 0 ? 0 - whole : whole);
}

}
