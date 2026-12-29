/* Sets a word field to 1. */
#include "../include/function_names.h"
struct Obj { char pad[0x14]; int x14; };

void HomingBatarangEffect_v5(struct Obj *o)
{
    o->x14 = 1;
}
