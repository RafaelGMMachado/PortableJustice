/* g++ 2.95 virtual call: the vtable entry is { short delta; short index; fn }
   and the call adjusts `this` by delta.  The two identical branches are a
   permuter find: they give the game's register allocation ($v1/$v0). */
#include "../include/function_names.h"
struct VEnt { short delta; short index; int (*fn)(); };
struct Obj { char pad[8]; struct VEnt *vt; };

int EffectFunctionallyStunned_v6(void *arg, struct Obj *o)
{
    if (o->vt)
        return o->vt[18].fn((char *)o + o->vt[18].delta, arg);
    else
        return o->vt[18].fn((char *)o + o->vt[18].delta, arg);
}
