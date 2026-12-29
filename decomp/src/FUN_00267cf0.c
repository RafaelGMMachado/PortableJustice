#include "../include/function_names.h"
extern char D_003BC3F8[];
extern void StandardActivityMetrics_destroy(char *, int);
extern void StandardBehaviorThread_destroy(char *, int);
extern void StandardBehaviorThread_destroy(char *, int);
extern void StandardAnimation_destroy(char *, int);
extern void StandardAction_destroy(char *, int);
extern void FUN_0017c7e8(char *);

void ImmobileBehavior_destroy(char *self, int flags)
{
    *(char **)self = D_003BC3F8;
    StandardActivityMetrics_destroy(self + 0x218, 2);
    StandardBehaviorThread_destroy(self + 0x1B8, 2);
    StandardBehaviorThread_destroy(self + 0x158, 2);
    StandardAnimation_destroy(self + 0x3C, 2);
    StandardAction_destroy(self + 4, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
