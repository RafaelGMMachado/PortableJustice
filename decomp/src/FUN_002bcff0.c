#include "../include/function_names.h"
struct VEnt { short delta; short index; int (*fn)(); };
struct Sub { struct VEnt *vt; };
struct Obj { char pad[4]; struct Sub *sub; };

int AnimationOnlyAction_v13(struct Obj *self, void *a1, unsigned int a2) { struct Sub *s = self->sub; return s->vt[3].fn(((char *)s) + s->vt[3].delta, 0, a1, a2 & 0xFFFF); }
