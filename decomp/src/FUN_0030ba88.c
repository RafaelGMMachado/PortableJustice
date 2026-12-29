#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;
typedef struct { void *p; } Handle;

typedef struct Self {
    s32 f0;
    s32 f4;
    VEnt *vt;
    s32 fC;
    s32 until;
    s32 f14;
    Handle owner;
    Handle target;
} Self;

typedef void *(*GetFn)(void *);
typedef void (*DtorFn)(void *, s32);

extern s32 D_003F736C;

extern Base *handle_target(Handle *);
extern s64 actor_get_flags(Base *);
extern void FUN_002994d8(void *, void *, s32);
#ifdef __mips__
extern void FUN_00163408(void *, void *, f32, f32, u32, s32, void *, s32 *, void *);
#else
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, void *, s32 *, void *);
#endif

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define SELFP(o, e) ((char *)(o) + (e)->d)

static inline void *vpos(Base *o)
{
    VEnt *e = VENT(o, 0x8);
    return ((GetFn)e->f)(SELFP(o, e));
}

static inline void destroy(Self *self)
{
    if (self) {
        VEnt *e = VENT(self, 0xA8);

        ((DtorFn)e->f)(SELFP(self, e), 3);
    }
}

/* Efeito que segue o alvo: dano a cada 10 quadros e golpe final quando expira (nomes sao hipoteses). */
s32 boss_EffectPersistantLightningBolt_v2(Self *self)
{
    Handle *h = &self->target;
    Handle *own;
    s32 type;

    if (!h->p || (actor_get_flags(handle_target(h)) & 0x800000))
        destroy(self);
    if (actor_get_flags(handle_target(h)) & ((s64)0x8000 << 23)) {
        s8 *st = (s8 *)handle_target(h) + 0x58;

        if (st[0] != 1 && st[1] != 1)
            st[1] = 4;
    }
    own = &self->owner;
    {
        void *from = vpos(handle_target(own));

        FUN_002994d8(from, vpos(handle_target(h)), 1);
    }
    type = 1;
    if (D_003F736C % 10 == 0) {
        Base *t = handle_target(h);

#ifdef __mips__
        FUN_00163408(t, handle_target(own), 10.0f, 10.0f, 0x40, 0, 0, &type, 0);
#else
        FUN_00163408(10.0f, 10.0f, t, handle_target(own), 0x40, 0, 0, &type, 0);
#endif
    }
    if (D_003F736C > self->until) {
        Base *t = handle_target(h);

#ifdef __mips__
        FUN_00163408(t, handle_target(own), 1.0f, 1.0f, 0x2000000, 0, 0, 0, 0);
#else
        FUN_00163408(1.0f, 1.0f, t, handle_target(own), 0x2000000, 0, 0, 0, 0);
#endif
        destroy(self);
        return 0;
    }
    return 1;
}
