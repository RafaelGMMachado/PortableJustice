#include "../include/common.h"

/* Sorteia um inteiro de 0 a 99 (gerador linear congruente do jogo). */
extern u32 D_003F7278;

s32 func_002605E8(void) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (s32)((f32)(s32)(D_003F7278 >> 16) * 0.0000152587890625f * 100.0f);
}
