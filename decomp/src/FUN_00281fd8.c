#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;

extern s32 lib_fixunssfsi(f32);
extern void FUN_001552e0(V3 *pos, f32 speed, s32 n, s32 steps, void *e, V3 *vel);
extern char D_006C84F8[];
extern char D_006C8550[];

static inline void v3normalize(V3 *v)
{
    union { f32 f; u32 u; s32 s; } bits;
    f32 k;

    bits.f = v->x * v->x + v->y * v->y + v->z * v->z;
    bits.s = lib_fixunssfsi((f32)bits.u * -0.5f + 1.5973587e9f);
    k = bits.f;
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

void WatchTowerMissile_v2(void *self, V3 *pos, V3 *dir)
{
    V3 d;
    V3 tmp;
    V3 *p = &d;

    d = *dir;
    v3normalize(p);
    tmp = *p;
    tmp = *pos;
    FUN_001552e0(&tmp, 2.0f, 15, 50, D_006C84F8, &d);
    tmp = *pos;
    FUN_001552e0(&tmp, 2.0f, 15, 50, D_006C8550, &d);
}
