#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Obj {
    VEntry *vt;
} Obj;

typedef struct Self {
    char pad0[0x18];
    s32 hit;
} Self;

typedef s32 (*QueryFn)(void *, void *);

extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);

void HomingBatarangEffect_v6(Self *self, Obj *o, void *tgt, f32 *outAmt, s32 *outX) {
    if (((QueryFn)((VEntry *)((char *)o->vt + 0x158))->f)((char *)o + ((VEntry *)((char *)o->vt + 0x158))->d, tgt) != 0)
        self->hit = 1;
    FUN_00163408(5.0f, 10.0f, tgt, o, 0, 0, outAmt, outX, 0);
}
