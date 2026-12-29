/* FUN_00113b48: relaxacao de 4 molas entre os pontos p e os alvos q. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern f32 sqrtf(f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *o, V3 *a, V3 *b)
{
    v3_set(o, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_addto(V3 *v, V3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static inline void v3_subfrom(V3 *v, V3 *a)
{
    v->x -= a->x;
    v->y -= a->y;
    v->z -= a->z;
}

static inline f32 v3_len(V3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void FUN_00113b48(void *self, V3 *p, V3 *q, f32 *k, f32 *rest)
{
    V3 d[4];
    f32 c[4];
    V3 t;

    {
        V3 *v = d;
        s32 n = 3;

        do {
            v3_set(v, 0.0f, 0.0f, 0.0f);
            n--;
            v++;
        } while (n != -1);
    }
    v3_sub(&t, &p[0], &q[0]);
    d[0] = t;
    v3_sub(&t, &p[1], &q[1]);
    d[1] = t;
    v3_sub(&t, &p[2], &q[2]);
    d[2] = t;
    v3_sub(&t, &p[3], &q[3]);
    d[3] = t;
    c[0] = k[0] * (1.0f / v3_len(&d[0]) - rest[0]);
    c[1] = k[1] * (1.0f / v3_len(&d[1]) - rest[1]);
    c[2] = k[2] * (1.0f / v3_len(&d[2]) - rest[2]);
    c[3] = k[3] * (1.0f / v3_len(&d[3]) - rest[3]);
    v3_scale(&d[0], c[0]);
    v3_scale(&d[1], c[1]);
    v3_scale(&d[2], c[2]);
    v3_scale(&d[3], c[3]);
    v3_addto(&p[0], &d[0]);
    v3_subfrom(&p[0], &d[1]);
    v3_subfrom(&p[0], &d[3]);
    v3_addto(&p[1], &d[1]);
    v3_subfrom(&p[1], &d[2]);
    v3_addto(&p[2], &d[2]);
    v3_subfrom(&p[2], &d[0]);
    v3_addto(&p[3], &d[3]);
}
