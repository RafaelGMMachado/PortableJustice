/* Hypothesis: float subtract-assign. */
#include "../include/function_names.h"
struct A { char p[0x190]; float f190; };
struct B { char p[8]; float f8; };

void Power_EffectGLDome_v3(struct A *a, struct B *b)
{
    a->f190 = a->f190 - b->f8;
}
