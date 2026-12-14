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
    char pad004[0xA0];
    /* 0x0A4 */ Comp flags;
    char pad0A8[0x118 - 0xA8];
    /* 0x118 */ Comp comp;
    char pad11C[0x2D4 - 0x11C];
    /* 0x2D4 */ s32 f2D4;
    /* 0x2D8 */ void *res;
} Obj;

extern char D_003C4330[];
extern char D_003E7EF0[];
extern char D_003E7F00[];

extern void FUN_0026bb60(Obj *, s32, Vec3 *);
extern void FUN_002bf138(Comp *, Obj *);
extern void FUN_00181ce8(Obj *);
extern s32 FUN_00121e00(Obj *);
extern void *FUN_00176f38(char *name, char *sub, s32 warn);
extern void FUN_00106a88(void *, void *, s32, f32);
extern s64 FUN_00188fc8(Obj *);
extern void FUN_00188fd0(Obj *, s64);

static inline void *vget(Comp *o, s32 k)
{
    VE *e = &o->vtbl[k];
    return ((void *(*)(void *))e->f)((char *)o + e->d);
}

static inline void add_flag(Comp *o)
{
    VE *s = &o->vtbl[12];
    char *t = (char *)o + s->d;
    VE *g = &o->vtbl[11];

    ((void (*)(void *, u8))s->f)(t, ((s32 (*)(void *))g->f)((char *)o + g->d) | 8);
}

Obj *FUN_002e1aa8(Obj *self, s32 a1, Vec3 pos)
{
    FUN_0026bb60(self, a1, &pos);
    self->vtbl = D_003C4330;
    FUN_002bf138(&self->comp, self);
    self->f2D4 = 1;
    FUN_00188fd0(self, FUN_00188fc8(self) | ((s64)0x9000001000));
    add_flag(&self->flags);
    FUN_00181ce8(self);
    FUN_00121e00(self);
    self->res = FUN_00176f38(D_003E7EF0, D_003E7F00, 1);
    FUN_00106a88(vget(vget(&self->comp, 8), 11), self->res, 6, 0.0f);
    return self;
}
