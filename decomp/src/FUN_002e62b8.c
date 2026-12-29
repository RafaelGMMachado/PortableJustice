/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003C4A80[];
extern void ScriptActor_destroy(void *, int);
extern void FUN_0017b3b0(void *);
struct VEnt { short delta; short index; void (*fn)(); };

extern void list_free_all(void *);
void boss_GorillaGrodd_destroy(char *self, int flags)
{
    char *o;

    *(char **)(self + 0) = D_003C4A80;
    o = *(char **)(self + 0x6BC);
    if (o) {
        struct VEnt *vt = *(struct VEnt **)(o + 0x3D0);
        vt[2].fn(o + vt[2].delta, 3);
    *(int *)((char *)self + 0x6BC) = 0;
    }
    list_free_all((void *)((char *)self + 0x50C));
    list_free_all((void *)((char *)self + 0x508));
    list_free_all((void *)((char *)self + 0x504));
    ScriptActor_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
