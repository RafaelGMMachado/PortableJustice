/* Construtor derivado de FUN_0011b358: efeito temporizado com alvo e 3 entradas (hipotese). */
#include "../include/common.h"

typedef struct Actor__FUN_0011de88 Actor__FUN_0011de88;

typedef struct Handle__FUN_0011de88 {
    void *obj;
} Handle__FUN_0011de88;

typedef struct Slot__FUN_0011de88 {
    s32 f0;
    void *p;
} Slot__FUN_0011de88;

typedef struct Obj__FUN_0011de88 {
    s32 f0;
    s32 f4;
    const void *vt;
    char padC[0x14 - 0xC];
    Slot__FUN_0011de88 slot[3];
    s32 kind;
    f32 time;
    s32 start;
    s32 f38;
    s32 f3C;
    s32 f40;
    Handle__FUN_0011de88 h;
    s32 sound;
} Obj__FUN_0011de88;

extern char D_003B52D0[];
extern char D_003CAB60[];
extern char D_003F7208[];
extern struct { s32 v; } D_003F736C;
extern void FUN_0011b358(Obj__FUN_0011de88 *, Actor__FUN_0011de88 *);
extern void FUN_0025a200(Handle__FUN_0011de88 *, void *);
extern void *FUN_00176f38(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor__FUN_0011de88 *, f32);
extern void FUN_001a36b8(s32);

static inline void Handle_init(Handle__FUN_0011de88 *h)
{
    h->obj = 0;
    FUN_0025a200(h, 0);
}

Obj__FUN_0011de88 *FUN_0011de88(Obj__FUN_0011de88 *self, Actor__FUN_0011de88 *actor, f32 time, s32 kind,
                                void *target, s32 a, s32 b, s32 c)
{
    s32 i;

    FUN_0011b358(self, actor);
    self->kind = kind;
    self->time = time;
    self->vt = D_003B52D0;
    self->start = D_003F736C.v;
    self->f38 = a;
    self->f3C = b;
    self->f40 = c;
    Handle_init(&self->h);
    self->sound = -1;
    for (i = 0; i < 3; i++)
        self->slot[i].p = 0;
    FUN_0025a200(&self->h, target);
    self->sound = FUN_001a43f8(FUN_00176f38(D_003F7208, D_003CAB60, 1), actor, 1.0f);
    FUN_001a36b8(self->sound);
    return self;
}
