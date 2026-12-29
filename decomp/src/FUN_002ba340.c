#include "../include/function_names.h"
extern void list_free_all(void *);
extern void FUN_0017c7e8(void *);
extern char D_003C3448[];

void StandardTarget_destroy(char *self, int flags)
{
    *(char **)self = D_003C3448;
    list_free_all(self + 4);
    if (flags & 1)
        FUN_0017c7e8(self);
}
