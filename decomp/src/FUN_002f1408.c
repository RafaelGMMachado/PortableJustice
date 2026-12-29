/* FUN_002f1408: passo de um estado de animacao: no primeiro quadro pode tocar uma variante
 * sorteada; depois decide entre encerrar, repetir ou trocar. Nomes sao hipoteses. */
#include "../include/common.h"

asm(".extern D_003FBD10, 4");

typedef struct Self {
    char pad0[0x490];
    s32 frame;
} Self;

extern struct { u32 seed; } D_003F7278;
extern f32 D_003FBD04;
extern f32 D_003FBD10;
extern char D_003E89D8[];

extern f32 FUN_002ca018(Self *, s32);
extern void FUN_002cae10(Self *, char *);
extern void FUN_002f19f8(Self *);
extern void FUN_002f1868(Self *);
extern void FUN_002ca790(Self *, s32, s32);

static inline u32 rnd(void) {
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline s32 gt(s32 a, s32 b) {
    return a > b;
}

void FUN_002f1408(Self *self) {
    f32 t = FUN_002ca018(self, 3);

    if (self->frame == 1) {
        if (D_003FBD04 < t && t < D_003FBD10) {
            if ((s32)(rnd() % 100) < 75) {
                FUN_002cae10(self, D_003E89D8);
            }
        }
    } else if (t < D_003FBD04) {
        FUN_002f19f8(self);
    } else if (D_003FBD04 < t && gt(self->frame, 0xB4)) {
        FUN_002f1868(self);
    } else {
        FUN_002ca790(self, 3, 0);
    }
}
