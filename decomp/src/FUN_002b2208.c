#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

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

extern void ModelEffectActor_construct(Obj *, s32, Vec3 *, s32);
extern void FUN_00181ce8(Obj *);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern void lump_get(char *);

Obj *CaveFireTrap_construct(Obj *self, s32 a1, s32 a2, BYREF_PARAM(Vec3, pos), s32 t0)
{ BYREF_LOCAL(Vec3, pos)
    ModelEffectActor_construct(self, a1, &pos, t0);
    self->vtbl = D_003C0A88;
    self->fA0 = 0;
    self->f9C = -1;
    self->f98 = 1;
    FUN_00181ce8(self);
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8000 << 22 | 0x2000));
    lump_get(D_003E5A48);
    return self;
}
