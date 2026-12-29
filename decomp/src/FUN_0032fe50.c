#include "../include/function_names.h"
#include "../include/common.h"

extern void FUN_00147c78(s32);
extern void FUN_0032fa88(void *);
extern void FUN_0017c7e8(void *);
extern s32 FUN_0017b418(void);
extern s32 FUN_0017b4e0(void);
extern s32 FUN_001651b0(s32);
extern void debug_print(s32, const char *, ...);
extern void FUN_0014fd50(void);
extern void FUN_00119140(void *);
typedef struct { s32 f0; void *p; } Res;
extern Res *lump_find_entry(s32, void *, s32);
extern void FUN_001a43f8(void *, s32, f32);
extern void character_select_reset(void);
extern void FUN_0019bf68(s32);
extern void heap_shutdown_all(void);
extern void FUN_0015f4d0(s32);
extern char D_003ED688[];
extern char D_004C2200[];
extern s32 D_003F6EFC;
extern void *D_003FA160;
extern s32 D_003FA164;
extern u8 D_003FA1A0;
extern s32 D_003FA1A8;
extern void *D_003FA1D8;
extern s8 D_003FA818;
extern s8 D_003F78BF;
asm(".extern D_003FA160, 4");
asm(".extern D_003FA164, 4");
asm(".extern D_003FA1A0, 1");
asm(".extern D_003FA1A8, 4");
asm(".extern D_003FA1D8, 4");
asm(".extern D_003F6EFC, 4");

void FUN_0032fe50(s32 arg)
{
    if (D_003FA160) {
        const char *fmt;
        s32 a;
        s32 b;

        if (!D_003FA818)
            FUN_00147c78(4);
        FUN_0032fa88(D_003FA160);
        FUN_0017c7e8(D_003FA160);
        fmt = D_003ED688;
        D_003FA160 = 0;
        D_003F78BF = D_003FA1A0;
        D_003FA164 = 0;
        a = FUN_0017b418() >> 10;
        b = FUN_0017b4e0() >> 10;
        debug_print(0x40000, fmt, a, b, FUN_001651b0(0));
        if (!D_003FA818) {
            FUN_0014fd50();
            FUN_00119140(D_004C2200);
        } else {
            FUN_001a43f8(lump_find_entry(D_003F6EFC, D_003FA1D8, 1)->p, 0, 1.0f);
            character_select_reset();
        }
        if (D_003FA1A8)
            FUN_0019bf68(0);
        heap_shutdown_all();
        D_003FA818 = -1;
        FUN_0015f4d0(arg);
    }
}
