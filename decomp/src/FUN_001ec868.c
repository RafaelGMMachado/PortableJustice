/* Hypothesis: x = x * f(o) + x. */
#include "../include/function_names.h"
struct B { char p[8]; float f8; };
extern float FUN_001ec8a8(void *);

void Power_EffectShapeShift_v3(void *a, struct B *b)
{
    float t = b->f8;
    b->f8 = FUN_001ec8a8(a) * t + t;
}
