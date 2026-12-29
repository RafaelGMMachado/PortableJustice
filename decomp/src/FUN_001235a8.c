#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;

struct Self {
    char p0[8];
    char *vt;         /* 0x08 */
    s32 kind;         /* 0x0C */
    V3 pos;           /* 0x10 */
    char p1C[0x10];
    s32 h2C;          /* 0x2C */
};

extern char D_003B2B08[];
extern char D_004D4708[];
extern u32 D_003F7278;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 FUN_0018e238(s32);
extern void FUN_0018e298(s32);
extern void Effect_destroy(void *, s32);
extern void FUN_0017b3b0(void *);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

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

void EffectMarsLamp_destroy(struct Self *self, s32 flags)
{
    s32 i;

    self->vt = D_003B2B08;
    if (self->kind == 1) {
        for (i = 0; i < 200; i++) {
            u16 ang = rnd() % 0xFFFE;
            V3 v;

            {
                f32 s = FUN_00142c98(ang);
                f32 c = FUN_00142d50(ang);

                v3_set(&v, s, c, 0.0f);
                v3_scale(&v, 60.0f);
            }
            particle_add(D_004D4708, &self->pos, &v, v.z);
        }
    } else if (self->kind == 2) {
        if (FUN_0018e238(self->h2C)) {
            FUN_0018e298(self->h2C);
        }
    }
    Effect_destroy(self, 0);
    if (flags & 1) {
        FUN_0017b3b0(self);
    }
}
