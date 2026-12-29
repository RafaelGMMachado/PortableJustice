#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;
typedef struct { f32 x, y, z; } V3;
typedef struct { void *p; } Handle;

typedef struct {
    VEnt *vt;
    u8 pad4[0x58];
    Handle owner;
} Attacker;

typedef struct { s32 f0; s32 f4; f32 f8; } Stats;

typedef struct {
    s32 f0;
    Stats *stats;
    s32 flags;
    u8 padC[8];
    f32 f14;
    f32 f18;
} Def;

typedef V3 *(*GetPosFn)(void *);
typedef void *(*GetFn)(void *);
typedef s32 (*IntFn)(void *);

asm(".extern D_003F9828, 4");

extern char D_003E4608[];
extern char *D_003F9828;
extern char D_003E4748[];

extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);
extern void *handle_target(Handle *);
extern void handle_set(Handle *, void *);
extern void list_free_all(Handle *);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, s32, s32, s32);
extern void FUN_001acd30(void *, void *, char *);
extern void FUN_001ad6f8(V3 *, s32, s32, void *, s32, u32, f32);
extern s64 actor_get_flags(void *);
extern void FUN_0011dd38(void *, f32, s32, void *, s32, s32, s32);

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define SELFP(o, e) ((char *)(o) + (e)->d)

static inline V3 *vpos(void *p)
{
    Base *o = p;
    VEnt *e = VENT(o, 0x8);
    return ((GetPosFn)e->f)(SELFP(o, e));
}

static inline void *vptr(void *p, s32 off)
{
    Base *o = p;
    VEnt *e = VENT(o, off);
    return ((GetFn)e->f)(SELFP(o, e));
}

static inline s32 vint(void *p, s32 off)
{
    Base *o = p;
    VEnt *e = VENT(o, off);
    return ((IntFn)e->f)(SELFP(o, e));
}

/* Acerto de um ataque: efeito no atacante, dano, aviso e, sem a flag, empurrao na vitima (nomes sao hipoteses). */
void ShockArrowEffect_v6(Def *self, Attacker *attacker, Base *victim, s32 a, s32 b)
{
    union { V3 pos; Handle h; } u;
    void *owner;
    void *anim = lump_get_entry(D_003E4608, D_003F9828, 1);

    u.pos = *vpos(attacker);
    FUN_001a4640(anim, &u.pos, 1.0f);
    u.h.p = 0;
    handle_set(&u.h, handle_target(&attacker->owner));
    owner = handle_target(&u.h);
    list_free_all(&u.h);
    FUN_00163408(self->stats->f8, self->stats->f8, victim, attacker, (self->flags & 0x100) ? 0x4000800 : 0x4000000, 0, a, b, 0);
    FUN_001acd30(victim, owner, D_003E4748);
    {
        V3 *p = vpos(victim);
        void *v = vptr(victim, 0x58);
        s32 w = vint(victim, 0x68);

        FUN_001ad6f8(p, 6, 1, v, w, 0, 10.0f);
    }
    if (!(actor_get_flags(victim) & ((s64)0x8000 << 18)))
        FUN_0011dd38(victim, self->f18 * (1.0f / 60.0f), (s32)(self->f14 * 60.0f), owner, 0xFF, 0x64, 0x78);
}
