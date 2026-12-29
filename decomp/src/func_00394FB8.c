#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
long Creature_v7(char *o)
{
    return *(long *)(o + 0x1D0);
}
