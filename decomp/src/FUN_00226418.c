#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellTimestop_construct(void *, int, int, int, int, int);

void *SkillTimestop_v5(int a, int b, int c, int d, short e)
{
    return SpellTimestop_construct(FUN_0017b380(0x38), e, d, b, c, a);
}
