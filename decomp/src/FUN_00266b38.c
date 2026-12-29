/* Construtor: vtable e subobjetos, com o vetor inicial obtido do dono. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *(*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Self {
    void *vt;
    char m4[0x14 - 4];
    char m14[0x130 - 0x14];
    char m130[0x140 - 0x130];
    char m140[0x160 - 0x140];
    s32 f160;
    s32 f164;
    char m168[4];
} Self;

extern char D_003BC670[];
extern void IBehavior_construct_003941d8(Self *);
extern void NoScriptAction_construct(void *, void *);
extern void StandardAnimation_construct(void *);
extern void CritterSteering_construct(void *);
extern void *StandardActivityMetrics_construct(void *, void *);
extern void *StandardBehaviorThread_construct(void *);

Self *CritterBehavior_construct(Self *self, Obj *owner)
{
    void *body = self->m14;
    void *pos = self->m140;
    VEnt *e;

    IBehavior_construct_003941d8(self);
    self->vt = D_003BC670;
    NoScriptAction_construct(self->m4, body);
    StandardAnimation_construct(body);
    CritterSteering_construct(self->m130);
    e = &owner->vt[1];
    StandardActivityMetrics_construct(pos, e->fn((char *)owner + e->delta));
    self->f160 = 0;
    self->f164 = -1;
    StandardBehaviorThread_construct(self->m168);
    return self;
}
