#include "../include/function_names.h"
struct Obj { char pad[0x18]; short h18; };

void EffectRegenerate_v3(struct Obj *o)
{
    o->h18 = 0;
}
