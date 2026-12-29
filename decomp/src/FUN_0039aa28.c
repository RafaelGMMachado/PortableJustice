/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003C3E20[];
extern void Effect_destroy(void *, int);
extern void FUN_0017b3b0(void *);

void EffectFireResistance_destroy(char *self, int flags)
{
    *(char **)(self + 8) = D_003C3E20;
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
