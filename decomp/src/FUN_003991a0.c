/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003C2B08[];
extern void list_free_all(void *);
extern void FUN_0017c7e8(void *);

void SpawnEffectInterface_destroy(char *self, int flags)
{
    *(char **)(self + 16) = D_003C2B08;
    list_free_all(self + 4);
    list_free_all(self);
    if (flags & 1)
        FUN_0017c7e8(self);
}
