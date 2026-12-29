/* g++ 2.95 constructor: base constructor, a float and the own vtable at +0x10. */
#include "../include/function_names.h"
struct Obj { char pad[0xC]; float f; void *vt; };
extern char D_003BF6E8[];
extern void ProjectileEffect_construct(struct Obj *, int, int);

struct Obj *WallGunProjectileEffect_construct(struct Obj *self, int a1, int a2)
{
    ProjectileEffect_construct(self, a1, a2);
    self->vt = D_003BF6E8;
    self->f = 0.25f;
    return self;
}
