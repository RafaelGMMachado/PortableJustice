#include "../include/function_names.h"
extern char D_003B8EC8[];
extern void list_free_all(char *);
extern void FUN_0017c7e8(char *);

void Power_GlowOscillator_destroy(char *self, int flags)
{
    *(char **)(self + 0x30) = D_003B8EC8;
    list_free_all(self);
    if (flags & 1)
        FUN_0017c7e8(self);
}
