#include "../include/function_names.h"
typedef int s64 __attribute__((mode(DI)));
struct Obj { void *vt; s64 x; };
extern char D_003B7548[];
extern void IHashKey_construct(struct Obj *);

struct Obj *LongHashKey_construct(struct Obj *self)
{
    IHashKey_construct(self);
    self->vt = D_003B7548;
    self->x = 0;
    return self;
}
