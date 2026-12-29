/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B3E88[];
extern void EffectRegenerate_destroy(void *, int);
extern void FUN_0017b3b0(void *);

void EffectPlayerRegenerate_destroy(char *self, int flags)
{
    *(char **)(self + 8) = D_003B3E88;
    EffectRegenerate_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
