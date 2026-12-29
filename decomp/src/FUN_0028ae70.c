#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern char D_006C9418[];
extern struct { u32 seed; } D_003F7278;
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *e, V3 *pos, V3 *vel, f32 t);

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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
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

static inline f32 frnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.seed >> 16) * (1.0f / 65536.0f);
}

void MachineGunEffect_v3(void *self, V3 *pos, V3 *dir)
{
    V3 n = *dir;
    V3 vel;
    s32 i;
    f32 k;

    v3_norm(&vel, &n);
    vel = n;
    v3_scale(&vel, -(frnd() * 25.0f + 15.0f));
    for (i = 0, k = 1.0f; i < 4; i++) {
        V3 p;
        V3 t;

        v3_mul(&t, &n, k);
        v3_add(&p, pos, &t);
        particle_add(D_006C9418, &p, &vel, 0.0f);
        k += 1.0f;
    }
}
