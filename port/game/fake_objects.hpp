// Objetos falsos: as tarefas do jogo percorrem as listas reais, e atualizar, destruir e desenhar só registram a
// chamada. Cada classe do jogo tem os seus métodos, ainda não ligados.
#pragma once
#include <vector>

#include "case_io.hpp"

namespace jlh::game {

// O que as tarefas leem de um objeto do jogo; o resto é do objeto falso. A posição e a altura são lidas pelos
// métodos do herói (FUN_00388870 e func_00388888).
struct Object {
    const VtableEntry* vtable;
    int16_t angle;           // para onde o herói olha (lido pela câmera)
    uint8_t pad6[6];
    float tall;              // altura do herói (lida pela câmera)
    uint8_t radius, height;
    uint8_t pad12[0x1A];
    int32_t name;
    uint8_t pad30[8];
    Vec3 position;
    uint8_t pad44[0xC];
    uint64_t flags;
    const VtableEntry* model_vtable;  // o modelo falso começa aqui
    uint32_t key, colour;
    float cape_time;  // copiado para cape_time_used quando a capa anda (hipótese)
    std::vector<ObjectNode*> nodes;
    float reach;  // raio do objeto, lido pelo método 5 (mapa)
    uint8_t pad78[0x158];
    uint64_t marked;  // bit 31: o inimigo aparece no mapa
    uint8_t pad1D8[0x190];
    int32_t player;  // do herói
    uint8_t pad36C[0x60];
    int32_t boost;  // com o bônus ligado, a barra de pontos pisca (hipótese)
    uint8_t pad3D0[8];
    int16_t extra_life;  // mostra a barra de vida reserva (hipótese)
    uint8_t pad3DA[0xBA];
    float cape_time_used;
    uint8_t pad498[4];
    void* cape;
    uint8_t pad4A0[0x2DC];
    void *model, *material;
    int32_t target;  // só do objeto falso: ao ser atualizado, tira este objeto das listas; 0 = nenhum
};
static_assert(offsetof(Object, marked) == 0x1D0 && offsetof(Object, player) == 0x368);
static_assert(offsetof(Object, cape_time) == 0x64 && offsetof(Object, cape_time_used) == 0x494 && offsetof(Object, cape) == 0x49C);
static_assert(offsetof(Object, model) == 0x77C && offsetof(Object, material) == 0x780);
static_assert(offsetof(Object, boost) == 0x3CC && offsetof(Object, extra_life) == 0x3D8);
static_assert(offsetof(Object, radius) == 0x10 && offsetof(Object, name) == 0x2C && offsetof(Object, flags) == 0x50);
static_assert(offsetof(Object, angle) == 4 && offsetof(Object, tall) == 0xC && offsetof(Object, position) == 0x38);

extern std::vector<Object> g_objects;

void start_objects(size_t count);
void append(ObjectNode** head, Object& object);  // no fim da lista
void read_objects();
void print_objects();       // chamadas, estado, fila de desenho e tremor
void print_object_lists();

}  // namespace jlh::game
