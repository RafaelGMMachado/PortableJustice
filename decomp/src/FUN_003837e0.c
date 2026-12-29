#include "../include/function_names.h"
struct O { char p[8]; char *f8; };
extern char D_003B57F0[];
extern void ScriptFunction_destroy(struct O *, int);

void ActionFunction_destroy(struct O *o, int flags)
{
    o->f8 = D_003B57F0;
    ScriptFunction_destroy(o, flags);
}
