/* Emite dois jatos de particulas em pos: um na direcao dir com modulo 5 e outro parado. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern char D_006C83F0[];
extern V3 D_004D5838;
extern s32 lib_fixunssfsi(f32);
extern void FUN_00155788(V3 *pos, void *e, V3 *vel, f32 speed);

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

void GGroddScepterEffect_v2(void *self, V3 *pos, V3 *dir)
{
    V3 n = *dir;
    V3 t;
    V3 vel;

    v3_norm(&t, &n);
    t = *pos;
    v3_set(&vel, n.x * 5.0f, n.y * 5.0f, n.z * 5.0f);
    FUN_00155788(&t, D_006C83F0, &vel, 2.25f);
    t = *pos;
    FUN_00155788(&t, D_006C83F0, &D_004D5838, 1.0f);
}
