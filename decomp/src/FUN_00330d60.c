#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern char D_003FA250[]; /* deduzido */
extern char D_00575A21[];
s32 lib_strncmp(char *, char *, s32);
s32 FUN_00330d60(void) {
    return lib_strncmp(D_00575A21, D_003FA250, 6) == 0;
}
