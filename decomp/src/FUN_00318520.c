/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003C6C60[];
extern void ScriptActor_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void list_free_all(void *);

void boss_DDCloneFromCloner_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003C6C60;
    list_free_all(self + 0x494);
    ScriptActor_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
