#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
struct O { char p[0x78]; float a; char q[0x28]; short b; char r[0x128]; long c; };

void Creature_v1(struct O *o)
{
    o->a = 1.0f;
    o->b = 0;
    o->c = 0;
}
