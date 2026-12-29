#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellBirdOfPrey_construct(void *, int, int, int, int, int);

void *SkillBirdOfPrey_v5(int a, int b, int c, int d, short e)
{
    return SpellBirdOfPrey_construct(FUN_0017b380(0xCC), e, d, b, c, a);
}
