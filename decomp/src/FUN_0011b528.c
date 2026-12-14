#include "../include/common.h"

typedef struct Actor Actor;

typedef struct Handle {
    void *obj;
} Handle;

typedef struct Obj {
    s32 f0;
    s32 f4;
    void *vt;
    char padC[0x20];
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    Handle h;
    s32 f40;
} Obj;

extern char D_003B5668[];
extern char D_003CAB10[];
extern char D_003F7208[];
extern struct { s32 v; } D_003F736C;
extern void FUN_0011b358(Obj *, Actor *);
extern void FUN_0025a200(Handle *, void *);
extern void *FUN_00176f38(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern void FUN_001a36b8(s32);

static inline void Handle_init(Handle *h)
{
    h->obj = 0;
    FUN_0025a200(h, 0);
}

Obj *FUN_0011b528(Obj *self, Actor *actor, s32 kind, void *target)
{
    FUN_0011b358(self, actor);
    self->f30 = kind;
    self->f2C = 0;
    self->vt = D_003B5668;
    self->f34 = D_003F736C.v;
    self->f38 = D_003F736C.v;
    Handle_init(&self->h);
    self->f40 = -1;
    FUN_0025a200(&self->h, target);
    self->f40 = FUN_001a43f8(FUN_00176f38(D_003F7208, D_003CAB10, 1), actor, 1.0f);
    FUN_001a36b8(self->f40);
    return self;
}
