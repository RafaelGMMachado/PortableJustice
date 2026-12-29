#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct Obj__FUN_003884a8 { void *vt; };
struct Obj__FUN_003884a8 *IBehavior_construct_003884a8(struct Obj__FUN_003884a8 *a0, struct Obj__FUN_003884a8 *a1);
s32 StandardSteering_construct_00388508(char *, char *);    /* extern */
s32 CreatureAnimation_construct_003885b0(char *, char *);    /* extern */
extern s8 D_003BD5F8[];

struct Obj__FUN_003884a8 *CreatureBehavior_construct_00388318(struct Obj__FUN_003884a8 *arg0, struct Obj__FUN_003884a8 *arg1) {
    IBehavior_construct_003884a8(arg0, arg1);
    arg0->vt = (void *)D_003BD5F8;
    CreatureAnimation_construct_003885b0((char *)arg0 + 4, (char *)arg1 + 4);
    StandardSteering_construct_00388508((char *)arg0 + 0x10, (char *)arg1 + 0x10);
    return arg0;
}
