#include "../include/function_names.h"
struct O { void *vt; };
extern char D_003B7068[];
extern void IScript_construct(struct O *);

struct O *ScriptDummy_construct(struct O *o)
{
    IScript_construct(o);
    o->vt = D_003B7068;
    return o;
}
