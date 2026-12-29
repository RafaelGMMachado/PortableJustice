#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    /* 0x00 */ void *vtbl;
    char pad004[4];
    /* 0x08 */ f32 f08;
    /* 0x0C */ f32 f0C;
    /* 0x10 */ u8 f10;
    /* 0x11 */ u8 f11;
    char pad012[6];
    /* 0x18 */ f32 f18;
    /* 0x1C */ f32 f1C;
    char pad020[0x78];
    /* 0x98 */ s32 f98;
    /* 0x9C */ s32 f9C;
    /* 0xA0 */ s32 fA0;
} Obj;

extern char D_003C0ED8[];

extern void ModelEffectActor_construct(Obj *, s32, Vec3 *, s32);
extern void GameObject_v4(Obj *, s32);
extern void FUN_00181ce8(Obj *);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);

Obj *LaserTrap_construct(Obj *self, s32 a1, s16 a2, BYREF_PARAM(Vec3, pos), s32 t0)
{ BYREF_LOCAL(Vec3, pos)
    ModelEffectActor_construct(self, a1, &pos, t0);
    self->vtbl = D_003C0ED8;
    self->f98 = 1;
    self->fA0 = 0;
    self->f9C = -1;
    GameObject_v4(self, a2);
    FUN_00181ce8(self);
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8000 << 22 | 0x2000));
    self->f0C = 200.0f;
    self->f18 = 12.0f;
    self->f1C = 96.0f;
    self->f11 = 201;
    self->f10 = 72;
    self->f08 = 72.0f;
    return self;
}
