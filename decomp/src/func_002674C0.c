/* Hypothesis: or flags. */
#include "../include/function_names.h"
struct O { char p[0x160]; int f160; };

void CritterBehavior_v5(struct O *o, int f)
{
    o->f160 |= f;
}
