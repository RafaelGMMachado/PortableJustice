#include "../include/common.h"
struct Q { char pad[0x58]; s64 flags; };
extern struct Q *D_006CA758[];
extern struct Q *FUN_0025a298();
extern void FUN_00174b78(void *);
extern void FUN_00181d58(void *);

void FUN_002a0d08(int idx, int arg)
{
    struct Q *q;
    s64 f;
    if (D_006CA758[idx] == 0)
        q = 0;
    else
        q = FUN_0025a298(&D_006CA758[idx]);
    f = q->flags;
    f = f & ~1;
    f = f & ~4;
    q->flags = f;
    if (arg)
        FUN_00174b78((char *)q + 0x68);
    FUN_00181d58(q);
}
