#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 delta; s16 pad; s32 (*fn)(void *, s32); } VEnt;
typedef struct VObj { char pad[12]; VEnt *vt; } VObj;
typedef struct Ref260 { char pad[0xAC]; s32 fAC; } Ref260;
typedef struct Owner {
    char pad0[0x260];
    Ref260 *f260;
    char pad264[0x72C - 0x264];
    VObj *objs[22];
    s32 idx;
    s32 pad788;
    s32 f78C;
} Owner;
typedef struct Self {
    Owner *owner;
    char pad4[0xC];
    void *h;
    s8 state;
    char pad15[3];
    s32 f18;
} Self;

s64 actor_get_flags(void *a0);
void *handle_target(void *a0);
void FUN_001cd760(Owner *a0);
void FUN_00106a88(f32 a, void *b, s32 c, s32 d);
void debug_print(s32 a0, void *a1, ...);
extern char D_003D82A8[];

void PlayerStateJumpAutoHit_v1(Self *self) {
    if (self->h != 0) {
        if (!(actor_get_flags(handle_target(&self->h)) & ((s64)0xA000 << 21))) goto other;
        if (!(actor_get_flags(handle_target(&self->h)) & 0x800000)) goto other;
    }
    debug_print(0x800, D_003D82A8);
    {
        Owner *o = self->owner;
        VObj *t;
        VEnt *e;
        self->state = 4;
        t = o->objs[o->idx];
        e = &t->vt[5];
        if (e->fn((char *)t + e->delta, 0) != 0) {
            o->f78C = 0;
        }
    }
    return;
other:
    FUN_00106a88(0.1f, (char *)self->owner + 0xA8, self->owner->f260->fAC, 6);
    self->state = 0;
    self->f18 = 0;
    FUN_001cd760(self->owner);
}
