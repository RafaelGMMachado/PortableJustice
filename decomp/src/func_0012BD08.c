#include "../include/function_names.h"
struct A { char pad[0xc]; float fc; float f10; };
struct B { char pad[8]; float f8; char pad2[4]; int x10; };

void EffectTakeExtraFireDamage_v3(struct A *a, struct B *b)
{
    if (b->x10 & 0x10)
        b->f8 *= a->fc;
}
