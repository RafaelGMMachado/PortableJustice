/* FUN_00189640: monta `n` pontos numa elipse em volta do segmento entre dois ossos do ator. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x49C];
    void *rope;             /* 0x4A0 */
} Actor;

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
static inline f32 vflt(void *o, s32 off) { VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);

/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 invsqrt(f32 x)
{
    union { f32 f; u32 u; s32 s; } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }

static inline void v3_norm(V3 *v)
{
    f32 k = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, k);
}

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

extern void FUN_001894d0(V3 *, Actor *, s32);

static inline V3 v3_normalize(V3 *v)
{
    v3_norm(v);
    return *v;
}

static inline void v3_inc(V3 *r, V3 *a) { r->x += a->x; r->y += a->y; r->z += a->z; }

static inline void v3_cross(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

void FUN_00189640(Actor *o, s32 bone0, s32 bone1, V3 *pts, s32 n, f32 dz)
{
    V3 a, b;
    V3 up, dir, side, axis0, axis1, mid;
    V3 t, t2, sum, t3, t4, t5, t6;
    s32 i;

    FUN_001894d0(&a, o, bone0);
    FUN_001894d0(&b, o, bone1);
    v3_set(&up, 0.0f, 0.0f, 1.0f);
    v3_zero(&dir);
    v3_zero(&side);
    v3_zero(&axis0);
    v3_zero(&axis1);
    v3_zero(&mid);
    v3_sub(&t, &b, &a);
    dir = t;
    t2 = dir;
    v3_mul(&t, &t2, 0.5f);
    axis0 = t;
    v3_add(&sum, &a, &b);
    v3_mul(&t, &sum, 0.5f);
    mid = t;
    mid.z += dz;
    t = v3_normalize(&dir);
    v3_cross(&t, &up, &dir);
    side = t;
    t = v3_normalize(&side);
    v3_mul(&t, &dir, 6.0f);
    v3_inc(&axis0, &t);
    v3_mul(&t2, &side, vflt(o, 0x28));
    v3_mul(&t, &t2, 0.5f);
    axis1 = t;
    for (i = 0; i < n; i++) {
        V3 *p = &pts[i];
        s32 ang = (s32)((f32)i / (f32)n * 65534.0f);
        f32 k = FUN_00142c98(ang);

        t4 = axis0;
        v3_mul(&t3, &t4, k);
        v3_add(&t2, &mid, &t3);
        k = FUN_00142d50(ang);
        t6 = axis1;
        v3_mul(&t5, &t6, k);
        v3_add(&t, &t2, &t5);
        *p = t;
    }
}
