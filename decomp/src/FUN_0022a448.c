#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellWhirlwind_construct(void *, int, int, int, int, int);

void *SkillWhirlwind_v5(int a, int b, int c, int d, short e)
{
    return SpellWhirlwind_construct(FUN_0017b380(0x218), e, d, b, c, a);
}
