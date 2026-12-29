/* Hipotese: rajada de 50 particulas em direcoes aleatorias (velocidade 35) a partir de `at`;
 * 1 em cada 4 ganha uma segunda particula. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern char D_006C88C0[];
extern char D_006C8918[];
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

void RoboMissleEffect_v5(void *self, V3 *at)
{
    V3 vel;
    V3 n;
    V3 t;
    s32 i;

    for (i = 0; i < 50; i++) {
        randvec(&t);
        n = t;
        v3_norm(&n);
        vel = n;
        v3_scale(&vel, 35.0f);
        particle_add(D_006C88C0, at, &vel, 0.0f);
        if (rnd() % 100 < 25)
            particle_add(D_006C8918, at, &vel, 0.0f);
    }
}
