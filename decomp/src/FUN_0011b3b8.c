/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B5720[];
extern void list_free_all(void *);
extern void FUN_0017b3b0(void *);

void Effect_destroy(char *self, int flags)
{
    *(char **)(self + 8) = D_003B5720;
    list_free_all(self + 4);
    list_free_all(self);
    if (flags & 1)
        FUN_0017b3b0(self);
}
