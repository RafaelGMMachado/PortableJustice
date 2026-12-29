#include "../include/function_names.h"
typedef short s16; typedef int s32; typedef float f32;
typedef int s64 __attribute__((mode(DI)));

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Obj {
    VEntry *vt;
} Obj;

extern void Breakable_v30(Obj *, void *);
extern s64 actor_get_flags(Obj *);
extern void FUN_002a3070(Obj *, s32);
extern void FUN_00182110(Obj *);

typedef Obj *(*GetTargetFn)(void *);
typedef f32 (*GetValueFn)(void *);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

void SatteliteDish_v30(Obj *self, void *hit)
{
    Obj *t;

    Breakable_v30(self, hit);
    if (!(actor_get_flags(self) & 0x800000)) {
        t = ((GetTargetFn)VENT(self, 0x148)->f)((char *)self + VENT(self, 0x148)->d);
        if (!(((GetValueFn)VENT(t, 0x58)->f)((char *)t + VENT(t, 0x58)->d) <= 0.0f))
            return;
    }
    FUN_002a3070(self, 1);
    FUN_00182110(self);
}
