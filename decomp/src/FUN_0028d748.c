#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern char D_006C97E0[];
extern V3 D_004D5838;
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

/* sorteia um vetor na esfera unitária */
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

static inline void v3scale(V3 *out, V3 *a, f32 k)
{
    v3set(out, a->x * k, a->y * k, a->z * k);
}

void ExplodingArrowEffect_v3(void *self, V3 *at)
{
    V3 vel;
    V3 off;
    V3 t;
    s32 i;

    particle_add(D_006C97E0, at, &D_004D5838, 0.0f);
    for (i = 0; i < 5; i++) {
        randvec(&t);
        off = t;
        v3scale(&vel, &off, 10.0f);
        particle_add(D_006C97E0, at, &vel, 0.0f);
    }
}
