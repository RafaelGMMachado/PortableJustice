#include "../include/common.h"

typedef struct Obj {
    char pad0[0x10];
    void *vt;
    s32 f14;
    f32 f18;
} Obj;

extern char D_003BF6A8[];
extern struct { u32 seed; } D_003F7278;
extern void FUN_0027e0d8(Obj *, void *, s32);

static inline u32 Rand_next(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

Obj *FUN_0027e928(Obj *self, void *actor, s32 kind, s32 arg)
{
    FUN_0027e0d8(self, actor, arg);
    self->f14 = kind;
    self->vt = D_003BF6A8;
    self->f18 = (f32)((s32)Rand_next() % 36) + 12.0f;
    return self;
}
