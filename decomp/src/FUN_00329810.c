#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 m[6]; } Matrix;

extern Matrix D_006D18B8;
extern struct { s32 v; } D_003FA1A8;
extern f32 FUN_0019c1f0(f32 v);
extern f32 FUN_0019c268(f32 v);
extern s32 screen_width(void);
extern s32 FUN_0031c488(void);

void FUN_00329810(Matrix *a)
{
    D_006D18B8.m[0] = a->m[0];
    D_006D18B8.m[1] = a->m[2];
    D_006D18B8.m[2] = a->m[1];
    D_006D18B8.m[3] = a->m[3];
    D_006D18B8.m[4] = FUN_0019c1f0(a->m[4]);
    D_006D18B8.m[5] = FUN_0019c268(a->m[5]);
    D_006D18B8.m[4] -= (f32)(screen_width() >> 1);
    D_006D18B8.m[5] -= (f32)(FUN_0031c488() >> 1);
    if (D_003FA1A8.v)
        D_006D18B8.m[4] += FUN_0019c1f0(77.0f);
    if (!D_003FA1A8.v)
        D_006D18B8.m[5] += FUN_0019c268(16.0f);
}
