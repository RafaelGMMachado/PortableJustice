#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003FA1A4, 4");
asm(".extern D_003FA174, 4");
asm(".extern D_003FA198, 4");
asm(".extern D_003FA1B8, 4");
asm(".extern D_003FA1AC, 4");
asm(".extern D_003FA210, 4");
asm(".extern D_003FA1BC, 4");
asm(".extern D_003FA1A8, 4");
asm(".extern D_003FA158, 4");
asm(".extern D_003FA164, 4");
asm(".extern D_003FA1D4, 4");
asm(".extern D_003FA1C0, 4");
asm(".extern D_003FA1A0, 1");

typedef struct { s32 f0; s32 f4; } Res;

extern s32 D_003FA1A4;
extern u8 D_003F78BF;
extern u8 D_003FA1A0;
extern s32 D_003FA174;
extern u8 D_003FA818;
extern s32 D_003FA198;
extern s32 D_003FA1B8;
extern s32 D_003FA0FC;
extern s32 D_003FA1AC;
extern s32 D_003FA210;
extern s32 D_003FA1BC;
extern s32 D_003FA1A8;
extern s32 D_003FA158;
extern s32 D_003FA164;
extern s32 D_003F6EFC;
extern s32 D_003FA1D4;
extern s32 D_003FA1C0;

extern void FUN_0018a0a8(void);
extern s32 FUN_0017b4e0(void);
extern void FUN_0019bf68(s32);
extern void FUN_0032f710(s32, s32, s32);
extern Res *lump_find_entry(s32, s32, s32);
extern void FUN_001a43f8(s32, s32, f32);

void FUN_003300f0(s32 id, s32 arg)
{
    if (D_003FA1A4 != 0) {
        FUN_0018a0a8();
        if (id != -1) {
            D_003FA1A0 = D_003F78BF;
            D_003F78BF = 1;
            D_003FA174 = id;
            D_003FA818 = 2;
        }
        D_003FA198 = arg;
        D_003FA1B8 = -1;
        D_003FA0FC = 0;
        D_003FA1AC = 0;
        D_003FA210 = 0;
        D_003FA1BC = FUN_0017b4e0();
        if (D_003FA1A8 != 0) {
            FUN_0019bf68(1);
        }
        D_003FA164 = D_003FA158;
        FUN_0032f710(D_003FA158, 0, 0);
        FUN_001a43f8(lump_find_entry(D_003F6EFC, D_003FA1D4, 1)->f4, 0, 1.0f);
        D_003FA1C0 = FUN_0017b4e0();
    }
}
