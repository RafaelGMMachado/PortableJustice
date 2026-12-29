/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003C23C0[];
extern void SimpleAnimatedObject_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void list_free_all(void *);

void TeleportingColumn_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003C23C0;
    list_free_all((void *)((char *)self + 0x188));
    list_free_all((void *)((char *)self + 0x184));
    list_free_all(self + 0x180);
    SimpleAnimatedObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
