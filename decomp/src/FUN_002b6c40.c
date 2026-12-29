#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef float f32;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct O { s32 pad; V3 pos; f32 v; u8 flag; } O;
extern f32 D_003F737C;
void StandardExternalForce_v1(O *arg0) {
    V3 t;
    t.x = 0; t.y = 0; t.z = 0;
    arg0->pos = t;
    arg0->v = -D_003F737C / 60.0f;
    arg0->flag = 0;
}
