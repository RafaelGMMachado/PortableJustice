#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellFireBlast_construct(void *, int, int, int, int, int);

void *SkillFireBlast_v5(int a, int b, int c, int d, short e)
{
    return SpellFireBlast_construct(FUN_0017b380(0xBC), e, d, b, c, a);
}
