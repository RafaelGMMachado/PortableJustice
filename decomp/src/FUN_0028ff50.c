#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
asm(".extern D_003F9804, 4");

typedef struct { u8 a[8]; s32 b; } T12;
extern char D_003E4608[];
extern void *D_003F9804;

void FUN_00124be0(T12 *, f32);
void *lump_get_entry(void *, void *, s32);
void FUN_001a4640(void *, T12 *, f32);
void FUN_001a4038(s32);

void ShockArrowEffect_v5(s32 *arg0, T12 *arg1) {
    T12 sp0;
    void *p;

    FUN_00124be0(arg1, 0.5f);
    p = lump_get_entry(D_003E4608, D_003F9804, 1);
    sp0 = *arg1;
    FUN_001a4640(p, &sp0, 1.0f);
    FUN_001a4038(arg0[22]);
    arg0[22] = -1;
}
