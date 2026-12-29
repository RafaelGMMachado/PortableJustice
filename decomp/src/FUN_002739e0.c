#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct Ref__FUN_00106570 { char p[20]; void *back; };
struct Slot__FUN_00106570 { struct Ref__FUN_00106570 *ref; char p[28]; };
struct O__FUN_00106570 { int x0; char count; char max; short flags; int x8; struct Slot__FUN_00106570 s[1]; };
struct O__FUN_00394d90 { char *vt; };
extern char D_003BD678[];
void FUN_00106570(struct O__FUN_00106570 *a0);
struct O__FUN_00394d90 *IAnimation_construct_00394d90(struct O__FUN_00394d90 *a0);
struct O__FUN_00394d90 *CreatureAnimation_construct_002739e0(struct O__FUN_00394d90 *arg0, s32 arg1) {
    IAnimation_construct_00394d90(arg0);
    (*(s32 *)((char *)arg0 + 0x4)) = arg1;
    (*(s32 *)((char *)arg0 + 0x8)) = 0;
    arg0->vt = D_003BD678;
    FUN_00106570((struct O__FUN_00106570 *)(__SIZE_TYPE__)(arg1 + 0xA8));
    return arg0;
}
