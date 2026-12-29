#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern char D_006C8AD0[];
extern char D_006C8B80[];
extern char D_006C8BD8[];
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

/* 12 vezes: uma particula ao acaso em volta de at (raio 7), uma em at e outra com raio 12. */
void QueenBeeGoopShot_v3(void *self, V3 *at, V3 *dir)
{
    V3 pos;
    V3 n;
    V3 mid;
    V3 b;
    V3 u;
    V3 r;
    V3 r2;
    s32 i;

    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    n = *dir;
    v3_norm(&n);
    mid = n;
    for (i = 0; i < 12; i++) {
        randvec(&r);
        u = r;
        v3_mul(&b, &u, 7.0f);
        v3_add(&mid, at, &b);
        pos = mid;
        particle_add(D_006C8B80, &pos, &D_004D5838, 0.0f);
        particle_add(D_006C8BD8, at, &D_004D5838, 0.0f);
        randvec(&r2);
        u = r2;
        v3_mul(&b, &u, 12.0f);
        v3_add(&mid, at, &b);
        pos = mid;
        particle_add(D_006C8AD0, &pos, &D_004D5838, 0.0f);
    }
}
