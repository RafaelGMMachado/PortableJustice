#include "../include/function_names.h"
struct Obj { void *vt; int x; };
extern char D_003B74E8[];
extern void IHashKey_construct(struct Obj *);

struct Obj *UnicodeHashKey_construct(struct Obj *self)
{
    IHashKey_construct(self);
    self->vt = D_003B74E8;
    self->x = 0;
    return self;
}
