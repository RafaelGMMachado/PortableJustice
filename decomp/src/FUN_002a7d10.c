/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003C20E0[];
extern void GameObject_destroy(void *, int);
extern void FUN_0017b3b0(void *);
struct VEnt { short delta; short index; void (*fn)(); };

void PlanerForceField_destroy(char *self, int flags)
{
    char *o;

    *(char **)(self + 0) = D_003C20E0;
    o = *(char **)(self + 0x58);
    if (o) {
        struct VEnt *vt = *(struct VEnt **)(o + 0x4);
        vt[1].fn(o + vt[1].delta, 3);
    }
    *(int *)((char *)self + 0x58) = 0;
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
