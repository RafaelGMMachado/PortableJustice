#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

extern f32 sqrtf(f32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern char D_006CBEF0[];

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}

void FUN_002ddd70(void *self, V3 *from, V3 *to)
{
    V3 a = *from;
    V3 b = *to;
    V3 p;
    V3 step;
    f32 len;
    f32 inv;
    f32 k;
    V3 *pa = &a;
    V3 *pb = &b;

    v3sub(&p, pb, pa);
    len = sqrtf(p.x * p.x + p.y * p.y + p.z * p.z);
    inv = 1.0f / len;
    p = a;
    v3sub(&step, pb, pa);
    v3scale(&step, &step, inv);
    v3scale(&step, &step, 2.0f);
    for (k = 0.0f; k < len; k += 2.0f) {
        V3 zero;

        v3set(&zero, 0.0f, 0.0f, 0.0f);
        particle_add(D_006CBEF0, &p, &zero, zero.x);
        v3add(&p, &p, &step);
    }
}
