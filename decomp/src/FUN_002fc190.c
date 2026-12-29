#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;
typedef struct { f32 x, y, z; } V3;

typedef struct Self {
    VEnt *vt;
    u8 pad4[0xC0];
    VEnt *sub_vt;
    u8 padC8[0x1C8];
    u64 mode : 2;
    u64 state : 16;
} Self;

typedef Base *(*GetFn)(void *);
typedef V3 (*PosFn)(void *);
typedef f32 (*FloatFn)(void *);
typedef void (*MoveFn)(void *, void *, V3 *);
typedef void *(*PoolFn)(void *);
typedef V3 *(*GetPosFn)(void *);

extern char D_003E9338[];
extern char D_003E9368[];

extern s32 FUN_00186828(Self *, V3 *, Self *, s32, void **, s32);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, void *, void *, void *);
extern void FUN_00155c80(BYREF(V3), f32, void *, void *, void *, s32);
extern void FUN_00182110(Self *);

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define SELFP(o, e) ((char *)(o) + (e)->d)

static inline Base *comp(Self *self)
{
    VEnt *e = VENT(self, 0x118);
    return ((GetFn)e->f)(SELFP(self, e));
}

/* Atualizacao de projetil: move, testa colisao (FUN_00186828) e aplica efeito ou dano (nomes sao hipoteses). */
void FUN_002fc190(Self *self)
{
    V3 p, tmp;
    void *hit;
    s32 flags;
    VEnt *e;
    Base *c;

    c = comp(self);
    e = VENT(c, 0x28);
    p = ((PosFn)e->f)(SELFP(c, e));
    c = comp(self);
    e = VENT(c, 0x48);
    p.z += ((FloatFn)e->f)(SELFP(c, e));
    hit = 0;
    flags = FUN_00186828(self, &p, self, 0, &hit, 0);
    c = comp(self);
    e = VENT(c, 0x30);
    ((MoveFn)e->f)(SELFP(c, e), self, &p);
    if (flags & 4) {
        void *anim = lump_get_entry(D_003E9338, D_003E9368, 1);
        VEnt **sub = &self->sub_vt;

        e = (VEnt *)((char *)*sub + 0x58);
        FUN_00106a88(0.05f, ((PoolFn)e->f)((char *)sub + e->d), anim, 0x806);
        self->mode = 1;
        self->state = 1;
    } else if (flags & 3) {
        if (hit)
            FUN_00163408(50.0f, 50.0f, hit, self, 0x8000000, 0, 0, 0, 0);
        e = VENT(self, 0x8);
        tmp = *((GetPosFn)e->f)(SELFP(self, e));
        FUN_00155c80(BYREF_ARG(tmp), 2.0f, 0, 0, 0, 0);
        FUN_00182110(self);
    }
}
