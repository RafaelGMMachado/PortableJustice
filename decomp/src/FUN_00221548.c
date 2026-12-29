#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellHeal_construct(void *, int, int, int, int, int);

void *SkillHeal_v5(int a, int b, int c, int d, short e)
{
    return SpellHeal_construct(FUN_0017b380(0x48), e, d, b, c, a);
}
