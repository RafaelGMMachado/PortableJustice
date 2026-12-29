#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Obj {
    VEntry *vt;
} Obj;

typedef struct Res {
    char pad[0x34];
    void *anim;             /* 0x34 */
} Res;

typedef struct Actor {
    char pad0[0xA8];
    char pool[0x260 - 0xA8];    /* 0xA8 */
    Res *res;               /* 0x260 */
    char pad264[0x3DC - 0x264];
    s32 busy;               /* 0x3DC */
    char pad3E0[0x784 - 0x3E0];
    s32 state;              /* 0x784 */
    char pad788[4];
    s32 sub;                /* 0x78C */
} Actor;

typedef struct A {
    s32 f0;
    void *h4;
    char pad8[4];
    s32 fC;
} A;

typedef struct B {
    char pad0[4];
    void *h4;
    f32 f8;
    char padC[4];
    s32 f10;
    char pad14[0xC];
    s32 f20;
} B;

typedef void *(*GetFn)(void *);

extern struct { u32 seed; } D_003F727C;
extern s64 actor_get_flags(void *);
extern void *handle_target(void *);
extern f32 FUN_00187d78(void *, void *);
extern void FUN_00106938(void *, void *, s32, f32, f32);

static inline s32 rnd(void)
{
    D_003F727C.seed = D_003F727C.seed * 0x19660D + 0x3C6EF35F;
    return D_003F727C.seed >> 16;
}

static inline s32 ne(s32 a, s32 b) { return a != b; }
static inline s32 skip(A *self, Actor *me)
{
    s32 r = 0;
    if (!(self->fC & 1) || ne(me->state, 0xF) || (ne(me->sub, -1) && ne(me->sub, 0xF))) {
        r = 1;
    }
    return r;
}

void EffectGlanternBlock_v3(A *self, B *a1)
{
    Actor *me;
    Obj *o;
    void *h;
    VEntry *e;

    me = handle_target(&self->h4);
    if (skip(self, me)) {
        return;
    }
    if (me->busy == 0) {
        if (rnd() % 0x10000 > 0xCCCC) {
            FUN_00106938(me->pool, me->res->anim, 0x812, 0.1f, 0.1f);
        }
    }
    o = handle_target(&a1->h4);
    if (!(a1->f10 & 0x20)) {
        if (o != 0) {
            h = handle_target(&self->h4);
            e = (VEntry *)((char *)o->vt + 8);
            if (-0.1f < FUN_00187d78(h, ((GetFn)e->f)((char *)o + e->d))) {
                if (a1->f10 & 0x8000) {
                    a1->f8 = a1->f8 * 0.5f;
                } else {
                    a1->f8 = 0.0f;
                }
                if (actor_get_flags(o) & 0x40000000) {
                    a1->f20 = 1;
                }
            }
        }
    }
}
