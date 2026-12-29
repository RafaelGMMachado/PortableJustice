/* Destrutor do SpellBlowBackBreath: tira o empurrão do parceiro, desliga o efeito preso ao dono e o som.
 * Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8AB0, 4");

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Ctrl {
    char p000[0x390];
    V3 push;                /* 0x390 */
} Ctrl;

typedef struct Owner {
    VE *vt;                 /* 0x000 */
    char p004[0x25C];
    void **names;           /* 0x260 */
    char p264[0x178];
    s32 x3DC;               /* 0x3DC */
    char p3E0[0xBC];
    Ctrl *ctrl;             /* 0x49C */
} Owner;

typedef struct Breath {
    char p00[0x10];
    Owner *owner;           /* 0x10 */
    char p14[0x18];
    char *vt;               /* 0x2C */
    Owner *actor;           /* 0x30 */
    char p34[0x50];
    s32 snd;                /* 0x84 */
} Breath;

typedef struct Comp { VE *vt; } Comp;

extern char D_003B8F00[];
extern V3 D_004D5838;
extern struct { char *s; } D_003F8AB0;

extern void *EffectFootShuffle_type(void);
extern void FUN_00137490(void *);
extern void FUN_001a4038(s32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void Spell_destroy(Breath *, s32);
extern void FUN_0017b3b0(Breath *);

static inline Comp *o_comp(Owner *o)
{
    return ((Comp *(*)(void *))o->vt[42].f)((char *)o + o->vt[42].d);
}

static inline void *comp_query(Comp *c)
{
    VE *e = &c->vt[4];
    char *p = (char *)c + e->d;

    return ((void *(*)(void *, void *))e->f)(p, EffectFootShuffle_type());
}

void SpellBlowBackBreath_destroy(Breath *self, s32 flags)
{
    void *x;

    self->vt = D_003B8F00;
    if (!self->owner->x3DC && self->owner->ctrl)
        self->owner->ctrl->push = D_004D5838;
    x = comp_query(o_comp(self->actor));
    if (x)
        FUN_00137490(x);
    FUN_001a4038(self->snd);
    self->snd = -1;
    FUN_001a43f8(lump_get_entry(self->owner->names[0], D_003F8AB0.s, 1), self->owner, 1.0f);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
