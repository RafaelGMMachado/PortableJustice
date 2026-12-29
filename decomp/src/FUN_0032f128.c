#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0032f160(s32, s32);                           /* extern */
s32 lib_atoi(s32);                              /* extern */

void FUN_0032f128(s32 arg0, s32 arg1) {
#ifndef __mips__
    if (!arg1) /* script com a pilha vazia: no console, o endereço 6 é legível e vale zero, o nível que nunca é solto */
        return;
#endif
    FUN_0032f160(arg0, lib_atoi(arg1 + 6));
}
