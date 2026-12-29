#include "../include/function_names.h"
extern void list_free_all(void *);
extern void FUN_0017c7e8(void *);
extern char D_003B7E18[];
void PlayerStateJumpAutoHit_destroy(char *self, int flags)
{
    *(char **)(self + 0xC) = D_003B7E18;
    list_free_all(self + 16);
    if (flags & 1)
        FUN_0017c7e8(self);
}
