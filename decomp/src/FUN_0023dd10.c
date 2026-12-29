#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellMaceThrow_construct(void *, int, int, int, int, int);

void *SkillMaceThrow_v5(int a, int b, int c, int d, short e)
{
    return SpellMaceThrow_construct(FUN_0017b380(0x8C), e, d, b, c, a);
}
