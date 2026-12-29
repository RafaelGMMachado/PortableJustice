#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

extern f32 sqrtf(f32);
extern void particle_add(void *, V3 *, void *, f32);
extern char D_006C9260[];
extern char D_004D5838[];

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

static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3norm(V3 *v)
{
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v3scale(v, v, inv);
}

void SpaceLaserTurretParticleEffect_v3(void *self, V3 *pos, V3 *vel)
{
    s32 i;
    f32 k;
    V3 dir = *vel;

    v3norm(&dir);
    k = 0.0f;
    for (i = 0; i < 20; i++) {
        V3 p;
        V3 t;

        v3set(&t, dir.x * k, dir.y * k, dir.z * k);
        v3add(&p, pos, &t);
        particle_add(D_006C9260, &p, D_004D5838, 0.0f);
        k -= 1.0f;
    }
}
