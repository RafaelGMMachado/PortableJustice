#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef float f32;
typedef struct V3 { f32 x, y, z; } V3;
void FUN_00155c80(BYREF(V3), f32, void *, void *, void *, s32);
void GGroddScepterEffect_v5(void *arg0, V3 *arg1) {
    V3 v = *arg1;
    FUN_00155c80(BYREF_ARG(v), 1.25f, 0, 0, 0, 0);
}
