#include "../include/function_names.h"
struct Obj { char pad[0x47]; unsigned char f47; unsigned char f48; };

void GameObject_v14(struct Obj *o, int v)
{
    o->f48 = v;
}
