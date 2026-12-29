/* Hypothesis: float add-assign. */
#include "../include/function_names.h"
struct A { char p[0x388]; float f388; };
struct B { char p[8]; float f8; };

void Power_EffectShapeShift_v5(struct A *a, struct B *b)
{
    b->f8 = b->f8 + a->f388;
}
