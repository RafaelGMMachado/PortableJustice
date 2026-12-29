/* FUN_00297f10: rajada de particulas em volta de `at`, proporcional ao raio (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern char D_006CA5A0[];
extern char D_006CA5F8[];
extern void particle_add(void *, V3 *, V3 *, f32);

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

/* sorteia um vetor na esfera unitaria */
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

static inline void v3scale(V3 *out, V3 *a, f32 k)
{
    v3set(out, a->x * k, a->y * k, a->z * k);
}

static inline void v3sum(V3 *out, V3 *a, V3 *b)
{
    v3set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

void FUN_00297f10(V3 *at, f32 size)
{
    V3 pos;
    V3 vel;
    V3 off;
    V3 t;
    s32 i;
    s32 j;
    s32 n = (s32)(size * 1.2f);

    for (i = 0; i < n; i++) {
        randvec(&t);
        off = t;
        v3scale(&vel, &off, size);
        v3sum(&pos, at, &vel);
        for (j = 0; j < 2; j++) {
            randvec(&vel);
            v3mul(&vel, 20.0f);
            vel.z += 10.0f;
            particle_add(D_006CA5A0, &pos, &vel, 0.0f);
            if (rnd() % 10 == 0) {
                v3mul(&vel, 0.25f);
                particle_add(D_006CA5F8, &pos, &vel, 0.0f);
            }
        }
    }
}
