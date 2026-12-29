/* FUN_00292228: solta 20 particulas em volta de at, ao longo de dir normalizado. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern char D_006C9D60[];
extern V3 D_004D5838;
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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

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

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_norm(V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void randvec(V3 *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    do {
        randdir(out);
    } while (out->x * out->x + out->y * out->y + out->z * out->z > 1.0f);
}

void KeyRapidFireEffect_v3(void *self, V3 *at, V3 *dir)
{
    V3 v = *dir;
    V3 pos;
    V3 mid;
    V3 vel;
    V3 t;
    V3 u;
    V3 *p = &v;
    f32 k;
    f32 spread;
    s32 i;

    v3_norm(p);
    pos = *p;
    k = 2.0f;
    spread = 1.0f;
    for (i = 0; i < 20; i++, k -= 1.0f) {
        randvec(&u);
        t = u;
        v3_mul(&vel, &t, spread);
        v3_add(&mid, at, &vel);
        v3_mul(&u, &v, k);
        v3_add(&pos, &mid, &u);
        particle_add(D_006C9D60, &pos, &D_004D5838, 0.0f);
    }
}
