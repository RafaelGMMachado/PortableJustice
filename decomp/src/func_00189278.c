#include "../include/function_names.h"
struct Obj { char pad[0x47]; unsigned char f47; unsigned char f48; };

int GameObject_v13(struct Obj *o)
{
    return o->f48;
}
