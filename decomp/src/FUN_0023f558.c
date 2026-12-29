#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellThanaStrike_construct(void *, int, int, int, int, int);

void *SkillThanaStrike_v5(int a, int b, int c, int d, short e)
{
    return SpellThanaStrike_construct(FUN_0017b380(0x58), e, d, b, c, a);
}
