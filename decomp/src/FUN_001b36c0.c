#include "../include/function_names.h"
extern char D_003F845C;
extern void sprite_manager_shutdown(void);

void FUN_001b36c0(void)
{
    D_003F845C = 0x64;
    sprite_manager_shutdown();
}
