#include "../include/function_names.h"
asm(".extern D_003F7980, 1");
extern char D_003F7980;
extern int D_003F7AE0;
extern void FUN_00170f98(int);
extern void FUN_00167fb0(void);
extern void FUN_0016b250(int);
extern int FUN_0016a1b0(void);

void task_HUD_Run(void)
{
    FUN_00170f98(D_003F7AE0);
    FUN_00167fb0();
    FUN_0016b250(FUN_0016a1b0());
    if (D_003F7980 != 0)
        D_003F7980 = (unsigned char)D_003F7980 - 1;
}
