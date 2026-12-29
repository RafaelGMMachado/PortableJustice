/* Lazily creates the manager. */
#include "../include/function_names.h"
extern void *D_003F7AE0;
extern void *FUN_0017c778(int);
extern void *HUDMessageManager_construct(void *);
asm(".extern D_003F7AE0, 4");

void FUN_00170528(void)
{
    if (D_003F7AE0 == 0)
        D_003F7AE0 = HUDMessageManager_construct(FUN_0017c778(0x28));
}
