#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellPhaseEvade_construct(void *, int, int, int, int, int);

void *SkillPhaseEvade_v5(int a, int b, int c, int d, short e)
{
    return SpellPhaseEvade_construct(FUN_0017b380(0x3C), e, d, b, c, a);
}
