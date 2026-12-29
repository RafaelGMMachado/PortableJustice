/* FUN_00128cc0: particulas em dois emissores, linhas ate o alvo e explosao no alvo.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    V3 pos;                 /* 0x00 */
    V3 a[2];                /* 0x0C */
    V3 b[2];                /* 0x24 */
    V3 target;              /* 0x3C */
} Self;

extern u32 D_003F7278;
extern char D_004D4D90[];
extern char D_004D4DE8[];
extern V3 D_004D5838;
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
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

static inline void v3_norm(V3 *out, V3 *v0)
{
    V3 *v = v0;
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= s;
    v->y *= s;
    v->z *= s;
    *out = *v;
}

s32 EffectSupermanStuckInKrypto_v2(Self *self)
{
    V3 a, b, c, d, e;
    s32 i, j, k;
    f32 t;

    for (i = 0; i < 2; i++) {
        for (j = 4; j >= 0; j--) {
            u16 ang = rnd() % 0xFFFE;

            v3_set(&a, FUN_00142c98(ang), FUN_00142d50(ang), 0.0f);
            v3_set(&c, a.x * 4.8f, a.y * 4.8f, a.z);
            v3_add(&b, &self->a[i], &c);
            particle_add(D_004D4D90, &b, &D_004D5838, c.z);
        }
        for (j = 4; j >= 0; j--) {
            randdir(&e);
            v3_norm(&d, &e);
            v3_mul(&b, &d, 3.6000001f);
            v3_add(&a, &self->b[i], &b);
            particle_add(D_004D4D90, &a, &D_004D5838, 0.0f);
        }
        v3_sub(&a, &self->target, &self->b[i]);
        for (t = 0.0f; t < 1.0f; t += 0.01f) {
            v3_mul(&c, &a, t);
            v3_add(&b, &self->b[i], &c);
            particle_add(D_004D4DE8, &b, &D_004D5838, 0.0f);
        }
    }
    for (k = 14; k >= 0; k--) {
        randdir(&c);
        v3_norm(&b, &c);
        v3_mul(&a, &b, 7.0f);
        particle_add(D_004D4D90, &self->target, &a, 0.0f);
        particle_add(D_004D4D90, &self->target, &a, 0.0f);
        particle_add(D_004D4D90, &self->target, &a, 0.0f);
    }
    return 1;
}
