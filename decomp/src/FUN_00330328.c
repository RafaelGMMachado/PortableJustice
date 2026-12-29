#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
asm(".extern D_003FA15C, 4");
asm(".extern D_003FA164, 4");
asm(".extern D_003FA174, 4");
asm(".extern D_003FA1A4, 4");
asm(".extern D_003FA1A8, 4");
asm(".extern D_003FA1AC, 4");
asm(".extern D_003FA1B8, 4");
asm(".extern D_003FA1A0, 1");

extern char D_003ED808[];
extern s32 D_003FA0FC[1];
extern s32 D_003FA15C;
extern s32 D_003FA164;
extern s32 D_003FA174;
extern s32 D_003FA1A4;
extern s32 D_003FA1A8;
extern s32 D_003FA1AC;
extern s32 D_003FA1B8;
extern u8 D_003FA1A0;
extern s8 D_003FA818[1];
extern s8 D_003F78BF[1];

extern void FUN_0032fb00(s32);
extern void FUN_0019bf68(s32);
extern void heap_shutdown_all(void);
extern s32 FUN_0017b418(void);
extern s32 FUN_0017b4e0(void);
extern s32 FUN_001651b0(s32);
extern void debug_print(s32, char *, s32, s32, s32);

void FUN_00330328(void) {
    if (D_003FA1A4 != 0) {
        char *fmt;
        s32 a;
        s32 b;
        //P0
        D_003FA174 = -1;
        D_003FA818[0] = -1;
        D_003FA1B8 = -1;
        D_003F78BF[0] = D_003FA1A0;
        D_003FA0FC[0] = 0;
        D_003FA164 = 0;
        D_003FA1AC = 0;
        //P1
        FUN_0032fb00(D_003FA15C);
        if (D_003FA1A8 != 0)
            FUN_0019bf68(0);
        heap_shutdown_all();
        fmt = D_003ED808;
        a = FUN_0017b418() >> 10;
        b = FUN_0017b4e0() >> 10;
        debug_print(0x40000, fmt, a, b, FUN_001651b0(0));
    }
}
