#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellSwordOfAtlantis_construct(void *, int, int, int, int, int);

void *SkillSwordOfAtlantis_v5(int a, int b, int c, int d, short e)
{
    return SpellSwordOfAtlantis_construct(FUN_0017b380(0x5C), e, d, b, c, a);
}
