/* FUN_0010dbe0: inicia o estado 5 a partir de uma posicao; o angulo aponta do centro D_006BC8F0 para ela
 * (mais um quarto de volta). Irma de FUN_0010e138. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    char pad0[0xFC];
    s16 idA;         /* 0xFC */
    V3 pos;          /* 0x100 */
    s32 f10C;
    f32 f110;
    char pad114[8];
    s32 f11C;
    s32 f120;
    char pad124[4];
    s32 f128;
    f32 step;        /* 0x12C */
    s32 f130;
    char pad134[10];
    s16 f13E;
    char pad140[2];
    s16 idB;         /* 0x142 */
    s16 f144;
} Self;

extern V3 D_006BC8F0;

extern void FUN_00109bb8(Self *);
extern s16 FUN_0010a5f0(Self *);
extern void FUN_00109ca8(Self *, s32, s32);
extern short FUN_00142d70(f32, f32);
extern s32 lib_fixunssfsi(f32);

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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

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

void FUN_0010dbe0(Self *self, V3 *pos, s32 a2, f32 time, f32 a4)
{
    V3 n;
    V3 d;

    FUN_00109bb8(self);
    self->pos = *pos;
    v3_sub(&d, &self->pos, &D_006BC8F0);
    v3_norm(&d);
    n = d;
    self->idA = FUN_00142d70(n.x, n.y) + 0x4000;
    self->f128 = 0;
    self->step = 1.0f / (f32)(s32)(time * 60.0f);
    self->idB = FUN_0010a5f0(self);
    self->f110 = a4;
    self->f10C = a2;
    self->f130 = 0;
    self->f144 = 0;
    self->f11C = 0;
    self->f120 = 0;
    self->f13E = 0x1FFF;
    FUN_00109ca8(self, 5, 0);
}
