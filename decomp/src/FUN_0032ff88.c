#include "../include/function_names.h"
typedef int s32; typedef unsigned char u8; typedef float f32; typedef double f64;
extern s32 D_003FA1A4, D_003FA1BC, D_003FA1A8, D_003FA15C, D_003FA164, D_003FA174, D_003FA0FC, D_003FA1AC, D_003FA1B8, D_003FA1C0;
extern u8 D_003FA1A0;
extern u8 D_003F78BF;
extern u8 D_003FA818;
extern char D_003ED6D8[], D_003ED728[], D_003ED778[];
asm(".extern D_003FA1A4, 4");
asm(".extern D_003FA1BC, 4");
asm(".extern D_003FA1A8, 4");
asm(".extern D_003FA15C, 4");
asm(".extern D_003FA164, 4");
asm(".extern D_003FA1A0, 1");
asm(".extern D_003FA174, 4");
asm(".extern D_003FA0FC, 4");
asm(".extern D_003FA1AC, 4");
asm(".extern D_003FA1B8, 4");
asm(".extern D_003FA1C0, 4");
extern void FUN_0018a0a8(void);
extern s32 FUN_0017b4e0(void);
extern s32 FUN_0017b418(void);
extern s32 FUN_001651b0(s32);
extern void debug_print(s32, const char *, ...);
extern void FUN_0019bf68(s32);
extern void FUN_0032f710(s32, s32, s32);
extern f64 lib_fptodp(f32);

static inline s32 delta(s32 a, s32 b) { return b - a; }

static inline void report2(const char *msg, s32 *used)
{
    debug_print(0x40000, msg, FUN_0017b418() >> 10, *used >> 10, FUN_001651b0(0));
}

static inline void report(const char *msg, s32 *used)
{
    *used = FUN_0017b4e0();
    debug_print(0x40000, msg, FUN_0017b418() >> 10, *used >> 10, FUN_001651b0(0));
}

void FUN_0032ff88(s32 mode)
{
    if (D_003FA1A4) {
        FUN_0018a0a8();
        report(D_003ED6D8, &D_003FA1BC);
        if (D_003FA1A8)
            FUN_0019bf68(1);
        D_003FA1A0 = D_003F78BF;
        D_003F78BF = 1;
        D_003FA164 = D_003FA15C;
        D_003FA174 = mode;
        D_003FA818 = 3;
        D_003FA0FC = 0;
        FUN_0032f710(D_003FA15C, 0, 0);
        D_003FA1AC = 0;
        D_003FA1B8 = -1;
        D_003FA1C0 = FUN_0017b4e0();
        report2(D_003ED728, &D_003FA1C0);
        debug_print(0x40000, D_003ED778, lib_fptodp((f32)delta(D_003FA1C0, D_003FA1BC) * (1.0f / 1048576.0f)));
    }
}
