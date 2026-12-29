#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;
typedef struct { s32 f0; s32 f4; s32 f8; void *fC; } Inner;
typedef struct { f32 x, y, z; } V3;

typedef struct Actor {
    VEnt *vt;
    u8 pad4[0xC4];
    s16 fC8;
    s16 fCA;
    s16 fCC;
    u8 padCE[0x1A];
    s8 fE8;
    u8 padE9[0x13];
    void *fFC;
    s32 f100;
} Actor;

typedef struct {
    Actor *src;
    f32 k;
    V3 v;
    s16 f14;
    s32 f18;
    s32 f1C;
} Msg;

typedef struct { void *p; } Handle;

typedef struct {
    Handle src;
    Handle tgt;
    f32 amount;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} Event;

typedef void *(*GetFn)(void *);
typedef s32 (*TestFn)(void *);
typedef void (*PostFn)(void *, void *);

extern void FUN_00181f50(Actor *, s32);
extern void FUN_0026c7b8(Actor *);
extern s32 FUN_00258758(Actor *, Msg *);
extern void FUN_00181e88(Actor *);
extern void handle_set(Handle *, void *);
extern void FUN_00380f70(Event *, s32);
extern void FUN_00182110(Actor *);

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))

static inline Base *comp(Actor *self)
{
    VEnt *e = VENT(self, 0x130);
    return (Base *)((GetFn)e->f)((char *)self + e->d);
}

static inline s32 comp_test(Base *c, s32 off)
{
    VEnt *e = VENT(c, off);
    return ((TestFn)e->f)((char *)c + e->d);
}

static inline Inner *comp_get(Base *c)
{
    VEnt *e = VENT(c, 0x30);
    return *(Inner **)((GetFn)e->f)((char *)c + e->d);
}

static inline s32 has_fc(Inner *o)
{
    return o && o->fC;
}

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void msg_init(Msg *m, Actor *self)
{
    m->src = self;
    m->k = 1.0f;
    v3_zero(&m->v);
    m->f14 = 0;
    m->f18 = 0;
}

static inline void handle_init(Handle *h, void *o)
{
    h->p = 0;
    handle_set(h, o);
}

static inline void event_init(Event *ev, Actor *self)
{
    handle_init(&ev->src, self);
    handle_init(&ev->tgt, 0);
    ev->amount = 0.0f;
    ev->f10 = 0;
    ev->f14 = 0;
    ev->f18 = 0;
    ev->f1C = 0;
    ev->f20 = 0;
}

/* Atualizacao de ator: monta uma mensagem, consulta o componente e emite fE8 eventos (nomes sao hipoteses). */
void Breakable_v23(Actor *self)
{
    Msg msg;

    msg_init(&msg, self);
    if (!comp_test(comp(self), 0x48))
        FUN_00181f50(self, 0x258);
    if (self->f100 && has_fc(comp_get(comp(self))))
        FUN_0026c7b8(self);
    if (!FUN_00258758(self, &msg)) {
        if (!comp_test(comp(self), 0x50))
            FUN_00181e88(self);
    }
    while (self->fE8 && self->fCA != self->fC8) {
        Event ev;
        VEnt *e;

        Event *p = &ev;

        event_init(&ev, self);
        p->f24 = 1;
        ev.amount = (f32)self->fCC;
        e = VENT(self, 0xF0);
        ((PostFn)e->f)((char *)self + e->d, p);
        self->fE8--;
        FUN_00380f70(p, 2);
    }
    if (self->fFC)
        FUN_00182110(self);
}
