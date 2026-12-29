/* Conta os quadros seguidos em que o dono está a menos de sqrt(2.5) do alvo no plano XY. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; V3 *(*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Self {
    Obj *owner;
    s32 pad4;
    s32 pad8;
    s32 count;
    s32 pad10;
    V3 target;
} Self;

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

void FUN_0030f290(Self *self)
{
    Obj *o = self->owner;
    VEnt *e = &o->vt[1];
    V3 d;

    v3_sub(&d, e->fn((char *)o + e->delta), &self->target);
    if (d.x * d.x + d.y * d.y < 2.5f) {
        self->count++;
    } else {
        self->count = 0;
    }
}
