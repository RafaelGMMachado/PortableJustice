#include "../include/function_names.h"
extern char D_003C1D80[];
extern void Breakable_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void StandardModel_destroy(char *, int);

void BreakableAlarm_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003C1D80;
    StandardModel_destroy(self + 0x120, 2);
    Breakable_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
