/* FUN_0028cca0: emite particulas na direcao dada e guarda origem e velocidade (direcao x 20). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern char D_006C9730[];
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

typedef struct Obj {
    char pad0[0x18];
    V3 pos;                 /* 0x18 */
    V3 dir;                 /* 0x24 */
} Obj;

void IceShardBlastEffect_v2(Obj *self, V3 *pos, V3 *dir)
{
    V3 n = *dir;
    V3 t;

    v3_norm(&t, &n);
    v3_scale(&n, 10.0f);
    t = *pos;
    FUN_001552e0(&t, 5.0f, 0xF, 0xF, D_006C9730, &n);
    self->pos = *pos;
    self->dir = *dir;
    v3_norm(&t, &self->dir);
    v3_scale(&self->dir, 20.0f);
}
