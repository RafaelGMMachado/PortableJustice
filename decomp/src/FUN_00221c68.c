#include "../include/function_names.h"
extern void *FUN_0017b380(int);
extern void *SpellMirrorImage_construct(void *, int, int, int, int, int);

void *SkillMirrorImage_v5(int a, int b, int c, int d, short e)
{
    return SpellMirrorImage_construct(FUN_0017b380(0x144), e, d, b, c, a);
}
