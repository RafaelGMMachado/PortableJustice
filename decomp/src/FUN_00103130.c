/* Comando de script: liga o modo de fim de fase e marca o bit do modo atual. */
#include "../include/function_names.h"
#include "../include/common.h"

extern s8 D_003F7D52;
extern u8 D_003F73E0;
extern u8 D_003F7D90;
extern s32 D_003F7870;
extern u8 D_003FAC51;
extern s32 D_003F786C;
extern s32 D_003F7604;
extern u32 D_005CD868[];
extern void FUN_001816c8(void);
extern void FUN_00179c80(void);

s32 script_saveEndConfig(void)
{
    D_003F73E0 = 0;
    D_003F7D90 = 0;
    D_003F7870 = 1;
    D_003FAC51 = 1;
    D_003F786C = 1;
    if (D_003F7D52)
        FUN_001816c8();
    if (D_003F7604 == 1)
        D_005CD868[0] |= 8;
    else if (D_003F7604 == 2)
        D_005CD868[0] |= 0x10;
    else if (D_003F7604 == 3)
        D_005CD868[0] |= 0x20;
    else if (D_003F7604 == 4)
        D_005CD868[0] |= 0x40;
    FUN_00179c80();
    return 0;
}
