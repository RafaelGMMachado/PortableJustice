/* FUN_00287670: 10 pares de particulas, um na linha de dir e outro ao acaso em volta de at.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern char D_006C8AD0[];
extern V3 D_004D5838;
extern s32 lib_fixunssfsi(f32);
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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_norm(V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void randvec(V3 *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    do {
        randdir(out);
    } while (out->x * out->x + out->y * out->y + out->z * out->z > 1.0f);
}

void QueenBeeDronePistolEffect_v3(void *self, V3 *at, V3 *dir)
{
    V3 pos;
    V3 n;
    V3 mid;
    V3 a;
    V3 b;
    V3 u;
    V3 r;
    f32 k;
    s32 i;

    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    n = *dir;
    v3_norm(&n);
    mid = n;
    k = 1.0f;
    for (i = 0; i < 10; i++) {
        v3_mul(&a, &n, k);
        k -= 1.0f;
        v3_add(&mid, at, &a);
        pos = mid;
        particle_add(D_006C8AD0, &pos, &D_004D5838, 0.0f);
        randvec(&r);
        u = r;
        v3_mul(&b, &u, 5.0f);
        v3_add(&mid, at, &b);
        pos = mid;
        particle_add(D_006C8AD0, &pos, &D_004D5838, 0.0f);
    }
}
