#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct Obj__FUN_003884d8 { void *vt; f32 a[3]; f32 b; };
extern char D_003C2F80[];
void FUN_00174900(f32 *a0, f32 *a1);
void IEffects_construct_003884d8(struct Obj__FUN_003884d8 *a0, struct Obj__FUN_003884d8 *a1);
struct Obj__FUN_003884d8 *StandardEffects_construct_003882c0(struct Obj__FUN_003884d8 *arg0, struct Obj__FUN_003884d8 *arg1) {
    IEffects_construct_003884d8(arg0, arg1);
    arg0->vt = D_003C2F80;
    FUN_00174900(arg0->a, arg1->a);
    arg0->a[1] = arg1->a[1];
    return arg0;
}
