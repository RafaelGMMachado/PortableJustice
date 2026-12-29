#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *f;
} VEnt;

typedef struct Base {
    VEnt *vt;
} Base;

typedef struct Inner {
    s32 f0;
    char pad4[8];
    void *fC;
} Inner;

typedef struct Self {
    char pad0[4];
    void *h4;
    s32 f8;
    s32 fC;
    char pad10[0x44 - 0x10];
    s32 f44;
    s32 f48;
} Self;

typedef Base *(*GetFn)(void *);
typedef void (*SetFn)(void *, void *, s32);

extern void *handle_target(void *);
extern void handle_set(void *, void *);

void StandardMaster_v1(Self *self, void *a1) {
    void *h = &self->h4;
    Base *o;
    Inner *x;
    s32 ok;

    {
        Base *g = handle_target(h);
        VEnt *e = (VEnt *)((char *)g->vt + 0x130);
        o = ((GetFn)e->f)((char *)g + e->d);
    }
    {
        VEnt *e = (VEnt *)((char *)o->vt + 0x30);
        x = (Inner *)((GetFn)e->f)((char *)o + e->d);
    }
    x = *(Inner **)x;
    ok = 0;
    if ((x == 0 && a1 == 0) || (x != 0 && x->fC == a1)) ok = 1;
    if (ok) {
        Base *s = handle_target(h);
        Base *r;
        VEnt *e;
        handle_set(h, 0);
        e = (VEnt *)((char *)s->vt + 0x130);
        r = ((GetFn)e->f)((char *)s + e->d);
        e = (VEnt *)((char *)r->vt + 0x28);
        ((SetFn)e->f)((char *)r + e->d, s, 0);
        self->f48 = 0;
    } else {
        handle_set(h, 0);
        self->f48 = 0;
    }
    self->fC = 0;
    self->f44 = 0;
    self->f8 = 0;
}
