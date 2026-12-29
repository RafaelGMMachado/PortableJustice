#include "../include/function_names.h"
extern char D_003BC670[];
extern void StandardBehaviorThread_destroy(char *, int);
extern void NoScriptAction_destroy(char *, int);
extern void StandardAnimation_destroy(char *, int);
extern void CritterSteering_destroy(char *, int);
extern void StandardActivityMetrics_destroy(char *, int);
extern void FUN_0017c7e8(char *);

void CritterBehavior_destroy(char *self, int flags)
{
    *(char **)self = D_003BC670;
    StandardBehaviorThread_destroy((void *)((char *)self + 0x168), 2);
    StandardActivityMetrics_destroy(self + 0x140, 2);
    CritterSteering_destroy(self + 0x130, 2);
    StandardAnimation_destroy(self + 0x14, 2);
    NoScriptAction_destroy(self + 4, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
