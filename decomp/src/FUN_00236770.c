#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellFireBowShot_construct(void *, int, int, int, int, int);

void *SkillFireBowShot_v5(int a, int b, int c, int d, short e)
{
    return SpellFireBowShot_construct(FUN_0017b380(0x188), e, d, b, c, a);
}
