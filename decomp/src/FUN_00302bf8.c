#include "../include/function_names.h"
#include "../include/common.h"

/* Emite 30 linhas espalhadas em volta de um segmento (deslocamentos aleatórios). */

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    char p0[0x4C];
    V3 pos;         /* 0x4C */
    V3 dir;         /* 0x58 */
    s32 ativo;      /* 0x64 */
} Self;

typedef struct { u32 v; } Seed;
extern Seed D_003F7278;
extern s32 lib_fixunssfsi(f32);
extern void FUN_0018c398(V3 *, V3 *, f32, u8, u8, u8, u8, u8, u8, u8, u8);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_clear(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x = v->x * s;
    v->y = v->y * s;
    v->z = v->z * s;
}

static inline f32 rsqrtf(f32 sum)
{
    u32 bits = *(u32 *)&sum;
    f32 var = (f32)bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    return *(f32 *)&k;
}

static inline f32 v3_dot(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    v3_scale(v, rsqrtf(v3_dot(v, v)));
    *out = *v;
}

static inline void v3_cross(V3 *r, V3 *a, V3 *b)
{
    v3_clear(r);
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

static inline u32 rnd(void)
{
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return D_003F7278.v >> 16;
}

static inline f32 rndf(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

void TheKeyStateAttack_StreamAttack_v4(Self *self)
{
    V3 dir;
    V3 lado;
    V3 a;
    V3 b;
    V3 t;
    s32 i;
    V3 *pu;

    if (self->ativo != 0) {
        dir = self->dir;
        v3_norm(&lado, &dir);
        v3_set(&a, 0.0f, 0.0f, 1.0f);
        pu = &a;
        v3_clear(&b);
        v3_cross(&t, &dir, pu);
        b = t;
        {
            f32 d = v3_dot(&b, &b);
            if (d > 0.0f) {
                v3_scale(&b, rsqrtf(d));
                t = b;
            }
        }
        lado = b;
        for (i = 0; i < 30; i++) {
            V3 s = lado;
            V3 d;
            V3 cima;

            v3_mul(&t, &s, 2.0f * rndf() + -1.0f);
            v3_add(&b, &self->pos, &t);
            v3_set(&cima, 0.0f, 0.0f, 1.0f);
            v3_mul(&d, &cima, 2.0f * rndf() + -1.0f);
            v3_add(&a, &b, &d);
            v3_add(&b, &a, &self->dir);
            FUN_0018c398(&a, &b, 0.0f, 255, 255, 0, 50, 255, 255, 0, 50);
        }
    }
}
