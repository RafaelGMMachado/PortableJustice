#include "../include/function_names.h"
typedef int s32;
asm(".extern D_003F7B28, 4");
asm(".extern D_003F7B20, 4");
typedef struct Level { char pad0[0x10]; void *data; char pad14[0xC]; s32 mark; char pad24[4]; } Level;
extern Level D_005ADA50[];
extern s32 D_003F7B28;
extern s32 D_003F7B20;
extern char D_003D02A8[];
extern char D_005AE450[];
extern void debug_print(s32, char *, s32);
extern void FUN_001a52d8(s32);
extern void FUN_00175a90(void *);

void FUN_00175148(s32 mark) {
    debug_print(2, D_003D02A8, mark);
    D_005AE450[0] = 0;
    FUN_001a52d8(mark);
    while (D_003F7B28 > 0 && mark >= D_005ADA50[D_003F7B28 - 1].mark) {
        FUN_00175a90(D_005ADA50[D_003F7B28 - 1].data);
    }
    D_003F7B20++;
}
