#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellGeyser_construct(void *, int, int, int, int, int);

void *SkillGeyser_v5(int a, int b, int c, int d, short e)
{
    return SpellGeyser_construct(FUN_0017b380(0x4C), e, d, b, c, a);
}
