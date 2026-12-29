#include "../include/function_names.h"
#include "../include/common.h"

/* Como a FUN_003062b0: duas fileiras de partículas de `from` até `to`, na altura do chão. */

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Self {
    VEnt *vt;
} Self;

extern V3 D_004D5838;
extern s32 D_003F7368;

extern f32 sqrtf(f32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_00142c98(s32);
extern s32 lib_fixunssfsi(f32);
extern f32 FUN_001b5610(s32, V3 *, f32);
extern void *FUN_00158368(V3 *);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline s32 vangle(Self *o)
{
    VEnt *e = &o->vt[3];

    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vraio(Self *o)
{
    VEnt *e = &o->vt[5];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 valtura(Self *o)
{
    VEnt *e = &o->vt[7];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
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
    v->x *= s;
    v->y *= s;
    v->z *= s;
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
    f32 s = invsqrt(v0->x * v0->x + v0->y * v0->y + v0->z * v0->z);

    v3_scale(v0, s);
    *out = *v0;
}

void FUN_001346e8(void *fx, Self *self, V3 *from, V3 *to)
{
    V3 dir;
    V3 delta;
    V3 off;
    V3 p;
    V3 a;
    f32 len;
    f32 t;
    f32 h;
    f32 passo;

    {
        f32 s = FUN_00142d50(vangle(self));
        f32 c = -FUN_00142c98(vangle(self));

        v3_set(&dir, s, c, 0.0f);
    }
    v3_norm(&delta, &dir);
    v3_scale(&dir, vraio(self) * 0.75f);
    v3_sub(&delta, to, from);
    len = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    v3_scale(&delta, 1.0f / len);
    v3_set(&p, -delta.x, -delta.y, 1.0f);
    v3_mul(&off, &p, 10.0f);
    h = valtura(self) * 0.35f;
    passo = h / len;
    for (t = 0.0f; t < len; t += 2.0f) {
        V3 step = delta;
        V3 b;
        f32 z;

        v3_mul(&a, &step, t);
        v3_add(&p, from, &a);
        z = FUN_001b5610(D_003F7368, &p, 8.0f);
        p.z = z + (h - t * passo);
        v3_add(&a, &p, &dir);
        v3_sub(&b, &p, &dir);
        particle_add(FUN_00158368(&a), &a, &off, 0.0f);
        particle_add(FUN_00158368(&b), &b, &off, 0.0f);
        z += 12.0f;
        a.z = z;
        b.z = z;
        particle_add(fx, &a, &D_004D5838, 0.0f);
        particle_add(fx, &b, &D_004D5838, 0.0f);
    }
}
