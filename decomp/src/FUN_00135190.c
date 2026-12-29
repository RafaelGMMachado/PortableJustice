/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B33C0[];
extern void Effect_destroy(void *, int);
extern void FUN_0017b3b0(void *);
struct VEnt { short delta; short index; void (*fn)(); };

void EffectGlanternLift_destroy(char *self, int flags)
{
    char *o;

    *(char **)(self + 8) = D_003B33C0;
    o = *(char **)(self + 0x10);
    if (o) {
        struct VEnt *vt = *(struct VEnt **)(o + 0x30);
        vt[1].fn(o + vt[1].delta, 3);
    }
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
