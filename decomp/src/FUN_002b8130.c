#include "../include/function_names.h"
typedef signed short s16; typedef signed int s32;

struct VEnt { s16 delta; s16 index; void *(*fn)(); };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct Tgt {
    char pad0[0xC];
    s32 fC;
} Tgt;
typedef struct Self {
    s32 f0;
    Tgt *h;
    s32 f8;
    s32 fC;
} Self;

void *handle_target(Tgt **h);

typedef Obj *(*GetFn)(void *);
typedef s32 (*BoolFn)(void *);
typedef void (*SetFn)(void *, void *);

#define VTHIS(o, i) ((void *)((char *)(o) + (o)->vt[i].delta))
#define GET(o, i) (((GetFn)(o)->vt[i].fn)(VTHIS(o, i)))

static inline s32 alive(Tgt **h) {
    s32 r = 0;
    if (*h != 0) {
        if ((*h)->fC != 0) r = 1;
    }
    return r;
}

static inline Obj *part(Tgt **h) { Obj *o = handle_target(h); return GET(o, 37); }
static inline s32 ready(Obj *a) { return ((BoolFn)a->vt[7].fn)(VTHIS(a, 7)); }

void StandardSlave_v8(Self *self)
{
    self->f8 = 0;
    self->fC = 1;
    if (alive(&self->h)) {
        if (ready(part(&self->h)) != 0) {
            Obj *a = part(&self->h);
            struct VEnt *e = &a->vt[5];
            void *t = (char *)a + e->delta;
            ((SetFn)e->fn)(t, handle_target(&self->h));
        }
    }
}
