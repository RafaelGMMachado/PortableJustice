/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B30E0[];
extern void Effect_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void list_free_all(void *);

void EffectE7L1RecycleOneshot_destroy(char *self, int flags)
{
    *(char **)(self + 8) = D_003B30E0;
    list_free_all(self + 0xC);
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
