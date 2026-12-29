#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellPinball_construct(void *, int, int, int, int, int);

void *SkillPinball_v5(int a, int b, int c, int d, short e)
{
    return SpellPinball_construct(FUN_0017b380(0x98), e, d, b, c, a);
}
