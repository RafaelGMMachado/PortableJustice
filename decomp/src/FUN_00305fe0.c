#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct {
    u8 pad[0x47C];
    u32 unk47C;
} FUN_00305fe0_Inner;

typedef struct {
    FUN_00305fe0_Inner *unk0;
    u8 pad[0x130];
    s32 unk134;
} FUN_00305fe0_Outer;

extern u8 D_003E9C78;
extern u8 D_003E9D50;

void FUN_001a5bd0(void *arg0);
void FUN_001a5a88(void *arg0, void *arg1, void *arg2, f32 arg3);

void GuardianAttackState_v2(FUN_00305fe0_Outer *arg0) {
    arg0->unk0->unk47C = 0;

    FUN_001a5bd0((u8 *)arg0->unk0 + 0x1D8);

    if (arg0->unk134 == 5) {
        FUN_001a5a88(
            &D_003E9C78,
            &D_003E9D50,
            arg0->unk0,
            1.0f
        );
    }
}
