/* Hypothesis: counts ticks and deletes the object past the limit
   (vcall-dup-branch). */
#include "../include/function_names.h"
struct VEnt { short delta; short index; void (*fn)(); };
struct Obj { char pad[8]; struct VEnt *vt; int flags; int pad2; int limit; int count; };

int EffectProjectileSwoosh_v2(struct Obj *self)
{
    if (self->flags & 1) {
        int limit = self->limit;
        if (limit < 0)
            return 1;
        if (!(limit < ++self->count))
            goto keep;
    }
    if (self) {
        if (self->vt) { self->vt[21].fn((char *)self + self->vt[21].delta, 3); return 0; }
        else { self->vt[21].fn((char *)self + self->vt[21].delta, 3); return 0; }
    }
    return 0;
keep:
    return 1;
}
