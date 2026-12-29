#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Owner {
    VEntry *vt;
    char pad4[8];
    f32 fC;
    char pad10[8];
    f32 f18;
} Owner;

typedef struct Obj {
    Owner *owner;
    void *vt;
    s32 f8, fC, f10;
    f32 f14;
    f32 f18;
    s32 f1C;
    s32 f20;
    f32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    f32 f34;
} Obj;

extern char D_003C2068[];
extern void FUN_00183178(Owner *);

typedef V3 *(*GetPosFn)(void *);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))
#define GETPOS(o) (((GetPosFn)VENT(o, 8)->f)((char *)(o) + VENT(o, 8)->d))

Obj *PlasmaForceFieldEffect_construct(Obj *self, Owner *owner)
{
    self->owner = owner;
    self->vt = D_003C2068;
    self->f10 = 0;
    self->fC = 0;
    self->f8 = 0;
    self->f14 = GETPOS(owner)->z + self->owner->fC;
    self->f18 = GETPOS(self->owner)->z;
    self->f1C = 0;
    self->f20 = 1;
    self->f24 = self->owner->f18;
    self->f2C = 0;
    self->f28 = 1;
    self->f30 = 90;
    self->f34 = 1.0f;
    FUN_00183178(owner);
    return self;
}
