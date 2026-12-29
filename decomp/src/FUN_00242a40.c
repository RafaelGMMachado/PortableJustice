#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellBullseye_construct(void *, int, int, int, int, int);

void *SkillBullseye_v5(int a, int b, int c, int d, short e)
{
    return SpellBullseye_construct(FUN_0017b380(0x40), e, d, b, c, a);
}
