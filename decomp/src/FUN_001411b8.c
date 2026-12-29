/* Ponto `t` da curva de Hermite entre p0 e p1, com as tangentes m0 e m1. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

static inline void scale(V3 *r, const V3 *v, f32 k)
{
    r->x = v->x * k;
    r->y = v->y * k;
    r->z = v->z * k;
}

void FUN_001411b8(f32 t, const V3 *p0, const V3 *p1, const V3 *m0, const V3 *m1, V3 *out)
{
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    V3 a, b, c, d;
    f32 k;

    k = 2.0f * t3 - 3.0f * t2 + 1.0f;
    scale(&a, p0, k);
    k = -2.0f * t3 + 3.0f * t2;
    scale(&b, p1, k);
    k = t3 - 2.0f * t2 + t;
    scale(&c, m0, k);
    k = t3 - t2;
    scale(&d, m1, k);

    out->x = a.x + b.x + c.x + d.x;
    out->y = a.y + b.y + c.y + d.y;
    out->z = a.z + b.z + c.z + d.z;
}
