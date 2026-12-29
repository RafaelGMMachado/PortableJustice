#include "../include/function_names.h"
typedef short s16; typedef int s32; typedef float f32;

typedef struct VEntry { s16 d; s16 pad; void *f; } VEntry;
typedef struct Target { VEntry *vt; } Target;
typedef struct Obj {
    VEntry *vt;
    char pad4[0x2D0];
    s32 busy;
} Obj;
typedef struct V3 { f32 x, y, z; } V3;

extern void Breakable_v30(Obj *, V3 *);
extern void FUN_00182110(Obj *);

typedef Target *(*GetTargetFn)(void *);
typedef f32 (*GetValueFn)(void *);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

void boss_Generator_v30(Obj *self, V3 *move)
{
    Target *t;

    if (self->busy || move->z == 0.0f)
        return;
    Breakable_v30(self, move);
    t = ((GetTargetFn)VENT(self, 0x148)->f)((char *)self + VENT(self, 0x148)->d);
    if (((GetValueFn)VENT(t, 0x58)->f)((char *)t + VENT(t, 0x58)->d) <= 0.0f)
        FUN_00182110(self);
}
