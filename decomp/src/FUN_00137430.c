/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B2DE8[];
extern void Effect_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_00137490(void *);

void EffectFootShuffle_destroy(char *self, int flags)
{
    *(char **)(self + 8) = D_003B2DE8;
    FUN_00137490(self);
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
