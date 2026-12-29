/* Hypothesis: FUN_0027e210(self, pos, dir) emits three bursts of particles at pos, moving along
   dir with speed 10. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern char D_006C7D68[];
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

void WallGunProjectileEffect_v2(void *self, V3 *pos, V3 *dir)
{
    V3 n = *dir;
    V3 t;
    s32 i;

    v3_norm(&t, &n);
    v3_scale(&n, 10.0f);
    for (i = 0; i < 3; i++) {
        t = *pos;
        FUN_001552e0(&t, 3.5f, 0xC, 0x1A, D_006C7D68, &n);
    }
}
