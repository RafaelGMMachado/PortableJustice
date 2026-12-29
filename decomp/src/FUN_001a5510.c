#include "../include/function_names.h"
extern void sound_reset(void);
extern void FUN_001a0e20(int, int, int);

void FUN_001a5510(void)
{
    sound_reset();
    FUN_001a0e20(0xA0, 0, 0);
}
