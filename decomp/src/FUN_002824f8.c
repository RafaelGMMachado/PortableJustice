#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern s32 D_003FAA5C;
extern s32 D_003F736C;
extern s32 lib_fixunssfsi(f32);
extern void face_sprite_add(V3 *p, f32 h, f32 i, s32 a, s32 b, s32 c, s32 d, s32 e, s16 f, s32 g);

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

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

void WatchTowerMissile_v4(void *self, V3 *pos, V3 *dir)
{
    V3 n = *dir;
    V3 t;
    V3 u;

    v3_norm(&t, &n);
    v3_mul(&u, &n, 20.0f);
    v3_sub(&t, pos, &u);
    face_sprite_add(&t, 20.0f, 15000.0f, 0xB0, 0x64, 0x32, 0x18, D_003FAA5C, D_003F736C * 250, 7);
}
