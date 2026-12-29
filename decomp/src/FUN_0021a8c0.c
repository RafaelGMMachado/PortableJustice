#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellThrowTiara_construct(void *, int, int, int, int, int);

void *SkillThrowTiara_v5(int a, int b, int c, int d, short e)
{
    return SpellThrowTiara_construct(FUN_0017b380(0x3C), e, d, b, c, a);
}
