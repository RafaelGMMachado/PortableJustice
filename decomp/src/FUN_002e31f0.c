#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003FBCA0, 4");

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Self {
    char p0[4];
    s16 angle;              /* 0x04 */
    char p6[0x486];
    s32 state;              /* 0x48C */
    char p490[0x18];
    V3 vel;                 /* 0x4A8 */
} Self;

extern char D_003E80F0[];
extern const f32 D_003FBCA0;
extern void FUN_002cae10(Self *, char *);
extern void FUN_002cb9c8(Self *, f32, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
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

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

void FUN_002e31f0(Self *self)
{
    V3 r;
    V3 dir;
    V3 v;

    self->state = 3;
    FUN_002cae10(self, D_003E80F0);
    v3_set(&v, FUN_00142c98(self->angle), FUN_00142d50(self->angle), 0.0f);
    v3_norm(&dir, &v);
    v3_mul(&r, &dir, 150.0f);
    {
        f32 k = 1.5f;

        self->vel = r;
        FUN_002cb9c8(self, D_003FBCA0, k);
    }
}
