#include "../include/function_names.h"
#include "../include/common.h"

/* Solta 8 partículas numa casca de raio 2 à frente de `pos`, recuada 20 na direção `dir`. */

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern V3 D_004D5838;
extern char D_006C84F8[];
extern char D_006C8550[];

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

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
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

static inline void v3_norm(V3 *out, V3 *v0)
{
    V3 *v = v0;
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

void WatchTowerMissile_v3(void *self, V3 *pos, V3 *dir)
{
    V3 a;
    V3 base;
    V3 p;
    V3 off;
    V3 n;
    V3 r;
    s32 i;

    a = *dir;
    v3_norm(&base, &a);
    v3_mul(&p, &a, 20.0f);
    v3_sub(&base, pos, &p);
    for (i = 0; i < 8; i++) {
        r.x = 2.0f * frand() - 1.0f;
        r.y = 2.0f * frand() - 1.0f;
        r.z = 2.0f * frand() - 1.0f;
        v3_norm(&n, &r);
        v3_mul(&off, &n, 2.0f);
        v3_add(&p, &base, &off);
        particle_add(D_006C84F8, &p, &D_004D5838, 0.0f);
        if ((s32)(rnd() % 100) < 25) {
            particle_add(D_006C8550, &p, &D_004D5838, 0.0f);
        }
    }
}
