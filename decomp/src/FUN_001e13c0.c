/* FUN_001e13c0: passo da maquina de estados de um comando dado ao personagem (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VEnt {
    s16 delta;
    s16 index;
    void (*fn)(void);
};

typedef struct Obj {
    struct VEnt *vt;
} Obj;

typedef struct Item {
    char p0[0xC];
    struct VEnt *vt;            /* 0x00C */
} Item;

typedef struct Anim {
    char p0[4];
    void *data;                 /* 0x004 */
} Anim;

typedef struct Actor {
    struct VEnt *vt;            /* 0x000 */
    char p4[0xA8 - 4];
    char anim[0x260 - 0xA8];    /* 0x0A8 */
    char *set;                  /* 0x260 */
    char p264[0x3DC - 0x264];
    s32 flying;                 /* 0x3DC */
    char p3E0[0x684 - 0x3E0];
    char finder[0x72C - 0x684]; /* 0x684 */
    Item *items[0x16];          /* 0x72C */
    s32 current;                /* 0x784 */
    s32 p788;
    s32 request;                /* 0x78C */
} Actor;

typedef struct Handle {
    char p0[0xC];
    Obj *obj;                   /* 0x00C */
} Handle;

typedef struct Self {
    char p0[0x13C];
    Actor *actor;               /* 0x13C */
    char p140[0x14C - 0x140];
    Handle *target;             /* 0x14C */
    char p150[0x168 - 0x150];
    s32 wait;                   /* 0x168 */
    s32 mode;                   /* 0x16C */
    char p170[0x178 - 0x170];
    s32 timer;                  /* 0x178 */
    s32 flags;                  /* 0x17C */
} Self;

typedef V3 *(*PtrFn)(void *self);
typedef Obj *(*ObjFn)(void *self);
typedef s32 (*IntFn)(void *self);
typedef s32 (*AskFn)(void *self, s32 code);

extern void FUN_001df2f0(Self *self, s32 v);
extern Obj *handle_target(Handle **h);
extern s64 actor_get_flags(Obj *o);
extern Obj *FUN_001dbc58(char *finder, V3 *pos, s32 dir, s32 a, s32 b);
extern f32 FUN_0019f268(s32 t);
extern s32 FUN_001ca4f0(Actor *a);
extern void FUN_001ca4e8(Actor *a, s32 v);
extern s32 FUN_001cca60(Actor *a);
extern void FUN_00106938(char *anim, void *data, s32 flags, f32 a, f32 b);

static inline Obj *vobj(Obj *o, s32 n)
{
    struct VEnt *e = &o->vt[n];

    return ((ObjFn)e->fn)((char *)o + e->delta);
}

static inline s32 vint(Obj *o, s32 n)
{
    struct VEnt *e = &o->vt[n];

    return ((IntFn)e->fn)((char *)o + e->delta);
}

static inline void request(Actor *a, s32 code)
{
    Item *it = a->items[a->current];
    struct VEnt *e = &it->vt[5];

    if (((AskFn)e->fn)((char *)it + e->delta, code))
        a->request = code;
}

static inline s32 is_target(Handle **h, Obj *o)
{
    s32 r = 0;

    if (!*h) {
        if (!o)
            goto yes;
    } else if ((*h)->obj == o) {
    yes:
        r = 1;
    }
    return r;
}

void FUN_001e13c0(Self *self)
{
    s32 st;

    if (!(self->flags & 1))
        return;
    self->flags &= ~1;
    FUN_001df2f0(self, 0);
    if (actor_get_flags(handle_target(&self->target)) & ((s64)0xC000 << 20))
        return;
    st = self->flags & 0x1E;
    if (st == 2) {
        if ((actor_get_flags(handle_target(&self->target)) & ((s64)0x8000 << 16)) &&
            (vint(vobj(handle_target(&self->target), 38), 4) & 1) &&
            vint(vobj(handle_target(&self->target), 38), 10) == 0) {
            Actor *a = self->actor;
            struct VEnt *e = &a->vt[1];
            V3 pos = *((PtrFn)e->fn)((char *)a + e->delta);
            Obj *found = FUN_001dbc58(a->finder, &pos, vint((Obj *)self->actor, 3), 0, 0);

            if (is_target(&self->target, found)) {
                request(self->actor, 0xD);
                return;
            }
        }
        request(self->actor, 1);
    } else if (st == 4) {
        if (self->timer)
            self->wait += (s32)FUN_0019f268(self->timer);
        request(self->actor, 0x11);
        self->mode = 1;
    } else if (st == 10) {
        if (FUN_001ca4f0(self->actor) == 1) {
            Actor *a = self->actor;
            char *set = a->set;

            FUN_00106938(a->anim, ((Anim *)(a->flying ? set + 0x2B0 : set + 0x128))->data, 0x802, 0.02f, 0.1f);
            FUN_001ca4e8(self->actor, 2);
        } else if (FUN_001ca4f0(self->actor) == 4) {
            Actor *a = self->actor;
            char *set = a->set;

            FUN_00106938(a->anim, ((Anim *)(a->flying ? set + 0x2F0 : set + 0x178))->data, 0x802, 0.02f, 0.1f);
            FUN_001ca4e8(self->actor, 5);
        }
    } else if (st == 12) {
        if (FUN_001cca60(self->actor) == 1)
            request(self->actor, 0xD);
        else
            request(self->actor, 0xE);
        FUN_001df2f0(self, 0);
    }
}
