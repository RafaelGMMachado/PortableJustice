#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003FAD60, 4");
asm(".extern D_003F78BF, 1");
asm(".extern D_003F7AE0, 4");

extern s32 D_003F6ECC;
extern s32 D_003F6ED0;
extern s32 D_003F72B4;
extern s32 D_003F85F8;
extern s32 D_003FABF0;
extern s32 D_003FAD60;
extern s8 D_003F78BF;
extern s32 D_003F7AE0;

extern s32 FUN_0019a250(void);
extern void FUN_001686d8(void);
extern void FUN_00168728(s32);
extern void FUN_00168000(void);
extern void FUN_00171170(s32);
extern void FUN_00169dd8(void);
extern void FUN_001691a8(s32, s32);

void task_HUD_Draw(void) {
    s32 i;

    if (D_003F6ED0 == 0 && D_003F72B4 == 0 && FUN_0019a250() == 0) {
        FUN_001686d8();
        D_003FAD60 = D_003FABF0 == 1;
        for (i = 0; i < D_003F85F8; i++) {
            FUN_00168728(i);
        }
        FUN_00168000();
        if (D_003F78BF == 0 && FUN_0019a250() == 0) {
            FUN_00171170(D_003F7AE0);
        }
        FUN_00169dd8();
        if (D_003F6ECC == 0) {
            FUN_001691a8(D_003F85F8, 1);
        }
    }
}
