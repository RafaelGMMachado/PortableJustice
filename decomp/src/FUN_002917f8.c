#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
asm(".extern D_003F982C, 4");

typedef struct { u8 a[8]; s32 b; } T12;
extern char D_003E4778[];
extern void *D_003F982C;
extern char D_006C9BA8[];
extern char D_006C9C00[];

void FUN_00155c80(T12 *, f32, s32, void *, void *, s32);
void *lump_get_entry(void *, void *, s32);
void FUN_001a43f8(void *, void *, f32);

void WaterboltEffect_v5(void **arg0, T12 *arg1) {
    T12 sp0;

    sp0 = *arg1;
    FUN_00155c80(&sp0, 2.0f, 0, D_006C9C00, D_006C9BA8, 0);
    FUN_001a43f8(lump_get_entry(D_003E4778, D_003F982C, 1), *arg0, 1.0f);
}
