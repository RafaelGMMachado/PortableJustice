#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Actor {
    VEntry *vt;
} Actor;

typedef struct List {
    VEntry *vt;
} List;

typedef struct VHead {
    s16 d;
    s16 pad;
    void *ti;
} VHead;

typedef struct Item {
    s32 f0;
    s32 f4;
    VHead *vt;
} Item;

typedef struct Handle {
    s32 f0;
} Handle;

typedef struct Self {
    s32 f0;
    Handle h;
    char pad8[0x24];
    s32 f2C;
    char pad30[0x30];
    s32 f60;
    s32 f64;
    s32 f68;
} Self;

extern Actor *handle_target(Handle *);
extern s64 actor_get_flags(Actor *);
extern void FUN_001230f0(Actor *, f32, f32, s32, s32);
extern void *EffectSteadyParticleStream_type(void);
extern void Effect_type(void);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);

typedef List *(*GetListFn)(void *);
typedef Item *(*FindFn)(void *, void *);
typedef void (*DtorFn)(void *, s32);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))
#define GETLIST(o) (((GetListFn)VENT(o, 0x150)->f)((char *)(o) + VENT(o, 0x150)->d))

static inline Item *Find(Actor *a)
{
    List *l = GETLIST(a);
    VEntry *e = VENT(l, 0x20);
    char *o = (char *)l + e->d;

    return ((FindFn)e->f)(o, EffectSteadyParticleStream_type());
}

static inline void *Cast(Item *p)
{
    if (!p)
        return 0;
    return lib_dynamic_cast(p->vt->ti, (void *)EffectSteadyParticleStream_type, 1, (char *)p + p->vt->d, (void *)Effect_type, p);
}

void FUN_0011d880(Self *self, s32 arg)
{
    self->f2C = arg;
    if (self->f68 != 0)
        return;
    self->f64 += 2;
    if (self->f64 >= self->f60) {
        Item *c;

        if (actor_get_flags(handle_target(&self->h)) & 0x1000000000)
            FUN_001230f0(handle_target(&self->h), 0.5f, 0.0f, 0x1E, 1);
        else
            FUN_001230f0(handle_target(&self->h), 0.75f, 0.5f, 0x1E, 1);
        c = Cast(Find(handle_target(&self->h)));
        if (c)
            ((DtorFn)VENT(c, 0xA8)->f)((char *)c + ((VEntry *)((char *)c->vt + 0xA8))->d, 3);
        self->f68 = 1;
    } else if (self->f64 == self->f60 / 2) {
        if (actor_get_flags(handle_target(&self->h)) & 0x1000000000)
            FUN_001230f0(handle_target(&self->h), 1.0f, 0.5f, self->f60 / 2, 1);
        else
            FUN_001230f0(handle_target(&self->h), 1.0f, 0.75f, self->f60 / 2, 1);
    }
}
