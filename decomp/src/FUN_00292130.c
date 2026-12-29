#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern char D_006C9D60[];
extern char D_004D5838[];

extern void FUN_00155788(V3 *p, char *t0, char *t1, f32 a);
extern void *FUN_0017b380(s32 n);
extern void LightEffect_construct(void *o, V3 *p, s32 a, s32 b,
                         f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8,
                         f32 f9, f32 f10, f32 f11, f32 f12);

void KeyRapidFireEffect_v2(void *self, V3 *src)
{
    V3 v;
    void *o;

    v = *src;
    FUN_00155788(&v, D_006C9D60, D_004D5838, 4.0f);
    o = FUN_0017b380(200);
    v = *src;
    LightEffect_construct(o, &v, 0, 0, 100.0f, 100.0f, 100.0f, -16.0f, 200.0f, 100.0f, 100.0f, 0.0f,
                 72.0f, 12.0f, 1.0f, 0.5f);
}
