#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellSuperPunch_construct(void *, int, int, int, int, int);

void *SkillSuperPunch_v5(int a, int b, int c, int d, short e)
{
    return SpellSuperPunch_construct(FUN_0017b380(0x60), e, d, b, c, a);
}
