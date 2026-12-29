/* Construtor derivado (base FUN_0026bb60, Vec3 por valor), componente em +0x11C. */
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
    char pad004[0x114];
    /* 0x118 */ s32 f118;
    /* 0x11C */ Comp comp;
    char pad120[0x2D8 - 0x120];
    /* 0x2D8 */ s32 f2D8;
} Obj;

extern char D_003C1C08[];
extern char D_003E58D8[];
extern char D_003E58E8[];

extern void Breakable_construct(Obj *, s32, Vec3 *, char **);
extern s32 SimpleBehavior_construct(Comp *, Obj *);
extern void FUN_00181ce8(Obj *);
extern void *lump_get_entry(char *name, char *sub, s32 warn);
extern s32 FUN_00106a88(f32, void *, void *, s32);

static __inline__ void *vget(Comp *o, s32 k)
{
    VE *e = &o->vtbl[k];
    return ((void *(*)(void *))e->f)((char *)o + e->d);
}

Obj *HydrogenGenerator_construct(Obj *self, s32 a1, BYREF_PARAM(Vec3, pos), char **env)
{ BYREF_LOCAL(Vec3, pos)
    void *res;

    Breakable_construct(self, a1, &pos, env);
    self->vtbl = D_003C1C08;
    self->f118 = -1;
    SimpleBehavior_construct(&self->comp, self);
    self->f2D8 = 0;
    FUN_00181ce8(self);
    res = lump_get_entry(D_003E58D8, D_003E58E8, 1);
    FUN_00106a88(0.1f, vget(vget(&self->comp, 8), 11), res, 0x803);
    return self;
}
