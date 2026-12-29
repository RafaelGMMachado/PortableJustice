#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellRapidFire_construct(void *, int, int, int, int, int);

void *SkillRapidFire_v5(int a, int b, int c, int d, short e)
{
    return SpellRapidFire_construct(FUN_0017b380(0x44), e, d, b, c, a);
}
