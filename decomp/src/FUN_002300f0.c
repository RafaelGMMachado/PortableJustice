#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellGrinders_construct(void *, int, int, int, int, int);

void *SkillGrinders_v5(int a, int b, int c, int d, short e)
{
    return SpellGrinders_construct(FUN_0017b380(0x258), e, d, b, c, a);
}
