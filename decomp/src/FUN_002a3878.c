#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
extern long actor_get_flags(int);
int JLH_Collectible_v25(void *ctx, int x) { if (actor_get_flags(x) & 0x100000) return 0; return 1; }
