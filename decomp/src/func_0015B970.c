/* Field setter. */
#include "../include/function_names.h"
struct Obj { char pad[0x70]; int f; };

void GadsManagerImpl_v4(struct Obj *o, int v)
{
    o->f = v;
}
