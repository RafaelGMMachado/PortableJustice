/* Hypothesis: float add-assign. */
#include "../include/function_names.h"
struct A { char p[0x3C]; float f3C; };
struct B { char p[8]; float f8; };

void Power_EffectFlashEvade_v5(struct A *a, struct B *b)
{
    b->f8 = b->f8 + a->f3C;
}
