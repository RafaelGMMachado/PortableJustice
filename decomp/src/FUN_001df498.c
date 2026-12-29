#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;
typedef struct { s32 f0; s32 f4; VEnt *vt; } Comp;
typedef struct { f32 x, y, z; } V3;

typedef struct Actor {
    VEnt *vt;
    u8 pad4[0x1B0];
    void *h1B4;
    u8 pad1B8[0x2E4];
    void *f49C;
} Actor;

typedef struct Self {
    u8 pad0[0x13C];
    Actor *actor;
    Base *other;
} Self;

typedef void *(*GetFn)(void *);
typedef Comp *(*FindFn)(void *, void *);
typedef void (*DtorFn)(void *, s32);
typedef V3 *(*GetPosFn)(void *);
typedef void (*SetPosFn)(void *, V3 *);

extern struct { s32 n; } D_003FABF0;

extern void *EffectAffectDamage_type(void);
extern void FUN_001cd5e8(Actor *);
extern s64 actor_get_flags(Actor *);
extern void FUN_00188fd0(Actor *, s64);
extern void list_free_all(void *);
extern s32 FUN_001c5090(V3 *, f32);
extern V3 FUN_00182c38(BYREF(V3), s32, s32, s8 *, s32);
extern void FUN_00112e30(void *);
extern void FUN_0012d858(Actor *, s32, s32);

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define SELFP(o, e) ((char *)(o) + (e)->d)

static inline Base *vget(Base *o, s32 off)
{
    VEnt *e = VENT(o, off);
    return (Base *)((GetFn)e->f)(SELFP(o, e));
}

static inline V3 *vpos(Base *o)
{
    VEnt *e = VENT(o, 0x8);
    return ((GetPosFn)e->f)(SELFP(o, e));
}

/* Com 2 jogadores, reposiciona o ator (perto do outro) e o reativa (nomes sao hipoteses). */
void StandardPlayerBot_v3(Self *self)
{
    V3 pos;
    s8 ok[4];
    V3 dst, tmp;
    VEnt *e;

    if (self->actor) {
        {
            Base *m = vget((Base *)self->actor, 0x150);
            VEnt *f = VENT(m, 0x20);
            char *t = SELFP(m, f);
            Comp *r = ((FindFn)f->f)(t, EffectAffectDamage_type());

            if (r) {
                VEnt *d = VENT(r, 0xA8);

                ((DtorFn)d->f)(SELFP(r, d), 3);
            }
        }
        FUN_001cd5e8(self->actor);
        FUN_00188fd0(self->actor, actor_get_flags(self->actor) & ~0x200);
        list_free_all(&self->actor->h1B4);
        pos = *vpos((Base *)self->actor);
        if (D_003FABF0.n == 2 && FUN_001c5090(&pos, -60.0f)) {
            V3 *r = &dst;

            tmp = *vpos(self->other);
            dst = FUN_00182c38(BYREF_ARG(tmp), 0xC8, 0x18, ok, 0);
            if (!ok[0])
                *r = *vpos(self->other);
            e = VENT(self->actor, 0x10);
            ((SetPosFn)e->f)(SELFP(self->actor, e), r);
            if (self->actor->f49C)
                FUN_00112e30(self->actor->f49C);
            FUN_00188fd0(self->actor, actor_get_flags(self->actor) & ~0x200);
            FUN_0012d858(self->actor, 0x3C, 1);
        }
    }
}
