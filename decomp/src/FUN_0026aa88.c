#include "../include/function_names.h"
extern char D_003BCC58[];
extern void ActionProp_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_001730e0(char *, int);

void BoostProp_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003BCC58;
    FUN_001730e0(self + 0xB4, 2);
    ActionProp_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
