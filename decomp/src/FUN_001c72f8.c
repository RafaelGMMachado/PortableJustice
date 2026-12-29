#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
struct O { char pad[0x3F8]; int x; };
extern long actor_get_flags(void *);

int Player_v25(struct O *o, void *p)
{
    int ret;

    if (o->x) {
        long v = actor_get_flags(p);
        int r = 1;

        if (v & ((long)0x8000 << 26))
            r = 0;
        ret = r;
    } else {
        ret = 0;
    }
    return ret;
}
