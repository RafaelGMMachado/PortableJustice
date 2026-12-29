/* Two chained g++ 2.95 virtual calls. Reading the vtable pointer into a
   reused local before each call gives the game's register allocation,
   as in FUN_0011ef70. */
#include "../include/function_names.h"
struct VEntry { short delta; short index; void *(*fn)(void *, ...); };
struct Obj { struct VEntry *vt; };
extern struct Obj *handle_target(void *);

void Power_EffectFlashEvade_v1(char *self)
{
    struct VEntry *vt;
    struct Obj *o = handle_target(self + 4);

    vt = o->vt;
    {
        struct Obj *p = o->vt[39].fn((char *)o + vt[39].delta);

        vt = p->vt;
        p->vt[11].fn((char *)p + vt[11].delta, 0x64323232);
    }
}
