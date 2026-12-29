/* Explosão de partículas: 150 num anel achatado e 50 em direções aleatórias da esfera. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern struct { u32 seed; } D_003F7278;
extern char D_004D4918[];
extern char D_004D4970[];
extern char D_004D49C8[];

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void FUN_00296300(void);
extern void *FUN_0017b380(s32);
extern void dirty_ParticleEffect_construct(void *, V3 *, s32);

static inline s32 irand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frnd(void) { return irand() * (1.0f / 65536.0f); }
static inline f32 srnd(void) { return frnd() * 2.0f - 1.0f; }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

void FUN_00124be0(V3 *pos, f32 radius)
{
    V3 p;
    V3 vel;
    V3 n;
    V3 d;
    f32 size = radius * 15.0f;
    f32 sx = -1.0f;
    f32 sy;
    f32 sz;
    s32 i;

    if (irand() & 1)
        sx = 1.0f;
    sy = -1.0f;
    if (irand() & 1)
        sy = 1.0f;
    sz = -1.0f;
    if (irand() & 1)
        sz = 1.0f;

    for (i = 0; i < 150; i++) {
        s32 ang = irand() % 131068 - 65534;
        f32 sn = FUN_00142c98(ang) * size;
        f32 cs = FUN_00142d50(ang) * size;

        p = *pos;
        p.x += sn * sx;
        p.y += cs * sy;
        p.z += cs * sz * 0.4f;
        v3_sub(&d, &p, pos);
        v3_norm(&n, &d);
        v3_mul(&vel, &n, 12.0f);
        particle_add(D_004D49C8, &p, &vel, 0.0f);
    }
    for (i = 0; i < 50; i++) {
        v3_set(&n, 0.0f, 0.0f, 0.0f);
        do {
            v3_set(&n, srnd(), srnd(), srnd());
        } while (n.x * n.x + n.y * n.y + n.z * n.z > 1.0f);
        vel = n;
        v3_mul(&p, &vel, 40.0f);
        particle_add(D_004D4918, pos, &p, 0.0f);
        v3_norm(&vel, &p);
        v3_scale(&p, radius * 25.0f);
        particle_add(D_004D4970, pos, &p, 0.0f);
    }
    FUN_00296300();
    dirty_ParticleEffect_construct(FUN_0017b380(0x68), pos, 4);
}
