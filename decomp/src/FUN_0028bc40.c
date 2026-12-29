#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_0028bc40: três rajadas de partículas em volta de um ponto. */

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    void *owner;            /* 0x0 */
} Self;

extern u32 D_003F7278;
extern char D_006C9470[];
extern char D_006C94C8[];
extern char D_006C9520[];

extern u32 lib_fixunssfsi(f32);
extern void FUN_00188d68(V3 *, void *);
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

void PsychicPulseEffect_v5(Self *self, V3 *at, V3 *d)
{
    V3 dir;
    V3 pos;
    V3 vel;
    V3 r;
    V3 r2;
    s32 i;
    s32 j;

    v3set(&dir, -d->x, -d->y, -d->z);
    pos = *v3norm(&dir);
    for (i = 99; i >= 0; i--) {
        FUN_00188d68(&r, self->owner);
        v3scale(&vel, &r, 12.0f);
        v3sum(&pos, at, &vel);
        FUN_00188d68(&r2, self->owner);
        v3set(&vel, (dir.x + r2.x) * 20.0f, (dir.y + r2.y) * 20.0f, (dir.z + r2.z) * 20.0f);
        particle_add(D_006C94C8, &pos, &vel, 0.0f);
    }
    for (j = 99; j >= 0; j--) {
        FUN_00188d68(&r, self->owner);
        v3scale(&vel, &r, 12.0f);
        v3sum(&pos, at, &vel);
        FUN_00188d68(&r, self->owner);
        v3set(&vel, (dir.x + r.x) * 30.0f, (dir.y + r.y) * 30.0f, (dir.z + r.z) * 30.0f);
        particle_add(D_006C9470, &pos, &vel, 0.0f);
    }
    for (j = 0; j < 30; j++) {
        randvec(&r);
        v3copy(&vel, &r);
        v3sum(&pos, at, &vel);
        v3sub(&r, &pos, at);
        v3scale(&vel, &r, 60.0f);
        particle_add(D_006C9520, &pos, &vel, 0.09f);
    }
}
