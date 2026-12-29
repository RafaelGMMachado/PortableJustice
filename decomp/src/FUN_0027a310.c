/* Encerra a ação atual quando o estado permite e avisa o objeto ligado com um
   vetor nulo. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *(*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

extern void StandardSlave_v5(void *, void *, s32);
extern void FUN_00181ef8(Obj *);

void BasicPickupActor_v26(Obj *self)
{
    VEnt *e = &self->vt[38];
    Obj *o = (Obj *)e->fn((char *)self + e->delta);
    VEnt *f = &o->vt[9];

    if (f->fn((char *)o + f->delta) != 0) {
        StandardSlave_v5((char *)self + 0x88, self, 0);
        FUN_00181ef8(self);
    }
    {
        VEnt *g = &self->vt[35];
        Obj *t = (Obj *)g->fn((char *)self + g->delta);
        VEnt *h = &t->vt[6];
        char *that = (char *)t + h->delta;
        V3 v;

        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        h->fn(that, self, &v);
    }
}
