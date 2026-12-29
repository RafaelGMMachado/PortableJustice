#include "../include/function_names.h"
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
extern void Effect_construct(Obj *, Actor *);
extern void handle_set(Handle *, void *);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern void FUN_001a36b8(s32);

static inline void Handle_init(Handle *h)
{
    h->obj = 0;
    handle_set(h, 0);
}

Obj *EffectOnFire_construct(Obj *self, Actor *actor, s32 kind, void *target)
{
    Effect_construct(self, actor);
    self->f30 = kind;
    self->f2C = 0;
    self->vt = D_003B5668;
    self->f34 = D_003F736C.v;
    self->f38 = D_003F736C.v;
    Handle_init(&self->h);
    self->f40 = -1;
    handle_set(&self->h, target);
    self->f40 = FUN_001a43f8(lump_get_entry(D_003F7208, D_003CAB10, 1), actor, 1.0f);
    FUN_001a36b8(self->f40);
    return self;
}
