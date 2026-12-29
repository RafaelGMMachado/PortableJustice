/* Hypothesis: FUN_00381530(self, list, x, y, z) renders one frame of the object in two passes,
   then restores the value of the field at +0x39C. Vtable of this class sits at +0x3D0. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void (*f)(void *);
} VEnt;

typedef struct Self {
    char pad0[0x39C];
    s32 f39C;
    char pad3A0[0x30];
    VEnt *vt;       /* 0x3D0 */
} Self;

extern void FUN_0031a200(Self *);
extern void FlushCache(s32);
extern void FUN_00319fe8(Self *, f32, f32, f32);
extern void FUN_0031a2a0(Self *);
extern void FUN_0031a6b8(Self *);
extern void FUN_0031b3f0(Self *);
extern void FUN_001131c8(Self *, s32, f32);
extern void FUN_0031b750(Self *);
extern void FUN_0031b980(Self *, void *);
extern void FUN_0031a268(void);

static inline void vcall(Self *o, s32 n)
{
    o->vt[n].f((u8 *)o + o->vt[n].d);
}

void Cloth_Load_v4(Self *self, void *list, f32 x, f32 y, f32 z)
{
    s32 saved = self->f39C;
    f32 rate;

    FUN_0031a200(self);
    rate = 0.25f;
    FlushCache(0);
    FUN_00319fe8(self, x, y, z);
    vcall(self, 3);
    FUN_0031a2a0(self);
    vcall(self, 3);
    FUN_0031a6b8(self);
    vcall(self, 3);
    FUN_0031a2a0(self);
    vcall(self, 3);
    FUN_0031a6b8(self);
    FUN_0031b3f0(self);
    vcall(self, 3);
    FUN_001131c8(self, 1, rate);
    FUN_001131c8(self, 2, rate);
    FUN_0031b750(self);
    if (list != 0) {
        FUN_0031b980(self, list);
    }
    vcall(self, 1);
    FlushCache(0);
    self->f39C = saved;
    FUN_0031a268();
}
