/* Construtor derivado (base FUN_002c0018, Vec3 por valor), componente em +0x98 e um recurso ligado a ele. */
#include "../include/common.h"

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

extern void FUN_002c0018(Obj *, s32, Vec3 *, s32);
extern void FUN_002bf138(Comp *, Obj *);
extern void FUN_00181ce8(Obj *);
extern void *FUN_00176f38(char *name, char *sub, s32 warn);
extern void FUN_00106a88(void *, void *, s32, f32);
extern void FUN_00176ec0(char *);
extern s64 FUN_00188fc8(Obj *);
extern void FUN_00188fd0(Obj *, s64);

static inline void *vget(Comp *o, s32 k)
{
    VE *e = &o->vtbl[k];
    return ((void *(*)(void *))e->f)((char *)o + e->d);
}

Obj *FUN_002b2fe8(Obj *self, s32 a1, Vec3 pos, s32 a3)
{
    void *res;

    FUN_002c0018(self, a1, &pos, a3);
    self->vtbl = D_003C0918;
    FUN_002bf138(&self->comp, self);
    self->f25C = 0;
    self->f254 = 1;
    self->f258 = -1;
    FUN_00181ce8(self);
    res = FUN_00176f38(D_003E5AC0, D_003E5AD0, 1);
    FUN_00106a88(vget(vget(&self->comp, 8), 11), res, 3, 0.1f);
    FUN_00176ec0(D_003E5AC0);
    FUN_00188fd0(self, FUN_00188fc8(self) | 0x2000);
    return self;
}
