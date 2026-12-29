/* Construtor derivado (base FUN_002c0018, Vec3 por valor), componente em +0x98 e um recurso ligado a ele. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    s16 d;
    s16 i;
    void (*f)();
} VE;

typedef struct {
    VE *vtbl;
} Comp;

typedef struct {
    /* 0x000 */ void *vtbl;
    char pad004[0x94];
    /* 0x098 */ Comp comp;
    char pad09C[0x254 - 0x9C];
    /* 0x254 */ s32 f254;
    /* 0x258 */ s32 f258;
    /* 0x25C */ s32 f25C;
} Obj;

extern char D_003C0918[];
extern char D_003E5AC0[];
extern char D_003E5AD0[];

extern void ModelEffectActor_construct(Obj *, s32, Vec3 *, s32);
extern void SimpleBehavior_construct(Comp *, Obj *);
extern void FUN_00181ce8(Obj *);
extern void *lump_get_entry(char *name, char *sub, s32 warn);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void lump_get(char *);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);

static inline void *vget(Comp *o, s32 k)
{
    VE *e = &o->vtbl[k];
    return ((void *(*)(void *))e->f)((char *)o + e->d);
}

Obj *BigFan_construct(Obj *self, s32 a1, BYREF_PARAM(Vec3, pos), s32 a3)
{ BYREF_LOCAL(Vec3, pos)
    void *res;

    ModelEffectActor_construct(self, a1, &pos, a3);
    self->vtbl = D_003C0918;
    SimpleBehavior_construct(&self->comp, self);
    self->f25C = 0;
    self->f254 = 1;
    self->f258 = -1;
    FUN_00181ce8(self);
    res = lump_get_entry(D_003E5AC0, D_003E5AD0, 1);
    FUN_00106a88(0.1f, vget(vget(&self->comp, 8), 11), res, 3);
    lump_get(D_003E5AC0);
    FUN_00188fd0(self, actor_get_flags(self) | 0x2000);
    return self;
}
