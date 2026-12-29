#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellPolymorph_construct(void *, int, int, int, int, int);

void *SkillPolymorph_v5(int a, int b, int c, int d, short e)
{
    return SpellPolymorph_construct(FUN_0017b380(0x80), e, d, b, c, a);
}
