#include "../include/function_names.h"
extern char D_003B60F0[];
extern void IHashKey_construct(void *);
struct S { char *vt; int a, b, c, d; };

struct S *CellHashKey_construct(struct S *self)
{
    IHashKey_construct(self);
    self->vt = D_003B60F0;
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->d = 0;
    return self;
}
