#include "../include/function_names.h"
struct Obj { char pad[0x44]; unsigned short f44; };

int GameObject_v19(struct Obj *o)
{
    return o->f44;
}
