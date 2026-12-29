#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    char pad[0x118];
    char rot[0x1EC - 0x118];    /* 0x118 */
    V3 pos;                     /* 0x1EC */
    V3 ang;                     /* 0x1F8 */
} Self;

extern void FUN_001423f8(V3 *out, void *rot, V3 *in);

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void v3_scale(V3 *r, V3 *a, f32 k)
{
    r->x = a->x * k;
    r->y = a->y * k;
    r->z = a->z * k;
}

static inline void v3_cross(V3 *r, V3 *a, V3 *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

static inline void v3_add(V3 *r, V3 *a)
{
    r->x += a->x;
    r->y += a->y;
    r->z += a->z;
}

void FUN_00270b18(Self *self, V3 *spin, V3 *move)
{
    V3 axis;
    V3 turn;
    V3 vel;
    V3 t;
    V3 u;

    v3_zero(&axis);
    v3_zero(&turn);
    v3_zero(&vel);
    v3_scale(&t, spin, 0.025641026f);
    vel = t;
    FUN_001423f8(&axis, self->rot, move);
    v3_cross(&u, &vel, &axis);
    turn = u;
    v3_add(&self->pos, move);
    v3_add(&self->ang, &turn);
}
