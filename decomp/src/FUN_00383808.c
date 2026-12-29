#include "../include/function_names.h"
struct O { char p[8]; char *f8; };
extern char D_003B57D8[];
extern void ScriptFunction_destroy(struct O *, int);

void BehaviorFunction_destroy(struct O *o, int flags)
{
    o->f8 = D_003B57D8;
    ScriptFunction_destroy(o, flags);
}
