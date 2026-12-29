/* Hypothesis: getter. */
#include "../include/function_names.h"
struct O { char p[8]; int f8; };

int NoScriptAction_v8(struct O *o)
{
    return o->f8;
}
