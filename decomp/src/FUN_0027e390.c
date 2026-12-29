#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct Rng { u32 seed; };

extern struct Rng D_003F7278;
extern char D_006C7D68[];
extern s32 lib_fixunssfsi(f32);
extern void particle_add(char *who, V3 *pos, V3 *vel, f32 age);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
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

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline f32 randf(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.seed >> 16) * 0.0000152587890625f;
}

/* Solta tres faiscas em pos: cada uma com um desvio aleatorio pequeno e a
 * velocidade na direcao dir. */
void WallGunProjectileEffect_v3(void *self, const V3 *pos, const V3 *dir)
{
    V3 n = *dir;
    V3 p;
    V3 vel;
    V3 desvio;
    V3 r;
    V3 *pr;
    s32 i;

    v3_norm(&p, &n);
    for (i = 2; i >= 0; i--) {
        {
            f32 s;
            f32 x = randf() * 2.0f - 1.0f;
            f32 y = randf() * 2.0f - 1.0f;
            f32 z = randf() * 2.0f - 1.0f;

            pr = &r;
            v3_set(&r, x, y, z);
            s = invsqrt(r.x * r.x + r.y * r.y + r.z * r.z);
            v3_scale(pr, s);
            desvio = *pr;
        }
        v3_set(&p, pos->x + desvio.x * 0.25f, pos->y + desvio.y * 0.25f, pos->z + desvio.z * 0.25f);
        v3_set(&vel, n.x * 20.0f, n.y * 20.0f, n.z * 20.0f);
        particle_add(D_006C7D68, &p, &vel, 0.0f);
    }
}
