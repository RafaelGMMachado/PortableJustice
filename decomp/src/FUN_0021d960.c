#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellPsychicPulse_construct(void *, int, int, int, int, int);

void *SkillPsychicPulse_v5(int a, int b, int c, int d, short e)
{
    return SpellPsychicPulse_construct(FUN_0017b380(0x3C), e, d, b, c, a);
}
