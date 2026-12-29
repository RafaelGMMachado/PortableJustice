#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct S__FUN_00381b98 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ u8 padE[2];
    /* 0x10 */ void *unk10;
};

extern u8 D_003B2F58;
extern s32 D_003CB0B8;

extern s32 FUN_0017b478(s32, s32 *);

struct S__FUN_00381b98 *DArray_EffectProjectileRemnant_Remnant_construct(
    struct S__FUN_00381b98 *arg0,
    s32 arg1
) {
    arg0->unk4 = 0;
    arg0->unkC = 0;
    arg0->unk8 = arg1;

    arg0->unk10 = &D_003B2F58;

    arg0->unk0 = FUN_0017b478(
        arg1 * 0x34,
        &D_003CB0B8
    );

    return arg0;
}
