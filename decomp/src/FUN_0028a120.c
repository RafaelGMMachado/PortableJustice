/* g++ 2.95 constructor: base constructor, own vtable at +0x10, returns `this`. */
#include "../include/function_names.h"
struct Obj { char pad[0x10]; void *vt; };
extern char D_003BF1E8[];
extern void ProjectileEffect_construct(struct Obj *, int, int);

struct Obj *SpaceLaserTurretParticleEffect_construct(struct Obj *self, int a1, int a2)
{
    ProjectileEffect_construct(self, a1, a2);
    self->vt = D_003BF1E8;
    return self;
}
