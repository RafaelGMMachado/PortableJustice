#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellShockBowShot_construct(void *, int, int, int, int, int);

void *SkillShockBowShot_v5(int a, int b, int c, int d, short e)
{
    return SpellShockBowShot_construct(FUN_0017b380(0x188), e, d, b, c, a);
}
