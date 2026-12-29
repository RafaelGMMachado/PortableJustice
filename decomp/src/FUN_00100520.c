/* Tests a 64-bit flag mask at +0x58 against the bits returned by the helper.
   An if/return pair becomes li 1 + movn; `!(x & m)` / `== 0` gives sltu. */
#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
struct Obj { char pad[0x58]; long f58; };
extern long actor_get_flags(int);

int Blocker_v25(struct Obj *o, int key)
{
    if (actor_get_flags(key) & o->f58)
        return 0;
    return 1;
}
