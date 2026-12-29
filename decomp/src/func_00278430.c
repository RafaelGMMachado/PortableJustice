/* Clears three words and returns the object. */
#include "../include/function_names.h"
struct Obj { int a, b, c; };

struct Obj *DummyExternalForce_v5(struct Obj *o)
{
    o->a = 0;
    o->b = 0;
    o->c = 0;
    return o;
}
