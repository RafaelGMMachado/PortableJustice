#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellExplodingBowShot_construct(void *, int, int, int, int, int);

void *SkillExplodingBowShot_v5(int a, int b, int c, int d, short e)
{
    return SpellExplodingBowShot_construct(FUN_0017b380(0x184), e, d, b, c, a);
}
