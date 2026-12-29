#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellRainingArrows_construct(void *, int, int, int, int, int);

void *SkillRainingArrows_v5(int a, int b, int c, int d, short e)
{
    return SpellRainingArrows_construct(FUN_0017b380(0x1A4), e, d, b, c, a);
}
