#include "../include/function_names.h"
#include "../include/common.h"

/* Solta 4 partículas em volta de `pos` (raio 5) e uma quinta com velocidade aleatória 100. */

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern V3 D_004D5838;
extern char D_006C82E8[];
extern char D_006C8340[];

extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 lib_fixunssfsi(f32);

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

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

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

static inline void v3_norm(V3 *out, V3 *v0)
{
    f32 s = invsqrt(v0->x * v0->x + v0->y * v0->y + v0->z * v0->z);

    v3_scale(v0, s);
    *out = *v0;
}

void FHeadMouthEffect_v3(void *self, V3 *pos)
{
    V3 v;
    V3 t;
    V3 r;
    V3 r2;
    s32 i;

    v3_set(&v, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < 4; i++) {
        randvec(&r);
        t = r;
        v3_scale(&t, 5.0f);
        v3_add(&r, pos, &t);
        v = r;
        particle_add(D_006C82E8, &v, &D_004D5838, 0.0f);
    }
    randvec(&r2);
    t = r2;
    v3_norm(&r2, &t);
    v3_scale(&t, 100.0f);
    particle_add(D_006C8340, pos, &t, 0.0f);
}
