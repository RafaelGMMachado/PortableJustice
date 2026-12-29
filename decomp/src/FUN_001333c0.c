/* g++ 2.95 virtual call on the object at +0x830 of FUN_0025a298(this + 4).
   The vtable entry is { short delta; short index; fn } and the call adjusts
   `this` by delta.  The two identical branches give the game's register
   allocation ($v1/$v0), as in FUN_00139980. */
#include "../include/function_names.h"
struct VEnt { short delta; short index; int (*fn)(); };
struct Obj { char pad[0x30]; struct VEnt *vt; };
struct Mgr { char pad[0x830]; struct Obj *o; };
extern struct Mgr *handle_target(void *);

int EffectGlanternFly_v1(char *self)
{
    struct Obj *o = handle_target(self + 4)->o;
    if (o->vt)
        return o->vt[2].fn((char *)o + o->vt[2].delta);
    else
        return o->vt[2].fn((char *)o + o->vt[2].delta);
}
