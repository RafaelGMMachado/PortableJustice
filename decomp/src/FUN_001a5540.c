#include "../include/function_names.h"
extern void sound_init_spu(void);
extern void FUN_001a0e20(int, int, int);

void FUN_001a5540(void)
{
    sound_init_spu();
    FUN_001a0e20(0x20, 0, 0);
}
