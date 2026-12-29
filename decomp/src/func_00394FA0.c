/* Hypothesis: short setter. */
#include "../include/function_names.h"
struct O { char p[0xA4]; short h; };

void Creature_v4(struct O *o, int v)
{
    o->h = v;
}
