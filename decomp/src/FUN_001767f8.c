#include "../include/function_names.h"
extern char D_003F7BC0;
extern char D_003F7BC1;
extern char D_003F7BD8;
extern char D_003D0468[];
extern void FUN_00148cc0(int);
extern void FUN_00176878(int);
extern void FUN_00147710(void);
extern void FUN_00148cc8(void);
extern void debug_print(int, char *);
extern void sceCdStPause(void);
asm(".extern D_003F7BC0, 1");
asm(".extern D_003F7BC1, 1");
asm(".extern D_003F7BD8, 1");

void FUN_001767f8(void)
{
    FUN_00148cc0(0xFFFFFF);
    if (D_003F7BC0) {
again:
        FUN_00176878(0);
        FUN_00147710();
        if (D_003F7BC0)
            goto again;
    }
    FUN_00148cc8();
    if (D_003F7BC1) {
        debug_print(2, D_003D0468);
        sceCdStPause();
        D_003F7BC1 = 0;
        D_003F7BD8 = 1;
    }
}
