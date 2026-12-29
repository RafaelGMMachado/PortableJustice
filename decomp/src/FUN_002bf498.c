#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
struct S { char pad0[8]; long a; char pad1[8]; int b; };
void StandardModel_v7(struct S *o, long v) { o->a = v; o->b = 0; }
