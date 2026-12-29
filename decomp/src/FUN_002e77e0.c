/* Escolha de ataque pela distancia ao alvo, com sorteio na faixa intermediaria. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct Self Self;

extern u32 D_003F7278;
extern f32 D_003FBCC4;
extern f32 D_003FBCC8;
extern f32 D_003FBCCC;

extern f32 FUN_002ca258(Self *self);
extern void FUN_002e7ea0(Self *self);
extern void FUN_002e8508(Self *self);
extern void FUN_002e8fd0(Self *self);
extern void FUN_002e86e8(Self *self);
extern void FUN_002cb8b0(Self *self);
extern void FUN_002e7dc8(Self *self);

static inline u32 rnd(u32 n) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (D_003F7278 >> 16) % n;
}

void FUN_002e77e0(Self *self) {
    f32 d = FUN_002ca258(self);

    if (d <= D_003FBCC4) {
        FUN_002e7ea0(self);
    } else if (D_003FBCC4 < d && d <= D_003FBCC8) {
        if ((s32)rnd(100) < 70) {
            FUN_002e8508(self);
        } else if ((s32)rnd(100) < 43) {
            FUN_002e8fd0(self);
        }
    } else if (D_003FBCC8 < d && d <= D_003FBCCC) {
        FUN_002e86e8(self);
    } else if (D_003FBCCC < d) {
        FUN_002cb8b0(self);
        FUN_002e7dc8(self);
    }
}
