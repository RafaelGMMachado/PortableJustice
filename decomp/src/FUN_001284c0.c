#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj {
    s32 f0;
    s32 f4;
    void *vt;
    void *table;
    u32 kind;
    s32 f14;
    s32 count;
    s32 pick;
} Obj;

struct Seed { u32 s; };

extern struct Seed D_003F7278;
extern char D_003B4A20[];
extern char D_004D4BD8[];
extern char D_004D4C30[];
extern char D_004D4C88[];
extern char D_004D4CE0[];
extern char D_004D4D38[];

extern void Effect_construct(Obj *, void *);

static inline u32 rnd(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}

Obj *EffectBlinkingLight_construct(Obj *self, void *actor, s32 a2, s32 count, u32 kind)
{
    Effect_construct(self, actor);
    self->kind = kind;
    self->f14 = a2;
    self->vt = D_003B4A20;
    self->count = count;
    self->pick = (s32)rnd() % count;
    switch (self->kind) {
    case 1:
        self->table = D_004D4C30;
        break;
    case 2:
        self->table = D_004D4C88;
        break;
    case 4:
        self->table = D_004D4CE0;
        break;
    case 3:
        self->table = D_004D4D38;
        break;
    case 0:
    default:
        self->table = D_004D4BD8;
        break;
    }
    return self;
}
