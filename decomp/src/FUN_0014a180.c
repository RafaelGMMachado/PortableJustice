#include "../include/function_names.h"
extern char D_003B5808[];
extern void heap_free(int);
extern void list_free_all(void *);
extern void FUN_001730e0(void *, int);
extern void GameObject_destroy(void *, int);
extern void FUN_0017b3b0(void *);

void StaticFire_destroy(char *self, int flags)
{
    *(char **)self = D_003B5808;
    if (self[0x7B])
        heap_free(*(int *)(self + 0x4B0));
    list_free_all(self + 0x4B4);
    FUN_001730e0(self + 0x8C, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
