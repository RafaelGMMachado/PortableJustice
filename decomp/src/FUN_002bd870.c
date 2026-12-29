#include "../include/function_names.h"
extern char D_003C3238[];
extern void StandardBehaviorThread_destroy(char *, int);
extern void StandardActivityMetrics_destroy(char *, int);
extern void StandardSteering_destroy(char *, int);
extern void StandardAction_destroy(char *, int);
extern void StandardAnimation_destroy(char *, int);
extern void FUN_0017c7e8(char *);

void StandardBehavior_destroy(char *self, int flags)
{
    *(char **)self = D_003C3238;
    StandardBehaviorThread_destroy(self + 0x274, 2);
    StandardBehaviorThread_destroy(self + 0x214, 2);
    StandardActivityMetrics_destroy(self + 0x1F0, 2);
    StandardSteering_destroy(self + 0x158, 2);
    StandardAction_destroy(self + 0x120, 2);
    StandardAnimation_destroy(self + 4, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
