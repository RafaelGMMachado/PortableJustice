#include "../include/common.h"

typedef struct Actor Actor;

typedef struct Obj {
    s32 f0;
    s32 f4;
    void *vt;
    u8 bC;
    char padD[0x4B];
    char s58[0x58];
    s32 fB0;
    s8 bB4;
} Obj;

extern char D_003BC060[];
extern void FUN_0011b358(Obj *, Actor *);
extern void FUN_0018b700(char *);
extern void FUN_00264da0(Obj *);
extern s64 FUN_00188fc8(Actor *);
extern void FUN_00181df0(Actor *);

Obj *FUN_00264b40(Obj *self, Actor *actor, s32 kind)
{
    FUN_0011b358(self, actor);
    self->bC = kind;
    self->vt = D_003BC060;
    FUN_0018b700(self->s58);
    self->fB0 = 0;
    self->bB4 = -1;
    FUN_00264da0(self);
    if (FUN_00188fc8(actor) & ((s64)0x8000 << 17))
        FUN_00181df0(actor);
    return self;
}
