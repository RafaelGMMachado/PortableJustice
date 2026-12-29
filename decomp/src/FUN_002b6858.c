/* StandardSteering: refaz a rota se o alvo andou mais de 60 desde a última vez. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Self {
    char pad0[0x8C];
    V3 last;    /* 0x8C */
} Self;

extern f32 sqrtf(f32);
extern void FUN_002b6938(Self *, Obj *);

static inline V3 *get_pos(Obj *o)
{
    VEnt *e = &o->vt[9];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 dist2d(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return sqrtf(dx * dx + dy * dy);
}

s32 FUN_002b6858(Self *self, Obj *o)
{
    s32 r;

    if (!(dist2d(&self->last, get_pos(o)) > 60.0f)) {
        r = 0;
    } else {
        FUN_002b6938(self, o);
        self->last = *get_pos(o);
        r = 1;
    }
    return r;
}
