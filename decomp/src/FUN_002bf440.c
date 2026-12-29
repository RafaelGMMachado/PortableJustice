#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
extern long FUN_0017d9b0(int, int);
struct S { char pad0[8]; long a; int b; };
void StandardModel_v3(struct S *o, int p) { o->b = p; if (p) o->a = FUN_0017d9b0(p, 0); else o->a = 0; }
