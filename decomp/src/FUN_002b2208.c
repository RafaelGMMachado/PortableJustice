#include "../include/common.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    /* 0x00 */ void *vtbl;
    char pad004[0x94];
    /* 0x98 */ s32 f98;
    /* 0x9C */ s32 f9C;
    /* 0xA0 */ s32 fA0;
} Obj;

extern char D_003C0A88[];
extern char D_003E5A48[];

extern void FUN_002c0018(Obj *, s32, Vec3 *, s32);
extern void FUN_00181ce8(Obj *);
extern s64 FUN_00188fc8(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern void FUN_00176ec0(char *);

Obj *FUN_002b2208(Obj *self, s32 a1, s32 a2, Vec3 pos, s32 t0)
{
    FUN_002c0018(self, a1, &pos, t0);
    self->vtbl = D_003C0A88;
    self->fA0 = 0;
    self->f9C = -1;
    self->f98 = 1;
    FUN_00181ce8(self);
    FUN_00188fd0(self, FUN_00188fc8(self) | ((s64)0x8000 << 22 | 0x2000));
    FUN_00176ec0(D_003E5A48);
    return self;
}
