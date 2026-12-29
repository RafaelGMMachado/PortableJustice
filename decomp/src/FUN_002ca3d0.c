/* Escolhe o jogador mais proximo (plano XY) e age sobre a posicao dele. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    V3 *(*fn)(void *);
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

struct Tab { char p0[0x6C]; Obj *f6C; char p70[0x48]; };   /* 0xB8 por jogador */

extern float sqrtf(float);
extern s32 FUN_002cb708(u32);
extern s32 FUN_002ca5a0(void *, V3 *);
extern struct Tab D_006C2D60[];

static inline V3 *get_pos(Obj *o)
{
    VEnt *e = &o->vt[1];

    return e->fn((char *)o + e->d);
}

static inline f32 dist2d(Obj *self, u32 i)
{
    V3 *p = get_pos(self);
    V3 *q = get_pos(D_006C2D60[i].f6C);
    f32 dx = p->x - q->x;
    f32 dy = p->y - q->y;

    return sqrtf(dx * dx + dy * dy);
}

s32 FUN_002ca3d0(Obj *self, u32 idx)
{
    if (FUN_002cb708(idx) == 0) {
        Obj *p1 = D_006C2D60[1].f6C;
        s32 h1 = p1 != 0;
        Obj *t = D_006C2D60[0].f6C;

        if (t) {
            if (h1) {
                f32 d0 = dist2d(self, 0);
                f32 d1 = dist2d(self, 1);

                if (d0 < d1)
                    t = D_006C2D60[0].f6C;
                else
                    t = D_006C2D60[1].f6C;
            }
            return FUN_002ca5a0(self, get_pos(t));
        }
        if (h1)
            return FUN_002ca5a0(self, get_pos(p1));
    } else {
        Obj *t = D_006C2D60[idx].f6C;

        if (t)
            return FUN_002ca5a0(self, get_pos(t));
    }
    return -1;
}
