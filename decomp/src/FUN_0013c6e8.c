#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;
typedef struct { f32 x, y, z; } V3;
typedef struct { void *p; } Handle;

typedef struct Self {
    s32 f0;
    Handle h;
    VEnt *vt;
    u8 padC[0x6C];
    s32 f78;
} Self;

typedef struct {
    s32 f0;
    s32 f4;
    f32 damage;
    s32 fC;
    s32 flags;
} Msg;

typedef void *(*GetFn)(void *);
typedef f32 (*FloatFn)(void *);
typedef V3 *(*GetPosFn)(void *);
typedef void (*DtorFn)(void *, s32);

extern char D_003CB030[];
extern char D_003CB040[];

extern Base *handle_target(Handle *);
extern s64 actor_get_flags(Base *);
extern f32 FUN_00166388(void);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);
extern void FUN_0011ba58(Base *, s32);

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define SELFP(o, e) ((char *)(o) + (e)->d)

static inline Base *vget(Base *o, s32 off)
{
    VEnt *e = VENT(o, off);
    return (Base *)((GetFn)e->f)(SELFP(o, e));
}

static inline f32 vfloat(Base *o, s32 off)
{
    VEnt *e = VENT(o, off);
    return ((FloatFn)e->f)(SELFP(o, e));
}

static inline V3 *vpos(Base *o)
{
    VEnt *e = VENT(o, 0x8);
    return ((GetPosFn)e->f)(SELFP(o, e));
}

/* Ajusta o dano da mensagem, toca o efeito na posicao do ator e se destroi (nomes sao hipoteses). */
void EffectIceCube_v3(Self *self, Msg *msg)
{
    Handle *h = &self->h;

    if (actor_get_flags(handle_target(h)) & ((s64)0x9000 << 23)) {
        if (msg->flags & 0x2000000)
            msg->damage = vfloat(vget(handle_target(h), 0x148), 0x48) * 0.25f;
        else
            msg->damage = vfloat(vget(handle_target(h), 0x148), 0x48) * 0.1f;
        msg->flags |= 0x10000;
    } else {
        f32 v = vfloat(vget(handle_target(h), 0x148), 0x48);

        msg->damage = v / FUN_00166388() + 10.0f;
    }
    {
        void *anim = lump_get_entry(D_003CB030, D_003CB040, 1);
        V3 pos = *vpos(handle_target(h));

        FUN_001a4640(anim, &pos, 1.0f);
    }
    FUN_0011ba58(handle_target(h), 0x1E);
    self->f78 = -1;
    if (self) {
        VEnt *e = VENT(self, 0xA8);

        ((DtorFn)e->f)(SELFP(self, e), 3);
    }
}
