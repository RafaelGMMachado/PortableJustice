#include "../include/function_names.h"
extern char D_003C31B8[];
extern void StandardSteering_destroy(char *, int);
extern void StandardAnimation_destroy(char *, int);
extern void FUN_0017c7e8(char *);
void SimpleBehavior_destroy(char *self, int flags)
{
    *(char **)self = D_003C31B8;
    StandardSteering_destroy(self + 0x124, 2);
    StandardAnimation_destroy(self + 8, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
