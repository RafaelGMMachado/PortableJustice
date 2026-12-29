// water_tool: exercita o subsistema da água fora do jogo.
//   water_tool step <entrada> <saida> <passos>   só a FUN_00100000
//   water_tool selftest                          a tarefa "runwater" inteira, com o C de decomp/src
// Entrada: alturas a partir da linha -1 (33 x 40 s16), velocidades a partir da linha -1 (33 x 32 s16) e
// máscara (2 x 32 u16), little-endian. Saída: alturas e velocidades, no mesmo formato.
#include "../../decomp/include/function_names.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "case_io.hpp"
#include "ee_float.hpp"
#include "globals.hpp"

using namespace jlh::game;

namespace {

int step(const char* in_path, const char* out_path, int steps) {
    WaterGrid grid;
    uint16_t mask[2][kWaterSize];
    std::FILE* in = std::fopen(in_path, "rb");
    if (!in) return 1;
    const bool read = std::fread(&grid, sizeof grid, 1, in) == 1 && std::fread(mask, sizeof mask, 1, in) == 1;
    std::fclose(in);
    if (!read) return 1;
    for (int i = 0; i < steps; ++i) water_grid_step(grid.height[1], grid.velocity[1], mask);
    std::FILE* out = std::fopen(out_path, "wb");
    if (!out) return 1;
    const bool written = std::fwrite(&grid, sizeof grid, 1, out) == 1;
    return std::fclose(out) == 0 && written ? 0 : 1;
}

int selftest() {
    static Water waters[2];
    static WaterObject objs[2];
    static WaterEntry entries[2];
    static WaterTable table;
    static WaterObject* handles[2];

    table.entries = entries;
    for (int i = 0; i < 2; ++i) {
        std::memset(objs[i].mask, 0xFF, sizeof objs[i].mask);
        for (auto& column : objs[i].mask[0]) column = 0x7FFF;  // a linha -1 não tem água
        objs[i].column_neighbour = objs[i].row_neighbour = -1;
        objs[i].water = &waters[i];
        entries[i].object = handles[i] = &objs[i];
        waters[i].table = &table;
        waters[i].object = &handles[i];
    }
    objs[0].row_neighbour = 1;
    D_003F8544 = waters;
    D_003F853C = 2;
    D_003F8548 = 2000.0f;
    D_003F854C = 3.0f;
    D_003F8550 = 10;
    D_003F7278 = 1;

    auto still = [](const Water& w) {
        static const WaterGrid zero = {};
        return std::memcmp(&w.grid, &zero, sizeof zero) == 0;
    };
    task_runwater();
    check(still(waters[0]) && still(waters[1]), "sem gerente a tarefa não faz nada");
    D_003F7368 = 1;
    D_003F786C = 1;
    task_runwater();
    check(still(waters[0]) && still(waters[1]), "jogo pausado: a água para");
    D_003F786C = 0;
    for (int frame = 0; frame < 100; ++frame) task_runwater();
    check(!still(waters[0]) && !still(waters[1]), "as gotas criam ondas");

    bool joined = true;
    for (int x = 0; x < kWaterSize; ++x) {
        // [1 + y] = linha y: a 0 de uma superfície repete a 30 da vizinha, e a 31 da vizinha repete a 1
        joined &= waters[0].grid.height[1][x] == waters[1].grid.height[31][x];
        joined &= waters[1].grid.height[32][x] == waters[0].grid.height[2][x];
    }
    check(joined, "a borda acompanha a superfície vizinha");

    D_003F736C = 200;
    task_runwater();
    check(!waters[0].object && !waters[1].object && !objs[0].water, "200 tiques sem uso desligam a superfície");
    return finish();
}

}  // namespace

int main(int argc, char** argv) {
    use_ee_float_rounding();
    const std::string command = argc > 1 ? argv[1] : "";
    if (command == "step" && argc == 5) return step(argv[2], argv[3], std::atoi(argv[4]));
    if (command == "selftest" && argc == 2) return selftest();
    std::fprintf(stderr, "uso: water_tool step <entrada> <saida> <passos> | selftest\n");
    return 2;
}
