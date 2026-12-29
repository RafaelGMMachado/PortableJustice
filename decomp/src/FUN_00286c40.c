/* FUN_00286c40: rajada de particulas (D_006C8A78) ao longo de uma direcao normalizada. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern struct { u32 seed; } D_003F7278;
extern char D_006C8A78[];
extern void particle_add(void *, V3 *, V3 *, f32);
extern u32 lib_fixunssfsi(f32 v);
extern void FUN_00173278(void *);

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline f32 frange(f32 lo, f32 hi)
{
    return lo + frand() * (hi - lo);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *out, V3 *v, f32 k)
{
    v3_set(out, v->x * k, v->y * k, v->z * k);
}

static inline f32 rsqrt_approx(f32 v)
{
    union {
        f32 f;
        u32 i;
    } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}

static inline V3 normalize(V3 *v)
{
    f32 k = rsqrt_approx(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_set(v, v->x * k, v->y * k, v->z * k);
    return *v;
}

void BrainiacLightningBallEffect_v5(char *self, V3 *at, V3 *in)
{
    V3 dir = *in;
    f32 dist;
    f32 spread;
    s32 i;
    s32 j;

    {
        V3 n = normalize(&dir);
    }
    dist = 0.0f;
    spread = 1.0f;
    for (i = 0; i < 10; i++) {
        for (j = 19; j >= 0; j--) {
            V3 r;
            V3 pos;
            V3 vel;
            V3 off;
            f32 w;

            v3_set(&off, dir.x * dist, dir.y * dist, dir.z * dist);
            w = frange(-spread, spread);
            v3_set(&r, frange(-10.0f, 10.0f), frange(-10.0f, 10.0f), w);
            v3_set(&pos, at->x + off.x + r.x, at->y + off.y + r.y, at->z + off.z + r.z);
            v3_set(&vel, dir.x * 25.0f, dir.y * 25.0f, dir.z * 25.0f);
            particle_add(D_006C8A78, &pos, &vel, 0.0f);
        }
        dist += 3.0f;
        spread += 5.0f;
    }
    FUN_00173278(self + 0x18);
}
