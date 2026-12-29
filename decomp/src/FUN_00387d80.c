#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct Obj__FUN_00388370 { int a, b, c; void *vt; u16 h0; u16 h1; f32 f; };
extern char D_003B7D38[];
struct Obj__FUN_00388370 *PlayerState_construct_00388370(struct Obj__FUN_00388370 *a0, struct Obj__FUN_00388370 *a1);
struct Obj__FUN_00388370 *PlayerStateFlying_construct_00387d80(struct Obj__FUN_00388370 *arg0, struct Obj__FUN_00388370 *arg1) {
    PlayerState_construct_00388370(arg0, arg1);
    arg0->vt = D_003B7D38;
    arg0->h0 = arg1->h0;
    arg0->h1 = arg1->h1;
    arg0->f = arg1->f;
    return arg0;
}
