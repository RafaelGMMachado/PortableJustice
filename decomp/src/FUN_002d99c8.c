#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_002d9c98(void *);                             /* extern */
s32 FUN_002da2d0(void *);                             /* extern */
s32 FUN_002da470(void *);                             /* extern */
s32 FUN_002da640(void *);                             /* extern */
s32 FUN_002da6e0(void *);                             /* extern */
s32 FUN_002da740(void *);                             /* extern */
s32 FUN_002da858(void *);                             /* extern */
s32 FUN_002dada0(void *);                             /* extern */
s32 FUN_002dae20(void *);                             /* extern */
s32 FUN_002daea8(void *);                             /* extern */
s32 FUN_002db0e0(void *);                             /* extern */
s32 FUN_002dcee8(void *);                             /* extern */
s32 FUN_002dd140(void *);                             /* extern */
s32 FUN_002dd318(void *);                             /* extern */
s32 FUN_002dd3e8(void *);                             /* extern */
s32 FUN_002dd4c0(void *);                             /* extern */
s32 FUN_002dd8a8(void *);                             /* extern */

void boss_Darkseid_v23(void *arg0) {
    u32 temp_v1;

    FUN_002d9c98(arg0);
    temp_v1 = (*(s32 *)((char *)arg0 + 0x488));
    switch (temp_v1) {
    case 0:
        FUN_002da2d0(arg0);
        return;
    case 1:
        FUN_002da470(arg0);
        return;
    case 2:
        FUN_002da640(arg0);
        return;
    case 3:
        FUN_002da6e0(arg0);
        return;
    case 4:
        FUN_002da740(arg0);
        return;
    case 5:
        FUN_002da858(arg0);
        return;
    case 6:
        FUN_002dada0(arg0);
        return;
    case 7:
        FUN_002dae20(arg0);
        return;
    case 8:
        FUN_002daea8(arg0);
        return;
    case 9:
        FUN_002db0e0(arg0);
        return;
    case 10:
        FUN_002dcee8(arg0);
        return;
    case 11:
        FUN_002dd140(arg0);
        return;
    case 12:
        FUN_002dd318(arg0);
        return;
    case 13:
        FUN_002dd3e8(arg0);
        return;
    case 14:
        FUN_002dd4c0(arg0);
        return;
    case 15:
        FUN_002dd8a8(arg0);
        /* fallthrough */
    default:
        return;
    }
}