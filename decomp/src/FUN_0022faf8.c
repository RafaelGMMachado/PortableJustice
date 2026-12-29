#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellCreateCreature_construct(void *, int, int, int, int, int);

void *SkillCreateCreature_v5(int a, int b, int c, int d, short e)
{
    return SpellCreateCreature_construct(FUN_0017b380(0x30), e, d, b, c, a);
}
