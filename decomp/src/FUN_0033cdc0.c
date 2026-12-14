#include "../include/common.h"

asm(".extern D_003FC050, 4");
asm(".extern D_003FC058, 4");
extern s32 D_003FC050;
extern s32 D_003FC058;

extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, s32);
extern void FUN_0033b540(void *);
extern void FUN_0033b550(void *, s32);

void FUN_0033cdc0(s32 on, s32 id)
{
    if (id == 0xFFFF) {
        if (on) {
            FUN_0017c720(&D_003FC050);
            FUN_0033b540(&D_003FC058);
        } else {
            FUN_0033b550(&D_003FC058, 2);
            FUN_0017c738(&D_003FC050, 2);
        }
    }
}
