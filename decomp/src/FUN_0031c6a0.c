#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern volatile int D_003F72E0;
float FUN_0031c6e8(void);
s32 lib_fixunssfsi(f32);
#ifdef __mips__
void FUN_0031c6a0(void) {
#else
/* O valor sai no v0 deixado pela chamada; no PC, precisa do return. */
u32 FUN_0031c6a0(void) {
    return
#endif
    lib_fixunssfsi(((f32) D_003F72E0 * 16.666666f) + FUN_0031c6e8());
}