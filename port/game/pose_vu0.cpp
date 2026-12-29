// Os dois microprogramas da VU0 que montam a pose (FUN_00105950), refeitos em C++ na mesma ordem de contas, porque cada soma e produto do
// console é cortado (ver ee_float.hpp).
#include <cstdint>
#include <cstring>

namespace {

// Matrizes 3x4 dos ossos abertos, por profundidade: na VU0, três linhas de quatro floats a partir do endereço 0.
constexpr int kDepths = 256 / 3;
float g_open_bones[kDepths][3][4];

int16_t fixed(float value) {  // ftoi e ppach: satura em 32 bits e fica com a metade de baixo
    if (value >= 2147483648.0f) return -1;
    if (value <= -2147483648.0f) return 0;
    return static_cast<int16_t>(static_cast<int32_t>(value));
}

}  // namespace

extern "C" {

// Microprograma 0x10: a identidade na profundidade 0.
void pose_start() {
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 4; ++column) g_open_bones[0][row][column] = row == column ? 1.0f : 0.0f;
}

// Microprograma 0x20: a matriz do osso (quaternion e posição) vezes a do pai, guardada para os filhos; com o osso levado da
// posição de repouso para a origem (`base`, em 1/64), sai em ponto fixo: giro em 1/4096 e posição em 1/64.
// `parent`: a linha em que a matriz do pai começa.
void pose_bone(const int16_t* base, const float* pose, int32_t parent, int16_t* matrix) {
    const float x = pose[0], y = pose[1], z = pose[2], w = pose[3];
    const float x2 = x + x, y2 = y + y, z2 = z + z;
    const float xx = x * x2, wx = w * x2;
    const float xy = x * y2, yy = y * y2, wy = w * y2;
    const float xz = x * z2, yz = y * z2, zz = z * z2, wz = w * z2;
    // Os termos que multiplicam cada linha do pai, com a posição na quarta coluna.
    const float local[3][4] = {{1.0f - yy - zz, xy - wz, xz + wy, pose[4]},
                               {xy + wz, 1.0f - xx - zz, yz - wx, pose[5]},
                               {xz - wy, yz + wx, 1.0f - xx - yy, pose[6]}};
    if (parent < 0 || parent / 3 + 1 >= kDepths) return;  // sairia da memória da VU0; não acontece com ossos de verdade
    const auto& from = g_open_bones[parent / 3];
    auto& to = g_open_bones[parent / 3 + 1];
    const float rest[3] = {base[0] / 64.0f, base[1] / 64.0f, base[2] / 64.0f};
    float result[3][4];
    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 4; ++column)
            result[row][column] = local[0][column] * from[row][0] + local[1][column] * from[row][1] +
                                  local[2][column] * from[row][2] + (column == 3 ? from[row][3] : 0.0f);
    }
    std::memcpy(to, result, sizeof result);
    for (int row = 0; row < 3; ++row) {
        const float* r = result[row];
        const float moved = rest[0] * r[0] + rest[1] * r[1] + rest[2] * r[2] + r[3];
        for (int column = 0; column < 3; ++column) matrix[4 * row + column] = fixed(r[column] * 4096.0f);
        matrix[4 * row + 3] = fixed(moved * 4.0f * 16.0f);
    }
}
}
