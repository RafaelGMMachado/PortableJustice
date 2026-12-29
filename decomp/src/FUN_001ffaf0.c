#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void * SpellHeatVision_construct(void *, int, int, int, int, int);

void * SkillHeatVision_v5(int a, int b, int c, int d, short e)
{
    return SpellHeatVision_construct(FUN_0017b380(0x110), e, d, b, c, a);
}
