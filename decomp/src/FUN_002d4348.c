#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern u8 D_006CBBA8[];
extern u8 D_004D5838[];

extern void FUN_001552e0(BYREF(V3), f32, s32, s32, void *, void *);
extern void FUN_00155c80(BYREF(V3), f32, void *, void *, void *, s32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frnd(void)
{
    return (f32)(s32)rnd() * (1.0f / 65536.0f);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline V3 rnd_ball(void)
{
    V3 r;

    v3_set(&r, 0.0f, 0.0f, 0.0f);
    do {
        f32 x = frnd() * 2.0f - 1.0f;
        f32 y = frnd() * 2.0f - 1.0f;
        f32 z = frnd() * 2.0f - 1.0f;

        v3_set(&r, x, y, z);
    } while (r.x * r.x + r.y * r.y + r.z * r.z > 1.0f);
    return r;
}

static inline void v3_scale(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

/* Fagulhas: com 30% de chance, emite uma particula num ponto sorteado numa esfera de raio 15 (nomes sao hipoteses). */
void FUN_002d4348(V3 *pos, f32 speed)
{
    V3 p = *pos;

    FUN_001552e0(BYREF_ARG(p), speed, 25, 25, D_006CBBA8, D_004D5838);
    if (rnd() % 100 < 30) {
        V3 d;
        V3 vel = rnd_ball();

        v3_scale(&d, &vel, 15.0f);
        v3_add(&p, pos, &d);
        FUN_00155c80(BYREF_ARG(p), 3.0f, 0, 0, 0, 0);
    }
}
