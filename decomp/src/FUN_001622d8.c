/* Volta as opções do jogo ao estado inicial. Nomes são hipóteses. */
#include "../include/function_names.h"
asm(".extern D_003F7608, 4");
asm(".extern D_003F75C8, 4");
#include "../include/common.h"

extern s8 D_004D5B28[], D_00575238[];
extern u8 D_003F7750[];
extern s8 D_003F7D90, D_003F73E0, D_003F78AC, D_003F78BF, D_003FAC51;
extern s32 D_003FABA8, D_003F6EE0, D_003F7870, D_003FABC4;
extern f32 D_003FAB9C;
extern f32 D_003F7608;
extern s32 D_003F75C8;
extern struct { s8 b[0x14]; } D_00575A18;

extern void FUN_001799b8(s32);
extern void FUN_0019a018(void);
extern void *level_script_threads_get(void);
extern void FUN_00386528(void *);
extern void *FUN_0019d8e0(void);
extern void FUN_0019d928(void *);
extern void FUN_0019d6a0(void);
extern void FUN_0019d2b0(void);
extern void FUN_001cce08(void);
extern void FUN_00171580(void);

void FUN_001622d8(void)
{
    D_00575238[0] = D_003F7750[0];
    D_003F73E0 = 1;
    D_003F6EE0 = 0;
    D_003F7D90 = 1;
    D_004D5B28[0] = 0;
    D_003F78AC = 0;
    D_003F7870 = 0;
    D_003F78BF = 0;
    D_00575A18.b[9] = 0;
    D_00575A18.b[0x12] = 0;
    D_003F7608 = 1.0f;
    D_003FABA8 = 2;
    D_003FAB9C = 1.0f;
    D_003FAC51 = 0;
    D_003FABC4 = 0;
    D_003F75C8 = 0;
    FUN_001799b8(0);
    FUN_0019a018();
    FUN_00386528(level_script_threads_get());
    FUN_0019d928(FUN_0019d8e0());
    FUN_0019d6a0();
    FUN_0019d2b0();
    FUN_001cce08();
    FUN_00171580();
}
