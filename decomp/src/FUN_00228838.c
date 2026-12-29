#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellSpeedBoost_construct(void *, int, int, int, int, int);

void *SkillSpeedBoost_v5(int a, int b, int c, int d, short e)
{
    return SpellSpeedBoost_construct(FUN_0017b380(0x4C), e, d, b, c, a);
}
