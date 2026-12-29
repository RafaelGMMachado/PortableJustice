/* g++ 2.95 constructor: base constructor, own vtable at +0x10 and a cleared word. */
#include "../include/function_names.h"
struct Obj { char pad[0x10]; void *vt; int x14; };
extern char D_003BF4E8[];
extern void ProjectileEffect_construct(struct Obj *, int, int);

struct Obj *AcidVomitEffect_construct(struct Obj *self, int a1, int a2)
{
    ProjectileEffect_construct(self, a1, a2);
    self->vt = D_003BF4E8;
    self->x14 = 0;
    return self;
}
