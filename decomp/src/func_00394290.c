#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
struct O { char p[0x10]; long v; };

void StandardCreature_v6(struct O *o, long v)
{
    o->v = v;
}
