#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
extern long actor_get_flags(int);
extern int D_006C2E84[];
int FUN_002f3338(void) { return (actor_get_flags(D_006C2E84[0]) & 0x800000) == 0; }
