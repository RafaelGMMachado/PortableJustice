/* FUN_00197408: estado 1: guarda os dois parâmetros e sorteia a amplitude (com sinal) e a fase. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct {
    char pad00[0x24];
    s32 state;      /* 0x24 */
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 amp;        /* 0x34 */
    f32 phase;      /* 0x38 */
} Obj;

extern struct { u32 seed; } D_003F7278;

static inline s32 irand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frnd(void) { return irand() * (1.0f / 65536.0f); }

void FUN_00197408(Obj *self, f32 a, f32 b)
{
    self->state = 1;
    self->f30 = a;
    self->f28 = b;
    self->amp = frnd() * 8.0f - 4.0f + 4.0f;
    if (irand() & 1) {
        self->amp = -self->amp;
    }
    self->f2C = 0.0f;
    self->phase = frnd() - 0.5f;
}
