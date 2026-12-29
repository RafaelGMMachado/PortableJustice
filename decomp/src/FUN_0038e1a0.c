#include "../include/function_names.h"
struct O { char pad[0xc]; void *vt; };
extern char D_003B80C0[];
extern void FUN_0017c7e8(struct O *);

void PlayerBotStateKnockBack_v6(struct O *self, int flags)
{
    self->vt = D_003B80C0;
    if (flags & 1)
        FUN_0017c7e8(self);
}
