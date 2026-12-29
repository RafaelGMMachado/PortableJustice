#include "../include/function_names.h"
typedef int s32; typedef float f32;
typedef struct V3 { s32 a, b, c; } V3;
void *FUN_0017b380(s32 n);
s32 LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
static inline V3 *cp(V3 *d, V3 *s) { *d = *s; return d; }

void RobotBlastRedProjectileEffect_v2(void *unused, V3 *p) {
    V3 v;
    LightEffect_construct(FUN_0017b380(200), cp(&v, p), 0, 0,
                 200.0f, 90.0f, 10.0f, -16.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                 72.0f, 12.0f, 1.0f, 0.5f);
}
