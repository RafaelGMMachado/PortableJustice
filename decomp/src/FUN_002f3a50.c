#include "../include/common.h"

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Target {
    VEntry *vt;
} Target;

typedef struct Obj {
    VEntry *vt;
    char pad4[0x488];
    s32 state;
    char pad490[0xC];
    f32 f49C;
    char pad4A0[0x24];
    s32 f4C4;
} Obj;

extern void FUN_002cc2f0(Obj *);
extern void FUN_002f42a0(Obj *);
extern void FUN_002f3b00(Obj *);
extern void FUN_002f42d8(Obj *);

typedef Target *(*GetTargetFn)(void *);
typedef f32 (*GetValueFn)(void *);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

void FUN_002f3a50(Obj *self)
{
    Target *t;

    FUN_002cc2f0(self);
    switch (self->state) {
    case 1:
        FUN_002f42a0(self);
        break;
    case 0:
        FUN_002f3b00(self);
        break;
    }
    t = ((GetTargetFn)VENT(self, 0x148)->f)((char *)self + VENT(self, 0x148)->d);
    if (((GetValueFn)VENT(t, 0x58)->f)((char *)t + VENT(t, 0x58)->d) <= self->f49C) {
        self->f4C4 = 0;
        FUN_002f42d8(self);
    }
}
