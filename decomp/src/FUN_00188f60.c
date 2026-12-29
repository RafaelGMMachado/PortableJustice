#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
typedef unsigned long u64;
struct S { int a, b, c; };
struct O { char pad[0x44]; unsigned short f44; char pad2[0xA]; u64 f50; };
extern void FUN_00196008(struct O *);
extern void FUN_00195fe8(struct O *);

void GameObject_v20(struct O *o, unsigned short v)
{
    if (!(o->f50 & 0x200))
        FUN_00196008(o);
    o->f44 = v;
    if ((o->f50 & 0x18200) == 0x10000)
        FUN_00195fe8(o);
}
