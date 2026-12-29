#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct O__FUN_003941c0 { char *vt; };
extern char D_003BC6F0[];
struct O__FUN_003941c0 *IAction_construct(struct O__FUN_003941c0 *a0);
struct O__FUN_003941c0 *NoScriptAction_construct(struct O__FUN_003941c0 *arg0, s32 arg1) {
    IAction_construct(arg0);
    (*(s32 *)((char *)arg0 + 0x4)) = arg1;
    arg0->vt = D_003BC6F0;
    (*(s32 *)((char *)arg0 + 0x8)) = 1;
    (*(s32 *)((char *)arg0 + 0xC)) = 0;
    return arg0;
}