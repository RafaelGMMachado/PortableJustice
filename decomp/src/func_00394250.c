#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
struct O { char p[4]; float a; short b; char q[6]; long c; int d; int e; };

void StandardCreature_v1(struct O *o)
{
    o->a = 8.0f;
    o->b = 0;
    o->c = 0;
    o->d = 0;
    o->e = 0;
}
