#include "../include/function_names.h"
extern char D_003C35B0[];
extern void FUN_00394da8(char *, int);
extern void FUN_0017c7e8(char *);

void StandardAnimation_destroy(char *self, int flags)
{
    *(char **)self = D_003C35B0;
    FUN_00394da8(self + 4, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
