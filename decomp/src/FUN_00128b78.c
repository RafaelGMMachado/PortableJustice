#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;

struct Self {
    char p0[0x24];
    V3 start[2];      /* 0x24 */
    V3 end;           /* 0x3C */
};

extern s32 D_003FAC0C;

extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_add(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_scale(V3 *r, const V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

void EffectSupermanStuckInKrypto_v1(struct Self *self)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        V3 d;
        f32 t;

        v3_sub(&d, &self->end, &self->start[i]);
        for (t = 0.0f; t < 1.0f; t += 0.08f) {
            V3 p, off;

            v3_scale(&off, &d, t);
            v3_add(&p, &self->start[i], &off);
            face_sprite_add(BYREF_ARG(p), 20.0f, 6000.0f, 0x19, 0xC8, 0x32, 0xC, D_003FAC0C, 0, 6);
        }
    }
}
