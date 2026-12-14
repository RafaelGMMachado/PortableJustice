// water_tool: exercita o subsistema da água fora do jogo.
//   water_tool step <entrada> <saida> <passos>   só a FUN_00100000
//   water_tool selftest                          a tarefa "runwater" inteira, com o C de decomp/src
// Entrada: alturas a partir da linha -1 (33 x 40 s16), velocidades a partir da linha -1 (33 x 32 s16) e
// máscara (2 x 32 u16), little-endian. Saída: alturas e velocidades, no mesmo formato.
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "water.hpp"

using namespace jlh::game;

namespace {

struct Grid {
    int16_t height[kWaterSize + 1][kWaterHeightStride];
    int16_t velocity[kWaterSize + 1][kWaterSize];
};

// Layout de decomp/src/FUN_001b8988.c (ponteiros de 4 bytes: o port é i386).
struct Water;
struct Obj {
    int16_t column_neighbour, pad2, row_neighbour, pad6;
    Water* water;
    int32_t padC;
    uint16_t mask[2][kWaterSize];
};
struct Entry {
    Obj* obj;
    uint8_t pad[0x38];
};
struct Table {
    uint8_t pad[0x24];
    Entry* entries;
};
struct Water {
    Grid grid;
    Table* table;
    int32_t time;
    uint8_t pad1298[8];
    Obj** obj;
    uint8_t pad12A4[0xC];
};
static_assert(sizeof(void*) == 4);
static_assert(offsetof(Obj, mask) == 0x10 && sizeof(Entry) == 0x3C);
static_assert(offsetof(Water, table) == 0x1290 && offsetof(Water, obj) == 0x12A0 && sizeof(Water) == 0x12B0);

int g_failures = 0;

void check(bool ok, const char* name) {
    std::printf("%s %s\n", ok ? "ok" : "FALHOU", name);
    if (!ok) ++g_failures;
}

}  // namespace

// Globais do jogo que o subsistema usa.
extern "C" {
int32_t D_003F7368;  // gerente de que a tarefa "runwater" depende
int32_t D_003F853C;  // quantidade de superfícies
Water* D_003F8544;   // superfícies
float D_003F8548;    // força da gota
float D_003F854C;    // raio da gota
int32_t D_003F8550;  // intervalo máximo entre gotas
int32_t D_003FB178;  // quadros até a próxima gota
int32_t D_003F736C;  // tique atual
uint32_t D_003F7278; // semente do gerador aleatório
char D_003F7D52;     // as quatro seguintes: jogo pausado (FUN_00162de0)
int32_t D_003F786C;
int32_t D_003F6ECC;
char D_003F798C;
void FUN_001bb850(void);
}

namespace {

int step(const char* in_path, const char* out_path, int steps) {
    Grid grid;
    uint16_t mask[2][kWaterSize];
    std::FILE* in = std::fopen(in_path, "rb");
    if (!in) return 1;
    const bool read = std::fread(&grid, sizeof grid, 1, in) == 1 && std::fread(mask, sizeof mask, 1, in) == 1;
    std::fclose(in);
    if (!read) return 1;
    for (int i = 0; i < steps; ++i) FUN_00100000(grid.height[1], grid.velocity[1], mask);
    std::FILE* out = std::fopen(out_path, "wb");
    if (!out) return 1;
    const bool written = std::fwrite(&grid, sizeof grid, 1, out) == 1;
    return std::fclose(out) == 0 && written ? 0 : 1;
}

int selftest() {
    static Water waters[2];
    static Obj objs[2];
    static Entry entries[2];
    static Table table;
    static Obj* handles[2];

    table.entries = entries;
    for (int i = 0; i < 2; ++i) {
        std::memset(objs[i].mask, 0xFF, sizeof objs[i].mask);
        for (auto& column : objs[i].mask[0]) column = 0x7FFF;  // a linha -1 não tem água
        objs[i].column_neighbour = objs[i].row_neighbour = -1;
        objs[i].water = &waters[i];
        entries[i].obj = handles[i] = &objs[i];
        waters[i].table = &table;
        waters[i].obj = &handles[i];
    }
    objs[0].row_neighbour = 1;
    D_003F8544 = waters;
    D_003F853C = 2;
    D_003F8548 = 2000.0f;
    D_003F854C = 3.0f;
    D_003F8550 = 10;
    D_003F7278 = 1;

    auto still = [](const Water& w) {
        static const Grid zero = {};
        return std::memcmp(&w.grid, &zero, sizeof zero) == 0;
    };
    FUN_001bb850();
    check(still(waters[0]) && still(waters[1]), "sem gerente a tarefa não faz nada");
    D_003F7368 = 1;
    D_003F786C = 1;
    FUN_001bb850();
    check(still(waters[0]) && still(waters[1]), "jogo pausado: a água para");
    D_003F786C = 0;
    for (int frame = 0; frame < 100; ++frame) FUN_001bb850();
    check(!still(waters[0]) && !still(waters[1]), "as gotas criam ondas");

    bool joined = true;
    for (int x = 0; x < kWaterSize; ++x) {
        // [1 + y] = linha y: a 0 de uma superfície repete a 30 da vizinha, e a 31 da vizinha repete a 1
        joined &= waters[0].grid.height[1][x] == waters[1].grid.height[31][x];
        joined &= waters[1].grid.height[32][x] == waters[0].grid.height[2][x];
    }
    check(joined, "a borda acompanha a superfície vizinha");

    D_003F736C = 200;
    FUN_001bb850();
    check(!waters[0].obj && !waters[1].obj && !objs[0].water, "200 tiques sem uso desligam a superfície");
    std::printf("%s\n", g_failures ? "resultado: FALHA" : "resultado: ok");
    return g_failures ? 1 : 0;
}

}  // namespace

int main(int argc, char** argv) {
    const std::string command = argc > 1 ? argv[1] : "";
    if (command == "step" && argc == 5) return step(argv[2], argv[3], std::atoi(argv[4]));
    if (command == "selftest" && argc == 2) return selftest();
    std::fprintf(stderr, "uso: water_tool step <entrada> <saida> <passos> | selftest\n");
    return 2;
}
