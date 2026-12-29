// O mapa da fase no canto da tela: a tarefa "gameDrawAutoMap" (FUN_00160408) é o C de decomp/src, que revela as células em
// volta dos jogadores, lê o botão do mapa, procura os inimigos por perto e monta os pacotes: setas, marcas e o mapa.
//
// Provisório:
// - enviar os pacotes ao GS (FUN_0011a3e0, em world.cpp), e com eles o programa da VU1, é do renderizador;
// - as células, as marcas e as texturas vêm do caso: quem as cria é a carga da fase, que não foi portada;
// - o script da fase (FUN_00171d90, "Level.amx"), que pode esconder uma marca, é falso: só registra a pergunta. Nenhum
//   dos 105 savestates examinados tem uma marca que dependa dele;
// - os sons do botão entram na tabela D_00696A10, mas quem a toca não foi portado.
#include "../../decomp/include/function_names.h"
#include "automap.hpp"

#include <cstdio>
#include <cstring>
#include <deque>

#include "case_io.hpp"
#include "fake_objects.hpp"
#include "globals.hpp"
#include "particle_draw.hpp"
#include "world.hpp"

extern "C" const char D_003C9C38[];  // o som dos códigos secretos

namespace jlh::game {
namespace {

// Do som, a tarefa só lê o grupo.
struct Sound {
    uint8_t pad0[0x3C];
    uint8_t group;
    uint32_t original;
};
std::deque<Sound> g_effects;  // os sons dos pacotes; os endereços não mudam
Sound g_playing[kSounds];
struct {
    uint16_t count, pad;
    struct {
        const char* name;
        void* data;
        int32_t size;
    } entries[4];
} g_fx;
uint8_t g_pose_state[0x18];  // o estado das chaves que uma vaga livre ainda aponta: a tarefa o solta
int32_t g_rows;  // linhas de células no caso: as do mapa e as seguintes, que ninguém pode mudar
char g_conditions[kMapMarks][32];

int32_t script_answer(void*, int32_t question) {
    g_log += " script" + std::to_string(question);
    return question & 1;
}
const VtableEntry g_script_methods[5] = {{}, {}, {}, {}, {0, 0, reinterpret_cast<void*>(script_answer)}};
struct {
    const VtableEntry* methods;
} g_script = {g_script_methods};
void* g_script_handle = &g_script;

uint32_t fnv(const void* data, size_t size, uint32_t hash = 0x811C9DC5) {
    for (size_t i = 0; i < size; ++i) hash = (hash ^ static_cast<const uint8_t*>(data)[i]) * 0x01000193;
    return hash;
}
uint32_t original_sound(const void* pointer) {
    for (const Sound& sound : g_effects)
        if (&sound == pointer) return sound.original;
    for (const Sound& sound : g_playing)
        if (&sound == pointer) return sound.original;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pointer));
}
void read_sound(Sound& sound) {
    sound.original = static_cast<uint32_t>(next());
    sound.group = static_cast<uint8_t>(next(0, 255));
}

}  // namespace

void* next_sound() {
    read_sound(g_effects.emplace_back());
    return &g_effects.back();
}

