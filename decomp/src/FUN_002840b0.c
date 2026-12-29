/* FUN_002840b0: solta particulas numa direcao em volta de um ponto e dispara um evento no dono (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { char *vt; } Obj;

typedef struct Self {
    Obj *owner;         /* 0x0 */
} Self;

extern u32 D_003F7278;
extern char D_006C8708[];
extern char D_004D5838[];

extern u32 lib_fixunssfsi(f32); /* float -> u32 */
extern void particle_add(void *, V3 *, void *, f32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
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

static inline f32 rsqrt(f32 v)
{
    union { f32 f; u32 u; } r;

    r.f = v;
    r.u = lib_fixunssfsi((f32)r.u * -0.5f + 1.5973587e9f);
    return r.f;
}

static inline void v3mul(V3 *v, f32 k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline V3 *v3norm(V3 *v)
{
    f32 k = rsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3set(v, v->x * k, v->y * k, v->z * k);
    return v;
}

static inline void v3copy(V3 *out, V3 *a) { *out = *a; }

static inline void v3scale(V3 *out, V3 *a, f32 k)
{
    v3set(out, a->x * k, a->y * k, a->z * k);
}

static inline void v3sub(V3 *out, V3 *a, V3 *b)
{
    v3set(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3sum(V3 *out, V3 *a, V3 *b)
{
    v3set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

void StickyLoogieEffect_v3(Self *self, V3 *at, V3 *d)
{
    V3 dir = *d;
    V3 pos;
    V3 diff;
    V3 vel;
    V3 off;
    V3 t;
    s32 i;

    pos = *v3norm(&dir);
    v3mul(&dir, 5.0f);
    for (i = 0; i < 4; i++) {
        v3sub(&diff, at, &dir);
        randvec(&t);
        off = t;
        v3scale(&vel, &off, 6.0f);
        v3sum(&pos, &diff, &vel);
        particle_add(D_006C8708, &pos, D_004D5838, 0.0f);
    }
    {
        Obj *o = self->owner;
        VE *a = (VE *)(o->vt + 0x20);
        char *p = (char *)o + a->delta;
        VE *b = (VE *)(o->vt + 0x18);
        s32 n = ((s32 (*)(void *))b->fn)((char *)o + b->delta);

        ((void (*)(void *, s16))a->fn)(p, n + 0x5DC);
    }
}
