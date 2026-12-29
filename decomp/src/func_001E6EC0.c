/* Hypothesis: float multiply-assign. */
#include "../include/function_names.h"
struct A { char p[0x34]; float f34; };
struct B { char p[8]; float f8; };

void Power_BuffSpeedBurst_v5(struct A *a, struct B *b)
{
    b->f8 = b->f8 * a->f34;
}
