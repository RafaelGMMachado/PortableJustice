#include "../include/function_names.h"
struct Obj { char pad[0x34]; int x; };

int StandardAction_v8(struct Obj *o)
{
    return o->x;
}
