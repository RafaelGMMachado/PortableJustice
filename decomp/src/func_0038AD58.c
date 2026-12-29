#include "../include/function_names.h"
struct Obj { char pad[0x370]; int v; };

int Skill_v8(struct Obj *o, int b)
{
    if (!b)
        return o->v != 0;
    return 1;
}
