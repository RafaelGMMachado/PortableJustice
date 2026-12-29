#include "../include/function_names.h"
#include "../include/common.h"

/* Emissor: ajusta a matriz do efeito, solta 6 partículas aleatórias para cima e, na direção `dir`
 * normalizada, `count` partículas. */

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Sub {
    s32 active;
    void *handle;
} Sub;

typedef struct Self {
    char pad00[0x18];
    s32 count;          /* 0x18 */
    Sub sub;            /* 0x1C */
    char mtx[0x30];     /* 0x24 */
} Self;

extern u32 D_003F7278;
extern V3 D_004D5838;
extern char D_006C9578[];
extern char D_006C95D0[];

extern void FUN_00143180(void *, V3 *, V3 *, f32);
extern s32 FUN_0018af88(void *);
extern void *FUN_0018ac88(void);
extern void FUN_0018ad50(void *);
extern void FUN_0018adc8(void *, void *);
extern void FUN_0018ad88(void *);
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

static inline void randdir(V3 *out)
{
    do {
        out->x = 2.0f * frand() - 1.0f;
        out->y = 2.0f * frand() - 1.0f;
        out->z = 2.0f * frand() - 1.0f;
    } while (out->x * out->x + out->y * out->y + out->z * out->z > 1.0f);
}

static inline void randvec(V3 *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    randdir(out);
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

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_norm(V3 *out, V3 *v0)
{
    V3 *v = v0;
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline void orient(void *m, V3 *p0, V3 *d0)
{
    V3 p = *p0;
    V3 d = *d0;
    FUN_00143180(m, &p, &d, 1.0f);
}

void MindControlEffect_v3(Self *self, V3 *pos, V3 *dir)
{
    V3 a;
    Sub *sub = &self->sub;
    s32 i;
    s32 j;

    v3_set(&a, 0.0f, 1.0f, 0.0f);
    orient(self->mtx, pos, &a);
    if (FUN_0018af88(sub->handle) == 0) {
        sub->handle = FUN_0018ac88();
        self->sub.active = 1;
    }
    FUN_0018ad50(sub->handle);
    FUN_0018adc8(sub->handle, self->mtx);
    for (i = 0; i < 6; i++) {
        f32 k = (f32)self->count * 5.0f + 5.0f;
        V3 u;
        V3 w;          /* sem uso: reserva o temporário do operator* original (t em sp+0x30) */
        V3 t;
        randvec(&t);
        u = t;
        v3_set(&a, u.x * k, u.y * k, u.z * k);
        particle_add(D_006C9578, &D_004D5838, &a, 0.0f);
    }
    FUN_0018ad88(sub->handle);
    a = *dir;
    {
        V3 b;

        v3_norm(&b, &a);
        v3_mul(&b, &a, 4.5f);
        for (j = 0; j < self->count; j++) {
            particle_add(D_006C95D0, pos, &b, 0.0f);
        }
    }
}
