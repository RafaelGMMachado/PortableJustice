#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellBCFlyingCharge_construct(void *, int, int, int, int, int);

void *SkillBCFlyingCharge_v5(int a, int b, int c, int d, short e)
{
    return SpellBCFlyingCharge_construct(FUN_0017b380(0x6C), e, d, b, c, a);
}
