/* Hypothesis: FUN_0027e9d0(self, pos, dir) emits a burst of particles at pos, size depending on self->kind,, moving along
   dir with speed 5.0 */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern char D_006C7DC0[];
extern s32 lib_fixunssfsi(f32);
extern void FUN_001552e0(V3 *pos, f32 speed, s32 n, s32 steps, void *e, V3 *vel);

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

typedef struct Self {
    char pad0[0x14];
    s32 kind;               /* 0x14 */
} Self;

void GorilliaShockRifleEffect_v2(Self *self, V3 *pos, V3 *dir)
{
    V3 n = *dir;
    V3 t;

    v3_norm(&t, &n);
    v3_scale(&n, 5.0f);
    if (self->kind == 1) {
        t = *pos;
        FUN_001552e0(&t, 3.5f, 0xC, 0x14, D_006C7DC0, &n);
    } else {
        t = *pos;
        FUN_001552e0(&t, 2.5f, 8, 0xE, D_006C7DC0, &n);
    }
}
