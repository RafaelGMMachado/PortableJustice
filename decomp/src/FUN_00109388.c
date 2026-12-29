/* PhProp: soma uma força aplicada num ponto à força e ao torque acumulados. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Self {
    char pad0[0x10];
    V3 center;      /* 0x10 */
} Self;

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_zero(V3 *r)
{
    r->x = 0.0f;
    r->y = 0.0f;
    r->z = 0.0f;
}

static inline void v3_addto(V3 *r, V3 *a)
{
    r->x += a->x;
    r->y += a->y;
    r->z += a->z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static inline void v3_cross(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

void FUN_00109388(Self *self, V3 *pos, V3 *force, V3 *outForce, V3 *outTorque)
{
    V3 arm;
    V3 torque;
    V3 tmp;

    v3_zero(&arm);
    v3_zero(&torque);
    v3_addto(outForce, force);
    v3_sub(&arm, pos, &self->center);
    v3_cross(&tmp, &arm, force);
    torque = tmp;
    {
        V3 *t = &torque;
        v3_addto(outTorque, t);
    }
}
