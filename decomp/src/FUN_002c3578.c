/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003C3AC0[];
extern void ScriptActor_destroy(void *, int);
extern void FUN_0017b3b0(void *);
struct VEnt { short delta; short index; void (*fn)(); };

void MMPrison_destroy(char *self, int flags)
{
    char *o;

    *(char **)(self + 0) = D_003C3AC0;
    o = *(char **)(self + 0x488);
    if (o) {
        struct VEnt *vt = *(struct VEnt **)(o + 0x3D0);
        vt[2].fn(o + vt[2].delta, 3);
    *(int *)((char *)self + 0x488) = 0;
    }
    ScriptActor_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
