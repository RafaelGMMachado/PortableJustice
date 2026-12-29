#include "../include/function_names.h"
struct Obj { char pad[0x14]; int f14; };

void StandardModel_v5(struct Obj *o, int v)
{
    o->f14 = v;
}
