#include "../include/function_names.h"
#include "../include/common.h"
struct Q { char pad[0x58]; s64 flags; };
extern struct Q *D_006CA758[];
extern struct Q *handle_target();
extern void list_free_all(void *);
extern void FUN_00181d58(void *);

void FUN_002a0d08(int idx, int arg)
{
    struct Q *q;
    s64 f;
    if (D_006CA758[idx] == 0)
        q = 0;
    else
        q = handle_target(&D_006CA758[idx]);
    f = q->flags;
    f = f & ~1;
    f = f & ~4;
    q->flags = f;
    if (arg)
        list_free_all((char *)q + 0x68);
    FUN_00181d58(q);
}
