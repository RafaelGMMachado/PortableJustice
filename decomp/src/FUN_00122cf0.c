#include "../include/function_names.h"
struct VEntry { short delta; short index; void (*fn)(void *, int); };
struct Obj { char pad[8]; struct VEntry *vt; char pad2[8]; int count; int limit; };

int EffectSwoosh_v2(struct Obj *self)
{
    if (++self->count > self->limit) {
        if (self)
            self->vt[21].fn((char *)self + self->vt[21].delta, 3);
    }
    return 1;
}
