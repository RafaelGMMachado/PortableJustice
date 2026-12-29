#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; V3 *(*fn)(void *); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Self {
    char pad0[0x488];
    s32 f488;
    char pad48C[4];
    s32 f490;
    char pad494[0x10];
    Obj *f4A4;
    char pad4A8[0x18];
    V3 pos;          /* 0x4C0 */
    f32 f4CC;
    f32 f4D0;
} Self;

extern void FUN_002e5860(Self *self);
extern void FUN_002cac98(Self *self);
extern s32 FUN_002cae10(Self *self, const char *name);
extern Obj *FUN_002ca6c8(Self *self);
extern f32 world_ground_height(s32, V3 *, f32);
extern void FUN_002cc090(Self *self, f32 t);
extern char D_003E8110[];
extern s32 D_003F7368;

void FUN_002e34a8(Self *self) {
    V3 t;
    Obj *o;
    VEnt *e;

    FUN_002e5860(self);
    self->f490 = 0;
    self->f488 = 5;
    FUN_002cac98(self);
    FUN_002cae10(self, D_003E8110);
    o = FUN_002ca6c8(self);
    e = &o->vt[1];
    self->pos = *e->fn((char *)o + e->delta);
    t = self->pos;
    self->pos.z = world_ground_height(D_003F7368, &t, 12.0f);
    self->f4A4 = FUN_002ca6c8(self);
    self->f4CC = -1.0f;
    self->f4D0 = -1.0f;
    FUN_002cc090(self, 2.5f);
}
