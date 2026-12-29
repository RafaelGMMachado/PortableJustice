/* FUN_0027f908: efeito de impacto - som sorteado, duas rajadas de particulas e uma luz (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Slot {
    s32 p0[2];
    u8 f8;                      /* 0x8 */
    char p9;
    s16 s0, s1, s2, s3;         /* 0xA */
    s16 t0, t1, t2, t3;         /* 0x12 */
    char p1A[2];
    f32 w0;                     /* 0x1C */
    f32 w1;                     /* 0x20 */
    f32 w2;                     /* 0x24 */
    f32 w3;                     /* 0x28 */
    f32 f2c;                    /* 0x2C */
    V3 pos;                     /* 0x30 */
} Slot;                         /* 0x3C */

typedef struct Self {
    char p0[0x14];
    Slot slot;                  /* 0x14 */
    s32 sound;                  /* 0x50 */
} Self;

extern struct { u32 seed; } D_003F7278;
extern char D_003E44D8[];
extern char D_003E44E8[];
extern char D_003E44F8[];
extern char D_003E4508[];
extern char D_006C7F78[];
extern char D_006C7FD0[];

extern void FUN_001a5a38(const char *, const char *, V3 *, f32);
extern s32 lib_fixunssfsi(f32);
extern void FUN_001552e0(V3 *pos, f32 speed, s32 n, s32 steps, void *e, V3 *vel);
extern void FUN_00173128(Slot *);

static inline u32 rnd16(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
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

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline void light_set(Slot *slot, V3 *pos, f32 r, s32 a1, s32 a2, s32 a3, s32 a4, f32 k)
{
    f32 g = 1.0f / (r * r);

//B
    slot->pos = *pos;
    slot->w0 = r;
    slot->w1 = g;
    slot->s0 = a1;
    slot->w2 = r;
    slot->s1 = a2;
    slot->w3 = g;
    slot->f2c = k;
    slot->s2 = a3;
    slot->t0 = a1;
    slot->s3 = a4;
    slot->f8 = 0;
    slot->t1 = a2;
    slot->t2 = a3;
    slot->t3 = a4;
//E
    FUN_00173128(slot);
}

void DarkSeidSoldierProjectileEffect_v2(Self *self, V3 *pos, V3 *dir)
{
    V3 n;
    V3 t;

    if (self->sound) {
        u16 k = rnd16() % 3;

        if (k == 0)
            FUN_001a5a38(D_003E44D8, D_003E44E8, (n = *pos, &n), 1.0f);
        else if (k == 1)
            FUN_001a5a38(D_003E44D8, D_003E44F8, (n = *pos, &n), 1.0f);
        else
            FUN_001a5a38(D_003E44D8, D_003E4508, (n = *pos, &n), 1.0f);
    }
    n = *dir;
    v3_norm(&t, &n);
    v3_scale(&n, 2.5f);
    t = *pos;
    FUN_001552e0(&t, 2.5f, 12, 40, D_006C7F78, &n);
    t = *pos;
    FUN_001552e0(&t, 2.5f, 12, 40, D_006C7FD0, &n);
    t = *pos;
    light_set(&self->slot, &t, 96.0f, 0xB0, 0x28, 0x14, 0x23, 1.0f);
}
