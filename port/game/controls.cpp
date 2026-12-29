#include "../../decomp/include/function_names.h"
#include "controls.hpp"

#include <cstdio>

extern "C" void FUN_0031cde8(int32_t pad, int32_t* port, int32_t* slot);
extern "C" int32_t scePadSetActDirect(int32_t port, int32_t slot, const uint8_t* data);  // scePadSetActDirect

namespace jlh::game {

PadData g_pad_data[kPads];

extern "C" {

// Devolve 1 e preenche o buffer do jogo: botões (1 = apertado), os dois sticks e a pressão de L1 e R1.
// Sem controle, deixa os sticks no centro e devolve 0.
int32_t pad_read(int32_t pad, PadOutput* out) {
    int32_t port, slot;
    FUN_0031cde8(pad, &port, &slot);
    const bool read = slot < D_003F9EB0[port] && pad >= 0 && pad < kPads && g_pad_data[pad].present;
    for (uint8_t& axis : out->sticks) axis = 0x80;
    if (!read) return 0;
    const uint8_t* data = g_pad_data[pad].bytes;
    out->buttons = static_cast<uint16_t>(~(data[2] << 8 | data[3]));
    out->sticks[0] = data[6];
    out->sticks[1] = data[7];
    out->sticks[2] = data[4];
    out->sticks[3] = data[5];
    out->pressure_l1 = data[0x10];
    out->pressure_r1 = data[0x11];
    return 1;
}

// Nome de cada porta: o número dela e, com multitap, a letra da entrada.
void pad_set_names() {
    for (int32_t i = 0; i < 2; ++i) {
        int32_t port, slot;
        FUN_0031cde8(i, &port, &slot);
        char* name = D_005ECA50[i].name;
        if (D_003F9EB0[port] >= 2)
            std::snprintf(name, sizeof D_005ECA50[i].name, "%d-%c", port + 1, D_003FAF90[slot] + 'A');
        else
            std::snprintf(name, sizeof D_005ECA50[i].name, "%d", D_003FAF90[port] + 1);
    }
}

// Desliga os dois motores dos dois jogadores (assembly no original).
void pad_stop_vibration() {
    D_003FBF60[0] = D_003FBF60[1] = 0;
    for (int32_t i = 0; i < 2; ++i) {
        D_006D1140[i] = {D_003FBF60[1], D_003FBF60[0]};
        int32_t port, slot;
        FUN_0031cde8(i, &port, &slot);
        if (slot < D_003F9EB0[port]) scePadSetActDirect(port, slot, D_003FBF60);
    }
}

}
}  // namespace jlh::game
