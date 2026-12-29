#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Actor {
    VEnt *vt;
    char pad4[0x498];
    void *f49C;
    char pad4A0[0x2E4];
    s32 f784;
} Actor;

typedef struct Res {
    s8 hit;
    char pad[15];
} Res;

typedef struct Self {
    char pad0[0xE0];
    f32 fE0;
    char padE4[0x58];
    Actor *actor;
    Obj *src;
    char pad144[8];
    s32 f14C;
    char pad150[0x1C];
    s32 f16C;
    char pad170[0xC];
    s32 f17C;
} Self;

extern s64 actor_get_flags(Actor *);
extern void FUN_00188fd0(Actor *, s64);
extern void FUN_00182c38(V3 *, V3 *, s32, s32, Res *, s32);
extern void FUN_00112e30(void *);
extern void FUN_0012d858(Actor *, s32, s32);
extern void FUN_001df2f0(Self *, s32);
extern void handle_set(s32 *, void *);

#define VE(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define THIS(o, off) ((char *)(o) + VE(o, off)->delta)

typedef V3 *(*PosFn)(void *);
typedef void (*SetFn)(void *, V3 *);
typedef Obj *(*GetFn)(void *);
typedef void (*ActFn)(void *);

void FUN_001df730(Self *self)
{
    Res res;
    V3 out;
    V3 pos;
    V3 *po;
    Obj *a;
    Obj *b;

    if (self->fE0 < 325.0f && (actor_get_flags(self->actor) & 0x200)) {
        FUN_00188fd0(self->actor, actor_get_flags(self->actor) & ~0x200);
        return;
    }
    if (self->fE0 > 432.9f && !(actor_get_flags(self->actor) & 0x200)) {
        FUN_00188fd0(self->actor, actor_get_flags(self->actor) | 0x200);
        return;
    }
    if (self->fE0 > 650.0f && (self->actor->f784 == 0 || self->actor->f784 == 8)) {
        po = &out;
        pos = *((PosFn)VE(self->src, 8)->fn)(THIS(self->src, 8));
        FUN_00182c38(po, &pos, 0xC8, 0x18, &res, 0);
        if (res.hit) {
            ((SetFn)VE(self->actor, 0x10)->fn)(THIS(self->actor, 0x10), po);
            if (self->actor->f49C)
                FUN_00112e30(self->actor->f49C);
            FUN_00188fd0(self->actor, actor_get_flags(self->actor) & ~0x200);
            FUN_0012d858(self->actor, 0x3C, 1);
            a = ((GetFn)VE(self->actor, 0x120)->fn)(THIS(self->actor, 0x120));
            b = ((GetFn)VE(a, 0x60)->fn)(THIS(a, 0x60));
            ((ActFn)VE(b, 0x10)->fn)(THIS(b, 0x10));
            FUN_001df2f0(self, 0);
            handle_set(&self->f14C, 0);
            self->f16C = 0;
            self->f17C &= ~1;
        }
    }
}
