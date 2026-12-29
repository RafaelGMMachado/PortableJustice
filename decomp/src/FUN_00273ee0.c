#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct O__FUN_003941d8 { char *vt; s32 a[3]; s32 b[1]; };
s32 StandardSteering_construct_002b63a0(void *a0, s32 a1);
struct O__FUN_003941d8 *IBehavior_construct_003941d8(struct O__FUN_003941d8 *a0);
s32 CreatureAnimation_construct_002739e0(void *, s32);      /* extern */
extern s8 D_003BD5F8[];

struct O__FUN_003941d8 *CreatureBehavior_construct_00273ee0(struct O__FUN_003941d8 *arg0, s32 arg1) {
    IBehavior_construct_003941d8(arg0);
    arg0->vt = (char *)D_003BD5F8;
    CreatureAnimation_construct_002739e0((char *)arg0 + 4, arg1);
    StandardSteering_construct_002b63a0((char *)arg0 + 0x10, arg1);
    return arg0;
}
