/* Hypothesis: float copy. */
#include "../include/function_names.h"
struct A { char p[0x10]; float f10; };
struct B { char p[8]; float f8; };

void Power_EffectMirrorImage_v5(struct A *a, struct B *b)
{
    b->f8 = a->f10;
}
