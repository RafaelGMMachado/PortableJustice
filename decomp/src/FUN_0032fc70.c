#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

extern s8 D_004C2200[];
extern s32 FUN_0014feb8(void);
extern void FUN_00118980(s8 *);
extern void FUN_0032f5e0(s32);

asm(".extern D_003FA164, 4");
asm(".extern D_003FA1B4, 4");
extern s32 D_003FA164;
extern s32 D_003FA1B4;

void task_flashPlayerDraw(void) {
    if (D_003FA164 != 0) {
        if (D_003FA1B4 != 0) {
            FUN_00118980(D_004C2200);
        }
        if (FUN_0014feb8() == 0) {
            FUN_0032f5e0(D_003FA164);
        }
    }
}
