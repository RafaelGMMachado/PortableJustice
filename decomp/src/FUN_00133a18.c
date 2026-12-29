/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B35E8[];
extern void Effect_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_0018e298(int);

void EffectFlashIdle_destroy(char *self, int flags)
{
    *(char **)(self + 8) = D_003B35E8;
    FUN_0018e298(*(int *)(self + 0x10));
    FUN_0018e298(*(int *)(self + 0x18));
    FUN_0018e298(*(int *)(self + 0x14));
    FUN_0018e298(*(int *)(self + 0x1C));
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
