/* Calls FUN_0015f950 while D_003F7870 is clear. */
#include "../include/function_names.h"
extern int D_003F7870;
extern void FUN_0015f950(void);

void task_gameDrawAutoMap(void)
{
    if (D_003F7870 == 0)
        FUN_0015f950();
}
