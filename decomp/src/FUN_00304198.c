#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 d; s16 i; void *f; } VEnt;
typedef struct { VEnt *vt; char pad004[0x55]; u8 b59; } Owner;
typedef struct { Owner *owner; char pad004[4]; s32 timer; s32 fired; } Self;
typedef struct { char pad000[0xE8]; s32 fE8; s32 fEC; s32 fF0; char pad0F4[0xC]; s32 f100; } Obj;
typedef struct { u32 s; } Seed;

extern Seed D_003F7278;
extern char D_003E9A80[];
extern Obj *FUN_001846f0(char *, V3 *, s16, s32);

static inline void *vadj(Owner *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return (char *)o + e->d;
}

static inline u32 rnd(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}

void TheKeyStateTeleport_v3(Self *self)
{
    if (!self->fired && self->timer < 60) {
        V3 pos;
        u32 r;
        Obj *o;

        self->fired = 1;
        pos = *((V3 *(*)(void *))self->owner->vt[1].f)(vadj(self->owner, 1));
        r = rnd();
        ((void (*)(void *, V3 *))self->owner->vt[2].f)(vadj(self->owner, 2), &pos);
        ((void (*)(void *, s16))self->owner->vt[4].f)(vadj(self->owner, 4), r);
        o = FUN_001846f0(D_003E9A80, &pos, r + 0x4000, 0);
        o->f100 = 0;
        o->fE8 = 0;
        o->fF0 = 0;
        o->fEC = 0x78;
    }
    if (--self->timer <= 0)
        self->owner->b59 = 0;
}
