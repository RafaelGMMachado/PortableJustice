// Os sprites do chão (marcas e ondas): a tarefa "drawFloorSprites" (FUN_0014be00) é o C de decomp/src, que monta o mesmo
// pacote do original, com uma referência para cada bloco à vista.
//
// Provisório:
// - enviar o pacote ao GS (FUN_0011a3e0, em world.cpp), e com ele o programa da VU1, é do renderizador;
// - os blocos e as ondas vêm do caso: quem os cria (FUN_0014b5a0, FUN_0014b9a0 e FUN_0014bc88) não foi portado;
// - os dois valores do registrador ZBUF do GS (D_003F72A0 e D_003F72A8) também: são da partida do renderizador.
#include "floor.hpp"

#include <cstdio>

#include "case_io.hpp"
#include "globals.hpp"
#include "particle_draw.hpp"

namespace jlh::game {
namespace {

int tile_number(const FloorTile* tile) { return tile ? static_cast<int>(tile - D_00561A50) : -1; }
uint8_t* tile_bytes() { return reinterpret_cast<uint8_t*>(D_00561A50); }

}  // namespace

void read_floor() {
    D_003F73E0 = static_cast<int8_t>(next());
    for (int32_t* value : {&D_003F73D8, &D_003F73F0, &D_003F7360, &D_003FAAE0}) *value = next();
    D_003F72A0 = static_cast<int64_t>(next_wide());
    D_003F72A8 = static_cast<int64_t>(next_wide());
    D_00561900.stamp = next();
    D_00561900.texture = particle_texture_from(static_cast<uint32_t>(next()));
    if (D_003FAAE0) {  // já montada por FUN_00177078
        D_00561900.lump = D_003CBC28;
        D_00561900.name = D_003CBC38;
    }
    for (int32_t count = next(0, kFloorTiles); g_ok && count > 0; --count) {
        const int32_t cell = next(0, kFloorGrid * kFloorGrid - 1);
        FloorTile& tile = D_00561A50[next(0, kFloorTiles - 1)];
        read_bytes(reinterpret_cast<uint8_t*>(&tile), sizeof tile);
        D_00571A50[cell / kFloorGrid][cell % kFloorGrid] = &tile;
    }
    const int32_t fading = next(-1, kFloorTiles - 1);
    D_003F73DC = fading < 0 ? nullptr : &D_00561A50[fading];
    for (FloorWave& wave : D_00561910) {
        wave.type = static_cast<int8_t>(next());
        const int32_t at = next(-1, static_cast<int32_t>(sizeof D_00561A50) - 4);
        wave.out = at < 0 ? nullptr : reinterpret_cast<int16_t*>(tile_bytes() + at);
        wave.angle = static_cast<int16_t>(next());
        wave.size = next_float();
        wave.end = next_float();
    }
}

void print_floor() {
    uint32_t hash = 0x811C9DC5;
    int tiles = 0;
    for (const auto& row : D_00571A50)
        for (const FloorTile* tile : row) {
            if (!tile) continue;
            ++tiles;
            for (size_t i = 0; i < sizeof *tile; ++i) hash = (hash ^ reinterpret_cast<const uint8_t*>(tile)[i]) * 0x01000193;
        }
    std::printf("chao %d %d %d %d,%u %d %u %d", D_003F73D8, D_003F73F0, D_003FAAE0, D_00561900.stamp,
                particle_texture(D_00561900.texture), tiles, hash, tile_number(D_003F73DC));
    for (const FloorWave& wave : D_00561910)
        std::printf(" %d,%u", wave.out ? static_cast<int>(reinterpret_cast<uint8_t*>(wave.out) - tile_bytes()) : -1, bits(wave.size));
    std::printf("\n");
}

}  // namespace jlh::game
