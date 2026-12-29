#include "../include/function_names.h"
extern char D_003C20B8[];
extern void FUN_0017c7e8(void *);
struct O { char pad[4]; void *p; };
void PlasmaForceFieldEffect_v1(struct O *o, int f)
{
    o->p = D_003C20B8;
    if (f & 1) FUN_0017c7e8(o);
}
