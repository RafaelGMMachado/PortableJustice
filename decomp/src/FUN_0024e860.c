#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void * SpellSGHeatVision_construct(void *, int, int, int, int, int);

void * SkillSGHeatVision_v5(int a, int b, int c, int d, short e)
{
    return SpellSGHeatVision_construct(FUN_0017b380(0x110), e, d, b, c, a);
}
