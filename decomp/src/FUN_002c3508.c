#include "../include/common.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    /* 0x000 */ void *vtbl;
    char pad004[0x484];
    /* 0x488 */ s32 f488;
} Obj;

extern char D_003C3AC0[];

extern void FUN_002c0190(Obj *, s32, Vec3 *, s32);
extern void FUN_00181ce8(Obj *);
extern s32 FUN_002c35f8(Obj *);

Obj *FUN_002c3508(Obj *self, s32 a1, Vec3 pos, s16 a3)
{
    FUN_002c0190(self, a1, &pos, a3);
    self->vtbl = D_003C3AC0;
    FUN_00181ce8(self);
    self->f488 = FUN_002c35f8(self);
    return self;
}
