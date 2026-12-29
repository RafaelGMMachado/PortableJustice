#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
void Creature_v6(char *o, long v)
{
    *(long *)(o + 0x1D0) = v;
}
