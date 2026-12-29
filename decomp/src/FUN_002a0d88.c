#include "../include/function_names.h"
#include "../include/common.h"
struct Q { char pad[0x58]; s64 flags; short x5c; };
extern struct Q *D_006CA758[];
extern struct Q *handle_target();

void FUN_002a0d88(int idx, int clear)
{
    struct Q *q;
    if (D_006CA758[idx] == 0)
        q = 0;
    else
        q = handle_target(&D_006CA758[idx]);
    q->flags = q->flags | 1;
    if (clear)
        *(short *)((char *)q + 0x5C) = 0;
}
