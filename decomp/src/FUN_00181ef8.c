#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
typedef unsigned long u64;
struct O { char pad[0x24]; int f24; char pad2[0x28]; u64 f50; };
extern int actor_get_flags(struct O *);
extern void FUN_00174ae0(int);

void FUN_00181ef8(struct O *o)
{
    if (!(actor_get_flags(o) & 0x100)) {
        if (o->f24)
            FUN_00174ae0(o->f24);
        o->f50 &= ~0xF0;
    }
}
