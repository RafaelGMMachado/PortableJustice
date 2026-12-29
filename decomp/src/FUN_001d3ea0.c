#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

typedef struct {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct {
    VEntry *vt;
} Obj;

typedef struct {
    VEntry *vt;
    char p0[0x364];
    s32 index;
    char p1[0x70];
    s32 f3DC;
    char p2[0x27];
    u8 flags;
    char p3[0x390];
    s32 f798;
} Actor;

typedef struct {
    Actor *actor;
    s32 time;
    char p0[8];
    s16 angle;
    s16 f12;
    s32 f14;
} Self;

typedef struct {
    char p0[0x18];
    f32 x;
    f32 y;
} Dir;

typedef struct {
    s32 f0;
    s32 type;
} Item;

typedef struct {
    char p0[0x60];
    s32 count;
    char p1[0x280];
    Item *items[10];
} Mgr;

typedef Obj *(*GetFn)(void *);
typedef void (*SpeedFn)(void *, f32);
typedef V3 (*VecFn)(void *);
typedef void (*PushFn)(void *, void *, V3 *);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

extern Mgr *FUN_00296300(void);
extern void FUN_0017c7e8(Item *);
extern Dir *player_pad_input(s32);
extern s16 FUN_00142d70(f32, f32);
extern void FUN_001cd760(Actor *);
extern void FUN_001cd560(Actor *);
extern s32 FUN_001ca4f0(Actor *);
extern void FUN_001ca728(Actor *);
extern void FUN_001caf90(Actor *, s32);
extern void FUN_001ca4e8(Actor *, s32);

extern s32 D_003F8608;
extern f32 D_003F737C;
extern struct { s32 v; } D_003F736C;

#ifdef __mips__
asm(".extern D_003F8608, 16");
asm(".extern D_003F737C, 16");
asm(".extern D_003F736C, 16");
#endif

static inline void drop_type(s32 type) {
    Mgr *m = FUN_00296300();
    s32 i;

    for (i = 0; i < 10; i++) {
        Item *t = m->items[i];

        if (t && t->type == type) {
            FUN_0017c7e8(t);
            m->items[i] = 0;
            m->count--;
        }
    }
}

static inline void push(Obj *c, Actor *a, V3 *w, f32 z) {
    VEntry *e = VENT(c, 0x30);
    char *t = (char *)c + e->d;

    w->x = 0.0f;
    w->z = z;
    w->y = 0.0f;
    ((PushFn)e->f)(t, a, w);
}

static inline Obj *body(Actor *a) {
    VEntry *e = VENT(a, 0x118);
    return ((GetFn)e->f)((char *)a + e->d);
}

void PlayerStateFlying_v1(Self *self) {
    Dir *d;

    if ((D_003F8608 ^ 1) & 1) {
        drop_type(1);
        D_003F8608 |= 1;
    }
    d = player_pad_input(self->actor->index);
    self->angle = FUN_00142d70(d->x, player_pad_input(self->actor->index)->y);
    self->f12 = 0;
    self->actor->f3DC = 1;
    FUN_001cd760(self->actor);
    FUN_001cd560(self->actor);
    if ((self->actor->flags ^ 1) & 1) {
        Obj *c = body(self->actor);
        VEntry *e = VENT(c, 0x50);
        V3 v;
        V3 w;

        ((SpeedFn)e->f)((char *)c + e->d, -D_003F737C * (1.0f / 60.0f) * 0.1f);
        c = body(self->actor);
        e = VENT(c, 0x28);
        v = ((VecFn)e->f)((char *)c + e->d);
        c = body(self->actor);
        push(c, self->actor, &w, v.z * 0.25f);
    } else {
        Obj *c = body(self->actor);
        VEntry *e = VENT(c, 0x50);

        ((SpeedFn)e->f)((char *)c + e->d, 0.0f);
    }
    self->f14 = 0;
    self->time = D_003F736C.v;
    if (FUN_001ca4f0(self->actor) == 2 || FUN_001ca4f0(self->actor) == 5 || self->actor->f798 == 2 ||
        self->actor->f798 == 5) {
        FUN_001ca728(self->actor);
        FUN_001caf90(self->actor, 0);
        FUN_001ca4e8(self->actor, 0);
    }
}
