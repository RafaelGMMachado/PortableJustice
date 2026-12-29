#include "../include/function_names.h"
typedef signed char s8; typedef signed short s16; typedef signed int s32;

struct VEnt { s16 delta; s16 index; void *(*fn)(); };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct Tgt {
    char pad0[0xC];
    void *fC;
} Tgt;
typedef struct { s8 state; s8 sub; } St;
typedef struct Self {
    struct VEnt *vt;
    char pad4[0x54];
    St st;
    char pad5A[0x4B8 - 0x5A];
    char list[1];
} Self;
typedef struct { void *p; } Handle;
typedef struct Msg {
    Self *owner;
    s32 a1;
    Handle h;
    s32 fC;
    s32 f10;
} Msg;

void handle_set(Handle *, void *);
Tgt **StandardTarget_v6(char *);
void FUN_00394208(Msg *, s32);

typedef Obj *(*GetFn)(void *);
typedef void (*SendFn)(void *, Msg *);

#define VTHIS(o, i) ((void *)((char *)(o) + (o)->vt[i].delta))
#define GET(o, i) (((GetFn)(o)->vt[i].fn)(VTHIS(o, i)))

static inline void msg_init(Msg *m, Self *owner, s32 a1, void *src)
{
    m->owner = owner;
    m->a1 = a1;
    m->h.p = 0;
    handle_set(&m->h, src);
    m->fC = 0;
    m->f10 = 1;
}

static inline void send(Self *self, Msg *m)
{
    Obj *o = GET(self, 42);
    ((SendFn)o->vt[11].fn)(VTHIS(o, 11), m);
}

void boss_TheKey_v26(Self *self, s32 a1, void *src)
{
    Msg m;

    msg_init(&m, self, a1, src);
    send(self, &m);
    if (src != 0) {
        Tgt *t = *StandardTarget_v6(self->list);
        s32 r = 0;

        if (t != 0) {
            if (t->fC == src) {
                r = 1;
            }
        }
        if (r != 0) {
            St *p = &self->st;

            if (p->state == 3) {
                p->sub = 0;
            }
        }
    }
    FUN_00394208(&m, 2);
}
