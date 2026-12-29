#include "../include/function_names.h"
extern char D_003C2538[];
extern void FUN_00108510(char *, int);
extern void list_free_all(char *);
extern void Breakable_destroy(char *, int);
extern void FUN_0017b3b0(char *);

void SimpleAnimatedObject_destroy(char *self, int flags)
{
    *(char **)self = D_003C2538;
    FUN_00108510(self + 0x13C, 2);
    list_free_all(self + 0x118);
    Breakable_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
