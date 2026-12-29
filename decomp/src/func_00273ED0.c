/* Hypothesis: address of member. */
#include "../include/function_names.h"
struct O { int p; char *f4; };

char *CreatureAnimation_v11(struct O *o)
{
    return o->f4 + 0xA8;
}
