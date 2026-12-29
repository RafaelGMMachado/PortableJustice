#include "../include/common.h"

/* Posiciona o objeto ao lado do alvo, do lado oposto a `owner`, com suavização opcional. */

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
    s16 angle;           /* 0x04 */
} Obj;

typedef struct Self {
    char pad000[0x124];
    V3 last;             /* 0x124 */
    char pad130[0xC];
    Obj *owner;          /* 0x13C */
    Obj *target;         /* 0x140 */
} Self;

extern f32 FUN_00142d50(s16);
extern f32 FUN_00142c98(s16);

static inline V3 *vpos(Obj *o)
{
    VEnt *e = &o->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vheight(Obj *o)
{
    VEnt *e = &o->vt[5];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

void FUN_001e0f58(Self *self, s32 smooth)
{
    V3 pos;
    V3 other;
    V3 side;
    V3 d;
    V3 q;
    V3 tmp;
    V3 off;
    V3 dir;
    V3 lift;

    pos = *vpos(self->owner);
    other = *vpos(self->target);
    {
        Obj *t = self->target;
        f32 s = FUN_00142d50(t->angle);
        f32 c = FUN_00142c98(t->angle);

        v3_set(&side, s, -c, 0.0f);
    }
    v3_sub(&d, &other, &pos);
    if (0.0f < side.x * d.x + side.y * d.y + side.z * d.z) {
        v3_set(&q, -side.x, -side.y, -side.z);
        side = q;
    }
    {
        Obj *t = self->target;
        f32 c = FUN_00142c98(t->angle);
        f32 s = FUN_00142d50(t->angle);

        v3_set(&dir, c, s, 0.0f);
        v3_mul(&off, &dir, 12.0f);
    }
    v3_sub(&tmp, &other, &off);
    v3_mul(&lift, &side, vheight(self->target) + 24.0f);
    v3_add(&q, &tmp, &lift);
    v3_sub(&tmp, &q, &pos);
    d = tmp;
    pos = q;
    if (smooth) {
        v3_sub(&tmp, &pos, &self->last);
        d = tmp;
        if (d.x * d.x + d.y * d.y > 144.0f) {
            v3_sub(&dir, &pos, &self->last);
            v3_mul(&off, &dir, 0.2f);
            v3_add(&tmp, &self->last, &off);
            pos = tmp;
        }
    }
    self->last = pos;
}
