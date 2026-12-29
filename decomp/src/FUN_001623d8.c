/* FUN_001623d8: direcao horizontal de cada um dos quatro planos laterais da camera e um ponto da borda no plano
 * z de `p`, afastado `dist`. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Plane { f32 x, y, z, w; } Plane;

extern Plane D_006BEF60[6];
extern V3 D_006BC8F0;
extern V3 D_00575180[], D_005751B0[];
extern f32 sqrtf(f32);
extern s32 lib_fixunssfsi(f32);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_scale(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_inc(V3 *r, const V3 *a) { v3_add(r, r, a); }
static inline void v3_copy(V3 *r, const V3 *a) { *r = *a; }
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline void v3_normalize(V3 *v)
{
    f32 k = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= k;
    v->y *= k;
    v->z *= k;
}

/* Plano horizontal (z = 1 ou -1): a direção é nula, e no EE zero vezes o maior float (o 1/0 de lá) é zero. Com o
 * infinito do PC daria NaN. */
#ifdef __mips__
#define SLOPE(z) ((z) / sqrtf(1.0f - (z) * (z)))
#else
static inline f32 SLOPE(f32 z)
{
    f32 root = sqrtf(1.0f - z * z);

    return root != 0.0f ? z / root : 0.0f;
}
#endif

void FUN_001623d8(V3 *p, f32 dist)
{
    V3 t, u;
    s32 i;

    for (i = 0; i < 4; i++) {
        V3 *d, *e;
        f32 z, k;

        D_00575180[i].x = D_006BEF60[i].x;
        D_00575180[i].y = D_006BEF60[i].y;
        D_00575180[i].z = 0.0f;
        d = &D_00575180[i];
        v3_normalize(d);
        t = *d;
        z = D_006BEF60[i].z;
        k = SLOPE(z);
        e = &D_00575180[i];
        v3_scale(&u, e, (D_006BC8F0.z - p->z) * k);
        v3_add(&t, &D_006BC8F0, &u);
        v3_copy(&D_005751B0[i], &t);
        v3_scale(&t, e, dist);
        v3_inc(&D_005751B0[i], &t);
    }
}
