#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellFlyingCharge_construct(void *, int, int, int, int, int);

void *SkillFlyingCharge_v5(int a, int b, int c, int d, short e)
{
    return SpellFlyingCharge_construct(FUN_0017b380(0x6C), e, d, b, c, a);
}
