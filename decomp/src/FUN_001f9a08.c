/* SpellBlowBackBreath: espalha pelo chão, a partir de um ponto, a poeira levantada pelo sopro.
 * Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern struct { u32 v; } D_003F7278;
extern s32 D_003F7368;

extern s32 lib_fixunssfsi(f32);
extern f32 world_ground_height(s32, V3 *, f32);
extern void *FUN_00158368(V3 *);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_inc(V3 *a, V3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline f32 v3_dot(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline V3 v3_normalize(V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    return *v;
}

/* sorteio de 0 a 1 com a semente global */
static inline f32 grand(void)
{
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.v >> 16) * (1.0f / 65536.0f);
}

/* ponto ao acaso dentro da esfera de raio 1 */
static inline void sphere(V3 *out, V3 *t)
{
    v3_set(t, 0.0f, 0.0f, 0.0f);
    do {
        t->x = grand() * 2.0f - 1.0f;
        t->y = grand() * 2.0f - 1.0f;
        t->z = grand() * 2.0f - 1.0f;
    } while (v3_dot(t, t) > 1.0f);
    *out = *t;
}

void FUN_001f9a08(void *self, V3 *pos, V3 *vel)
{
    V3 p;
    V3 d;
    V3 t20;
    V3 t30;
    V3 t40;
    V3 t50;
    s32 n;
    s32 i;

    p = *pos;
    n = (s32)(grand() * 4.0f + 4.0f);
    d = *vel;
    t20 = v3_normalize(&d);
    for (i = 0; i < n; i++) {
        v3_mul(&t20, vel, 1.0f - grand() * 0.5f);
        p.z = world_ground_height(D_003F7368, &p, 6.0f) + 2.0f;
        particle_add(FUN_00158368(&p), &p, &t20, 0.0f);
        v3_mul(&t30, &d, grand() * 4.0f);
        v3_inc(&p, &t30);
        sphere(&t40, &t50);
        v3_mul(&t30, &t40, 3.5f);
        v3_inc(&p, &t30);
    }
}