void read_automap() {
    // O que a tarefa lê dos objetos, além da posição e das flags.
    for (int32_t count = next(0, static_cast<int32_t>(g_objects.size())); g_ok && count > 0; --count) {
        Object& object = g_objects[next(1, static_cast<int32_t>(g_objects.size())) - 1];
        object.angle = static_cast<int16_t>(next());
        object.tall = next_float();
        object.reach = next_float();
        object.marked = next_wide();
        object.player = next();
    }
    D_003F7608 = next_float();
    for (int32_t* value : {&D_003F7610[0], &D_003F7610[1], &D_003FABA8}) *value = next();
    for (float* value : {&D_003FAC78, &D_003FAC7C, &D_003FAC80, &D_003FAC84, &D_003FAC88, &D_003FAE08, &D_003FAE0C})
        *value = next_float();
    D_003FAE10 = next(0, kMapSide);
    D_003FAE14 = next(0, kMapSide);
    D_003FAE1C = next();
    D_003F7C44 = next();
    void* texture = particle_texture_from(static_cast<uint32_t>(next()));
    set_map_chart(texture, next());
    g_rows = next(0, kMapSide);
    read_bytes(&D_005B6BD0[0][0][0], static_cast<size_t>(g_rows) * sizeof D_005B6BD0[0]);
    D_003FAE18 = next(0, kMapMarks);
    for (int32_t i = 0; g_ok && i < D_003FAE18; ++i) {
        MapMark& mark = D_005B6A80[i];
        mark.x = next_float();
        mark.y = next_float();
        mark.icon = particle_texture_from(static_cast<uint32_t>(next()));
        mark.question = next();
        if (std::scanf("%31s", g_conditions[i]) != 1) g_ok = false;
        mark.condition = std::strcmp(g_conditions[i], "-") ? g_conditions[i] : nullptr;
    }
    read_bytes(reinterpret_cast<uint8_t*>(D_00682340), next(0, sizeof D_00682340));
    // Os sons.
    D_003F7F78 = static_cast<uint16_t>(next());
    for (int i = 0; i < kSounds; ++i) {
        PlayingSound& playing = D_00696A10[i];
        read_bytes(reinterpret_cast<uint8_t*>(&playing), sizeof playing);
        read_sound(g_playing[i]);
        if (playing.count) playing.sound = &g_playing[i];
        if (playing.state) playing.state = g_pose_state;
    }
    g_fx.count = 4;
    const char* const names[4] = {D_003C9C38, D_003CDD00, D_003CDD30, D_003CDD18};  // em ordem alfabética, como a busca exige
    for (int i = 0; i < 4; ++i) g_fx.entries[i] = {names[i], next_sound(), 0};
    int32_t number = 0;  // o caso já traz o pacote na lista, mas sem o conteúdo
    while (number < D_003F7B28 && std::strcmp(D_005ADA50[number].name, D_003F7618) != 0) ++number;
    if (number >= kLumps) {
        g_ok = false;
        return;
    }
    if (number == D_003F7B28) ++D_003F7B28;
    LoadedLump& lump = D_005ADA50[number];
    std::strcpy(lump.name, D_003F7618);
    lump.content = &g_fx;
    lump.flags = 0;
}

void print_automap() {
    std::printf("mapa %u %d %d %d", bits(D_003F7608), D_003F7610[0], D_003F7610[1], D_003FABA8);
    for (const float value : {D_003FAC78, D_003FAC7C, D_003FAC80, D_003FAC84, D_003FAC88}) std::printf(" %u", bits(value));
    std::printf(" %d %u %u %d", D_003F7C44, fnv(D_005B6BD0, static_cast<size_t>(g_rows) * sizeof D_005B6BD0[0]),
                fnv(D_00682340, sizeof D_00682340), D_003F7F78);
    for (const PlayingSound& playing : D_00696A10) {
        PlayingSound copy = playing;
        const uint32_t sound = original_sound(playing.sound), owner = original_sound(playing.owner);
        std::memcpy(&copy.sound, &sound, 4);
        std::memcpy(&copy.owner, &owner, 4);
        const uint32_t state = playing.state ? 1 : 0;
        std::memcpy(&copy.state, &state, 4);
        std::printf(" %u", fnv(&copy, sizeof copy));
    }
    std::printf("\n");
}

}  // namespace jlh::game

using namespace jlh::game;

extern "C" {

void** level_script_get() { return &g_script_handle; }
int32_t lib_dpcmp(double a, double b) { return (a > b) - (a < b); }  // comparação da libgcc
void* lib_memcpy(void* to, const void* from, int32_t size) { return std::memcpy(to, from, size); }

}
