#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellWaterbolt_construct(void *, int, int, int, int, int);

void *SkillWaterbolt_v5(int a, int b, int c, int d, short e)
{
    return SpellWaterbolt_construct(FUN_0017b380(0x7C), e, d, b, c, a);
}
