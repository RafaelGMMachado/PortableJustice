/* Hypothesis: no bits of 0x38. */
#include "../include/function_names.h"
struct O { char p[8]; int f8; };

int NoScriptAction_v11(struct O *o)
{
    return (o->f8 & 0x38) == 0;
}
