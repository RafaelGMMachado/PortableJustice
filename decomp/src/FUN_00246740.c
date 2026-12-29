#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellBCPowerKick_construct(void *, int, int, int, int, int);

void *SkillBCPowerKick_v5(int a, int b, int c, int d, short e)
{
    return SpellBCPowerKick_construct(FUN_0017b380(0x44), e, d, b, c, a);
}
