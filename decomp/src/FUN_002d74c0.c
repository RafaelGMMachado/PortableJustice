#include "../include/function_names.h"
extern char D_003C4048[];
extern void Breakable_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_00108510(char *, int);

void boss_SparkPlug_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003C4048;
    FUN_00108510(self + 0x160, 2);
    Breakable_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
