/* Construtor derivado: base FUN_0027e0d8, depois o vptr (+0x10) e um s16 (+0x14). */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct {
    /* 0x00 */ u8 base[0x10];
    /* 0x10 */ void *vtbl;
    /* 0x14 */ s16 unk14;
} Obj285C28;

void ProjectileEffect_construct(void *self, s32 arg1, s32 arg2);    /* extern */
extern s32 D_003BF3A8[];

Obj285C28 *ElectricArcEffect_construct(Obj285C28 *self, s32 arg1, s32 arg2, s16 arg3) {
    ProjectileEffect_construct(self, arg1, arg2);
    self->vtbl = D_003BF3A8;
    self->unk14 = arg3;
    return self;
}
