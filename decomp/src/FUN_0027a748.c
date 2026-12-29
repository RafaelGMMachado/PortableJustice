/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003BE530[];
extern void ActionProp_destroy(void *, int);
extern void FUN_0017b3b0(void *);

void PowerUpProp_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003BE530;
    ActionProp_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
