#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VEntry {
    s16 delta;
    s16 index;
    void (*fn)(void *);
} VEntry;

typedef struct Obj {
    u8 pad0[0x3D0];
    VEntry *vtbl;       /* 0x3D0 */
} Obj;

extern void FUN_001132c8(Obj *, f32, f32, f32);
extern void FUN_001136e0(Obj *);
extern void FUN_00114020(Obj *);
extern void FUN_00114468(Obj *);
extern void FUN_00114cd8(Obj *);
extern void FUN_001131c8(Obj *, s32, f32);

static inline void vcall(Obj *self, s32 i) {
    VEntry *e = &self->vtbl[i];

    e->fn((u8 *)self + e->delta);
}

void ClothBase_v4(Obj *self, f32 dt, f32 last, f32 blend) {
    f32 k;

    FUN_001132c8(self, dt, last, blend);
    k = 0.25f;
    vcall(self, 3);
    FUN_001136e0(self);
    vcall(self, 3);
    FUN_00114020(self);
    FUN_00114468(self);
    vcall(self, 3);
    FUN_001136e0(self);
    vcall(self, 3);
    FUN_00114020(self);
    vcall(self, 3);
    FUN_001131c8(self, 1, k);
    FUN_001131c8(self, 2, k);
    FUN_00114cd8(self);
    vcall(self, 1);
}
