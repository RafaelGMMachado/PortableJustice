#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;
typedef struct { s32 f0; s32 f4; VEnt *vt; } Comp;
typedef struct { void *p; } Handle;

typedef struct Self {
    s32 f0;
    Handle h;
    void *vt;
    u8 fC[0x50];
    s32 f5C;
} Self;

typedef void *(*GetFn)(void *);
typedef s32 (*IntFn)(void *);
typedef void (*FloatArgFn)(void *, f32);
typedef void (*AddFn)(void *, void *, s32);
typedef void (*IntArgFn)(void *, s32);
typedef Comp *(*FindFn)(void *, void *);
typedef void (*DtorFn)(void *, s32);

extern char D_003B5388[];

extern Base *handle_target(Handle *);
extern void *EffectTakeExtraFireDamage_type(void);
extern void FUN_001578b8(void *, s32);
extern void Effect_destroy(Self *, s32);
extern void FUN_0017b3b0(Self *);

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define SELFP(o, e) ((char *)(o) + (e)->d)

static inline Base *vget(Base *o, s32 off)
{
    VEnt *e = VENT(o, off);
    return (Base *)((GetFn)e->f)(SELFP(o, e));
}

/* Destrutor: desliga o efeito no ator do handle, destroi o componente auxiliar e chama a base (nomes sao hipoteses). */
void EffectFrozen_destroy(Self *self, s32 flags)
{
    Handle *h = &self->h;

    self->vt = D_003B5388;
    {
        Base *c = vget(handle_target(h), 0x150);
        VEnt *e = VENT(c, 0x70);

        ((FloatArgFn)e->f)(SELFP(c, e), 1.0f);
    }
    {
        Base *c = vget(vget(handle_target(h), 0x120), 0x38);
        VEnt *e = VENT(c, 0x38);
        char *t = SELFP(c, e);

        ((AddFn)e->f)(t, handle_target(h), 8);
    }
    if (!self->f5C) {
        Base *a = vget(handle_target(h), 0x130);
        VEnt *e = VENT(a, 0x18);
        char *t = SELFP(a, e);
        Base *b = vget(handle_target(h), 0x130);
        VEnt *g = VENT(b, 0x20);

        ((IntArgFn)e->f)(t, ((IntFn)g->f)(SELFP(b, g)) & 0xFE);
    }
    {
        Base *m = vget(handle_target(h), 0x150);
        VEnt *e = VENT(m, 0x20);
        char *t = SELFP(m, e);
        Comp *r = ((FindFn)e->f)(t, EffectTakeExtraFireDamage_type());

        if (r) {
            VEnt *d = VENT(r, 0xA8);

            ((DtorFn)d->f)(SELFP(r, d), 3);
        }
    }
    FUN_001578b8(self->fC, 2);
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
