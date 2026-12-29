#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;


extern char D_003F7F18[];
extern char D_003D2638[];
extern u16 D_003FB01C;
extern u16 D_003FB01C_a[1] asm("D_003FB01C");
extern s32 lib_sscanf(char *, char *, s32 *, s32 *);
extern void debug_print(s32, char *, char *);
extern void FUN_0019b950(s32);

void FUN_0019b888(char *str) {
    s32 v[2];

    v[0] = -1;
    v[1] = -1;
    if (lib_sscanf(str, D_003F7F18, &v[0], &v[1]) != 2) {
        debug_print(2, D_003D2638, str);
    } else {
        if (v[0] == 7)
            v[0] = 6;
        if (((D_003FB01C_a[0] >> v[0]) ^ 1) & 1) {
            FUN_0019b950(v[0]);
            D_003FB01C_a[0] |= 1 << v[0];
        }
    }
}
