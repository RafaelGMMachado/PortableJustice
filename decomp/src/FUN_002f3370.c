#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
extern long actor_get_flags(int);
extern int D_006C2DCC[];
int FUN_002f3370(void) { return (actor_get_flags(D_006C2DCC[0]) & 0x800000) == 0; }
