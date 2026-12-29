/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003C1A90[];
extern void Breakable_destroy(void *, int);
extern void FUN_0017b3b0(void *);

void BreakableBarrel_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003C1A90;
    Breakable_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
