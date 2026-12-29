#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef struct E40 { char pad[36]; s16 v; char r[2]; } E40;
asm(".extern D_003F8248, 4");
extern E40 D_003D51A8[];
extern char D_003F8248[];
s32 lib_sprintf(s32, char *, s32);

void FUN_001aa650(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_a2;

    if (arg2 < (arg3 - 4)) {
        E40 *e;
        e = &D_003D51A8[arg1];
        var_a2 = e->v + arg2;
    } else {
        var_a2 = 401 - (arg3 - arg2);
    }
    lib_sprintf(arg0, D_003F8248, var_a2);
}
