#include "../include/function_names.h"
struct Obj { int a0; int a4; char *vt; char xc[4]; };
extern char D_003B2EA0[];
extern void Effect_construct(struct Obj *, char *);
extern void DArray_EffectProjectileRemnant_Remnant_construct(void *, int);

struct Obj *EffectProjectileRemnant_construct(struct Obj *self, char *actor)
{
    Effect_construct(self, actor);
    self->vt = D_003B2EA0;
    DArray_EffectProjectileRemnant_Remnant_construct(self->xc, 1);
    return self;
}
