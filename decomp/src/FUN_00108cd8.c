/* PhProp: velocidade de um ponto do corpo, w x r + p / m. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct PhProp {
    f32 invMass;    /* 0x00 */
    char pad4[0xC];
    V3 pos;         /* 0x10 */
    char pad1C[0x10];
    V3 momentum;    /* 0x2C */
    char pad38[0x54];
    V3 spin;        /* 0x8C */
} PhProp;

static inline void v3_zero(V3 *v)
{
    v->x = 0;
    v->y = 0;
    v->z = 0;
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

static inline void v3_scale(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_cross(V3 *r, V3 *a, V3 *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

static inline void v3_inc(V3 *r, V3 *a)
{
    r->x += a->x;
    r->y += a->y;
    r->z += a->z;
}

void FUN_00108cd8(PhProp *self, V3 *point, V3 *out)
{
    V3 r;
    V3 t;
    V3 c;

    v3_zero(&r);
    v3_sub(&t, point, &self->pos);
    r = t;
    v3_zero(&c);
    v3_cross(&c, &self->spin, &r);
    *out = c;
    v3_scale(&t, &self->momentum, self->invMass);
    v3_inc(out, &t);
}
