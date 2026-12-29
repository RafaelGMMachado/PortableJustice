#include "../include/function_names.h"
struct Obj { int a, b, c; };

void PlayerState_v4(struct Obj *o, int v)
{
    o->a = v;
    o->b = 0;
    o->c = 0;
}
