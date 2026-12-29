#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
struct O { char p[0x10]; long v; };

long StandardCreature_v7(struct O *o)
{
    return o->v;
}
