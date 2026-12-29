#include "../include/function_names.h"
#include "../include/common.h"

typedef struct In2819d0 {
    char pad[8];
    f32 f8;
} In2819d0;

typedef struct O2819d0 {
    char pad[4];
    In2819d0 *p4;
} O2819d0;

extern void FUN_0011dd38(s32, f32, s32, s32, s32, s32, s32);
extern void FUN_00163408(f32, f32, s32, s32, s32, s32, s32, s32, s32);

void FHeadMouthEffect_v6(O2819d0 *self, s32 a1, s32 a2, s32 a3, s32 a4) {
    FUN_0011dd38(a2, 0.0f, 0x3C, 0, 0xFF, 0x64, 0x78);
    FUN_00163408(self->p4->f8, self->p4->f8, a2, a1, 0x40000000, 0, a3, a4, 0);
}
