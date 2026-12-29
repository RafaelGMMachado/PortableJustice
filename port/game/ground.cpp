// A grade de colisão do mapa: células de 160 unidades com listas de peças, e o mapa de alturas de cada peça. Achar as
// peças (FUN_001b5360) e a altura (FUN_001b5ec0) é o C de decomp/src; a grade vem do caso, porque a carga da fase não
// foi portada.
#include "../../decomp/include/function_names.h"
#include "ground.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

#include "case_io.hpp"
#include "globals.hpp"

namespace jlh::game {
namespace {

struct HeightMap {
    uint8_t pad0[0x40];
    int32_t box[4];  // x, y, largura e altura
    int16_t lowest, highest;
    int16_t heights[2];
};
static_assert(offsetof(HeightMap, heights) == 0x54);
struct Piece {
    int16_t box[4];
    int32_t mark;  // última busca que a achou
    HeightMap* heights;
    uint8_t pad10[0x14];
};
static_assert(sizeof(Piece) == 0x24);

std::vector<std::vector<int32_t>> g_height_maps;  // de 32 bits só pelo alinhamento
std::vector<Piece> g_pieces;
std::vector<int16_t> g_lists;
std::vector<int16_t*> g_cells;
void* g_ground_map;

}  // namespace

void read_ground() {
    D_003F8578 = next();
    const int32_t box[4] = {next(), next(), next(0, 4096), next(0, 4096)};
    g_height_maps.assign(next(0, 65536), {});
    for (auto& map : g_height_maps) {
        const int32_t size = next(0, 1 << 24);
        map.assign(0x40 / 4 + (size + 3) / 4 + 1, 0);
        read_bytes(reinterpret_cast<uint8_t*>(map.data()) + 0x40, size);
    }
    g_pieces.assign(next(0, 65536), Piece{});
    for (Piece& piece : g_pieces) {
        read_bytes(reinterpret_cast<uint8_t*>(&piece), sizeof piece);
        const int32_t number = next(-1, static_cast<int32_t>(g_height_maps.size()) - 1);
        piece.heights = number < 0 ? nullptr : reinterpret_cast<HeightMap*>(g_height_maps[number].data());
    }
    std::vector<size_t> starts;
    g_lists.clear();
    for (int32_t i = 0; g_ok && i < box[2] * box[3]; ++i) {
        starts.push_back(g_lists.size());
        for (int32_t count = next(0, 65536); g_ok && count > 0; --count)
            g_lists.push_back(static_cast<int16_t>(next(0, static_cast<int32_t>(g_pieces.size()) - 1)));
        g_lists.push_back(-1);
    }
    g_cells.clear();
    for (const size_t start : starts) g_cells.push_back(&g_lists[start]);
    g_ground_map = set_map_ground(box, g_cells.data(), g_pieces.data());
}

void print_ground() {
    uint32_t hash = 0x811C9DC5;
    for (const Piece& piece : g_pieces) hash = (hash ^ static_cast<uint32_t>(piece.mark)) * 0x01000193;
    std::printf("chao %d %u\n", D_003F8578, hash);
}

int32_t ground_heights() {
    read_ground();
    const int32_t points = next(0, 1 << 20);
    for (int32_t i = 0; g_ok && i < points; ++i) {
        const Vec3 at = next_vec3();
        const float radius = next_float();
        if (g_ok) std::printf("%u\n", bits(world_ground_height(g_ground_map, &at, radius)));
    }
    print_ground();
    return g_ok ? 0 : 1;
}

}  // namespace jlh::game

extern "C" float lib_ceilf(float value) { return std::ceil(value); }  // ceilf
