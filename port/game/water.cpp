#include "../../decomp/include/function_names.h"
#include "water.hpp"

#include <algorithm>

namespace jlh::game {
namespace {

// Soma e subtração do jogo param no limite de 16 bits em vez de dar a volta. A saturação é feita a cada
// operação, na ordem do original: com valores extremos a ordem muda o resultado.
int16_t sat(int value) { return int16_t(std::clamp(value, -32768, 32767)); }

using Row = int16_t[kWaterSize];

// Cada ponto somado aos vizinhos da direita e da esquerda; fora da grade vale 0.
void sum_row(const int16_t* row, Row& out) {
    for (int x = 0; x < kWaterSize; ++x) {
        const int right = x + 1 < kWaterSize ? row[x + 1] : 0;
        const int left = x > 0 ? row[x - 1] : 0;
        out[x] = sat(sat(row[x] + right) + left);
    }
}

}  // namespace

void water_step(int16_t (*height)[kWaterHeightStride], int16_t (*velocity)[kWaterSize],
                const uint16_t (*mask)[kWaterSize]) {
    // Somas das linhas y-1, y e y+1, feitas com as alturas de antes do passo: a linha y só é escrita
    // depois de a soma dela estar pronta. A linha -1 conta como zero, qualquer que seja o conteúdo.
    Row sums[3] = {};
    Row* above = &sums[0];
    Row* here = &sums[1];
    Row* below = &sums[2];

    for (int y = -1; y < kWaterSize - 1; ++y) {
        const int line = y + 1;
        const uint16_t bit = uint16_t(0x8000u >> (line % 16));
        const uint16_t* wet = mask[line / 16];

        sum_row(height[y + 1], *below);
        for (int x = 0; x < kWaterSize; ++x) {
            const int16_t old = y < 0 ? int16_t(0) : height[y][x];
            const int16_t around = sat(sat(sat((*below)[x] + (*here)[x]) + (*above)[x]) - old);  // 8 vizinhos
            const int16_t pull = int16_t(sat((around >> 3) - old) >> 2);  // puxa para a média deles
            int16_t v = (wet[x] & bit) ? sat(velocity[y][x] + pull) : int16_t(0);

            v = sat(v - (v >> 7));  // perda de força
            velocity[y][x] = v;
            height[y][x] = sat(old + v);
        }

        Row* oldest = above;
        above = here;
        here = below;
        below = oldest;
    }
}

}  // namespace jlh::game

extern "C" void water_grid_step(void* height, void* velocity, void* mask) {
    using namespace jlh::game;
    water_step(static_cast<int16_t (*)[kWaterHeightStride]>(height),
               static_cast<int16_t (*)[kWaterSize]>(velocity),
               static_cast<const uint16_t (*)[kWaterSize]>(mask));
}
