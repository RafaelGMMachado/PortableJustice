#include "../include/function_names.h"
asm(".extern D_003F7EB8, 4");
extern int D_003F7EB8;
extern void FUN_001951a8(int);

void pathfinding_reset(void)
{
    if (D_003F7EB8)
        FUN_001951a8(D_003F7EB8);
}
