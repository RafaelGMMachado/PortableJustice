#include "../include/function_names.h"
struct Obj { char pad[0x14]; float f14; };

void EffectRegenerate_v27(struct Obj *o, float v)
{
    o->f14 = v;
}
