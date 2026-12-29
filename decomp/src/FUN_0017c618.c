#include "../include/function_names.h"
asm(".extern D_003F7CB0, 4");
typedef int s32;
typedef struct Pool { char pad[0x48]; } Pool;

extern s32 D_003F7CB0;
extern Pool D_005CE3C0[];
extern char D_005CE6D8[];
extern void FUN_0017ce48(Pool *);
extern void FUN_0017c068(void *);

void heap_shutdown_all(void)
{
    s32 i;

    for (i = 0; i < D_003F7CB0; i++) {
        FUN_0017ce48(&D_005CE3C0[i]);
    }
    FUN_0017c068(D_005CE6D8);
}
