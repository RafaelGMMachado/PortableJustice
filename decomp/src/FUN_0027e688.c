/* Hipotese: FUN_0027e688(self, pos, dir) emite um rastro de efeitos atras de pos, ao longo de dir. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

extern s32 D_003FAC0C;
extern s32 lib_fixunssfsi(f32);
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);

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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_scale(V3 *r, const V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_mul(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_mul(v, s);
    *out = *v;
}

void WallGunProjectileEffect_v4(void *self, V3 *pos, V3 *dir)
{
    V3 n = *dir;
    V3 p;
    f32 t;

    v3_norm(&p, &n);
    for (t = 0.0f; t < 1.0f; t += 0.1f) {
        V3 off;
        V3 d;

        v3_scale(&d, &n, 20.0f);
        v3_scale(&off, &d, t);
        v3_sub(&p, pos, &off);
        face_sprite_add(BYREF_ARG(p), 20.0f, t * -10000.0f + 10000.0f, 0, 0x32, 0x64, 0x14, D_003FAC0C, 0, 6);
    }
}
