/* FUN_00290300: emite 100 particulas (D_006C99F0) em volta de at (ate 5), velocidade ate 17.0 */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern char D_006C99F0[];
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_001adf40(V3 *, s32, s32, s32, s32, f32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* sorteia um vetor na esfera unitária */
static inline void randdir(V3 *out)
{
    do {
        out->x = 2.0f * frand() - 1.0f;
        out->y = 2.0f * frand() - 1.0f;
        out->z = 2.0f * frand() - 1.0f;
    } while (out->x * out->x + out->y * out->y + out->z * out->z > 1.0f);
}

static inline void randvec(V3 *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    randdir(out);
}

static inline void v3mul(V3 *v, f32 k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void v3sum(V3 *out, V3 *a, V3 *b)
{
    v3set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3scale(V3 *out, V3 *a, f32 k)
{
    v3set(out, a->x * k, a->y * k, a->z * k);
}

void BatarangEffect_v5(void *self, V3 *at)
{
    V3 pos;
    V3 vel;
    V3 t;
    V3 u;
    V3 v;
    s32 i;

    for (i = 0; i < 100; i++) {
        randvec(&u);
        t = u;
        v3scale(&vel, &t, 2.1f);
        v3sum(&pos, at, &vel);
        randvec(&v);
        t = v;
        v3scale(&vel, &t, 17.0f);
        particle_add(D_006C99F0, &pos, &vel, 0.0f);
    }
    FUN_001adf40(at, 20, 0, 0, 0, 10.0f);
}
