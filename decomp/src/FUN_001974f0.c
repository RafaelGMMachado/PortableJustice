/* FUN_001974f0: estado 2 da corda: zera o tempo e sorteia a amplitude (com sinal) e a fase. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct {
    char pad00[0x24];
    s32 state;      /* 0x24 */
    char pad28[0x14];
    f32 dur;        /* 0x3C */
    f32 f40;
    f32 f44;
    f32 amp;        /* 0x48 */
    f32 phase;      /* 0x4C */
} Obj;

extern struct { u32 seed; } D_003F7278;

static inline s32 irand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frnd(void) { return irand() * (1.0f / 65536.0f); }

void FUN_001974f0(Obj *self, f32 a)
{
    self->state = 2;
    self->dur = a;
    self->f44 = 0.0f;
    self->amp = frnd() * 12.0f - 6.0f + 12.0f;
    if (irand() & 1) {
        self->amp = -self->amp;
    }
    self->f40 = 0.0f;
    self->phase = frnd() - 0.5f;
}
