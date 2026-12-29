/* Deleting destructor that first destroys an owned object through its vtable. */
#include "../include/function_names.h"
struct VEntry { short delta; short index; void (*fn)(void *, int); };
struct Child { char pad[0x10]; struct VEntry *vt; };
struct Obj { char pad[8]; char *vt; struct Child *child; };
extern char D_003B4518[];
extern void Effect_destroy(void *, int);
extern void FUN_0017b3b0(void *);

void EffectSteadyParticleStream_destroy(struct Obj *self, int flags)
{
    struct Child *c;
    self->vt = D_003B4518;
    c = self->child;
    if (c) {
        c->vt[1].fn((char *)c + c->vt[1].delta, 3);
        self->child = 0;
    }
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
