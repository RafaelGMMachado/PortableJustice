#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;
typedef struct { void *p; } Handle;
typedef struct { f32 x, y, z; } V3;

typedef struct {
    s32 f0;
    Handle h;
} Self;

typedef struct {
    Handle src;
    Handle tgt;
    f32 amount;
    s32 fC;
    s32 f10;
    V3 v;
    s32 f20;
    s32 f24;
} Event;

typedef void *(*GetFn)(void *);
typedef s32 (*TestFn)(void *);
typedef f32 (*FloatFn)(void *);
typedef void (*PostFn)(void *, void *);

extern Base *handle_target(void *);
extern void handle_set(Handle *, void *);
extern void FUN_00380f70(Event *, s32);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, void *, void *, void *);

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define SELFP(o, e) ((char *)(o) + (e)->d)

static inline Base *vget(Base *o, s32 off)
{
    VEnt *e = VENT(o, off);
    return (Base *)((GetFn)e->f)(SELFP(o, e));
}

static inline f32 power(Base *o)
{
    Base *x = vget(o, 0x148);
    VEnt *e = VENT(x, 0x58);
    return ((FloatFn)e->f)(SELFP(x, e));
}

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void handle_init(Handle *h, void *o)
{
    h->p = 0;
    handle_set(h, o);
}

static inline void event_init(Event *ev, void *self)
{
    handle_init(&ev->src, self);
    handle_init(&ev->tgt, 0);
    ev->amount = 0.0f;
    ev->f10 = 0;
    v3_zero(&ev->v);
    ev->f20 = 0;
}

/* Ataca o alvo do handle com o dobro do dano, ou emite um evento se nao houver alvo (nomes sao hipoteses). */
void EffectFrozen_v4(Self *self)
{
    Handle *h = &self->h;
    Base *c = vget(handle_target(h), 0x130);
    VEnt *e = VENT(c, 0x48);

    if (((TestFn)e->f)(SELFP(c, e))) {
        f32 dmg = power(handle_target(h));

        dmg = dmg + dmg;
        if (((Handle *)vget(vget(handle_target(h), 0x130), 0x30))->p) {
            Base *me = handle_target(h);
            Base *tgt = handle_target((Handle *)vget(vget(handle_target(h), 0x130), 0x30));

            FUN_00163408(dmg, dmg, me, tgt, 0x20, 0, 0, 0, 0);
        } else {
            Event ev;
            Base *o;

            event_init(&ev, handle_target(h));
            ev.f24 = 1;
            ev.amount = power(handle_target(h));
            o = handle_target(h);
            e = VENT(o, 0xF0);
            ((PostFn)e->f)(SELFP(o, e), &ev);
            FUN_00380f70(&ev, 2);
        }
    }
}
