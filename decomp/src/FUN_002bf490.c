#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
struct S { char pad0[8]; long f; };
long StandardModel_v6(struct S *o) { return o->f; }
