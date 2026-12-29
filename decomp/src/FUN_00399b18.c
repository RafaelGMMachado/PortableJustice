/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003C01B8[];
extern void GameObject_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void list_free_all(void *);

void GLDome_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003C01B8;
    list_free_all(self + 0x58);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
