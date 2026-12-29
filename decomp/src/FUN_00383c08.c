/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B48B0[];
extern void Effect_destroy(void *, int);
extern void FUN_0017b3b0(void *);

void EffectSimpleShockwave_destroy(char *self, int flags)
{
    *(char **)(self + 8) = D_003B48B0;
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
