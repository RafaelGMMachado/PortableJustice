#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellMindControl_construct(void *, int, int, int, int, int);

void *SkillMindControl_v5(int a, int b, int c, int d, short e)
{
    return SpellMindControl_construct(FUN_0017b380(0x74), e, d, b, c, a);
}
