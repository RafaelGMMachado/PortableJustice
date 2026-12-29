#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellBCScream_construct(void *, int, int, int, int, int);

void *SkillBCScream_v5(int a, int b, int c, int d, short e)
{
    return SpellBCScream_construct(FUN_0017b380(0x7C), e, d, b, c, a);
}
