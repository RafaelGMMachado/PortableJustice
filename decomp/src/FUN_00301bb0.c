/* Hypothesis: FUN_00301bb0(self, actor) enters an action state: picks an animation name (a second
   one when the object held by self's handle has flag 0x100000 and a non-null field at +0x3DC),
   starts it and schedules the end time. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VEnt;

typedef struct Base {
    VEnt *vt;
} Base;

typedef struct Held {
    char pad0[0x3DC];
    s32 f3DC;
} Held;

typedef struct Self {
    s32 time;       /* 0x00 */
    void *h;        /* 0x04 */
    s32 f08;        /* 0x08 */
    s32 slot;       /* 0x0C */
    void *res;      /* 0x10 */
    char pad14[0x50];
    s32 step;       /* 0x64 */
    s32 big;        /* 0x68 */
    s32 f6C;        /* 0x6C */
} Self;

typedef struct Actor {
    VEnt *vt;
    char pad4[0x510 - 4];
    s32 f510;
} Actor;

extern char D_003F9D08[];
extern char D_003E9858[];
extern char D_003E9870[];
extern s32 D_003F736C;
extern void FUN_00303048(Self *, Actor *);
extern void *handle_target(void **);
extern s64 actor_get_flags(void *);
extern void *lump_get_entry(void *, void *, s32);
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern s32 FUN_001085f8(void *);
extern s32 FUN_00108660(void *, s32, f32);

static inline void *vcall(Base *o, s32 n)
{
    return o->vt[n].f((u8 *)o + o->vt[n].d);
}

void TheKeyStateAttack_StreamAttack_v2(Self *self, Actor *actor)
{
    char *name = D_003E9858;
    void *c;
    f32 speed;
    void **h;

    self->big = 0;
    self->f6C = -1;
    h = &self->h;
    FUN_00303048(self, actor);
    if (self->h != 0 && (actor_get_flags(handle_target(h)) & 0x100000) != 0) {
        if (((Held *)handle_target(h))->f3DC != 0) {
            self->big = 1;
            name = D_003E9870;
        }
    }
    self->res = lump_get_entry(D_003F9D08, name, 1);
    c = vcall((Base *)vcall((Base *)vcall((Base *)actor, 36), 8), 11);
    FUN_00106938(c, self->res, 0x800, 0.1f, 0.05f);
    self->time = D_003F736C + FUN_001085f8(self->res);
    speed = 1.6f;
    if (self->big != 0) {
        speed = 1.2666667f;
    }
    self->slot = FUN_00108660(self->res, 3, speed);
    self->step = 0;
    actor->f510 = 1;
}
