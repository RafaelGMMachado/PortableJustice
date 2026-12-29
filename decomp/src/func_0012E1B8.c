#include "../include/function_names.h"
struct A { char pad[0xc]; float fc; float f10; };
struct B { char pad[8]; float f8; };

void EffectAffectDamage_v5(struct A *a, struct B *b)
{
    b->f8 *= a->f10;
}
