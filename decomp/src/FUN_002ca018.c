#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VE { s16 d; s16 i; void *f; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })

typedef V3 *(*PFV3)(void *);

struct Tab { char p0[0x6C]; void *f6C; char p70[0x48]; };   /* 0xB8 por jogador */

extern float sqrtf(float);
extern s32 FUN_002cb708(u32);
extern struct Tab D_006C2D60[];

/* Distância no plano XY entre self e o jogador i (posição = vcall 0x8). */
static inline f32 dist2d(void *self, u32 i)
{
    V3 *p = VCALL(PFV3, self, 0x8);
    V3 *q = VCALL(PFV3, D_006C2D60[i].f6C, 0x8);
    f32 dx = p->x - q->x;
    f32 dy = p->y - q->y;
    return sqrtf(dx * dx + dy * dy);
}

f32 FUN_002ca018(void *self, u32 idx)
{
    if (FUN_002cb708(idx) == 0) {
        s32 h1 = D_006C2D60[1].f6C != 0;
        f32 d0, d1;
        if (D_006C2D60[0].f6C)
            d0 = dist2d(self, 0);
        else
            d0 = 1e8f;
        if (h1)
            d1 = dist2d(self, 1);
        else
            d1 = 1e8f;
        if (d0 < d1)
            return d0;
        return d1;
    }
    if (!D_006C2D60[idx].f6C)
        return 1e8f;
    return dist2d(self, idx);
}
