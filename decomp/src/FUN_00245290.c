/* FUN_00245290: destrutor de SpellBCMartial; devolve a velocidade 1.0 à animação do dono. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VE { s16 d; s16 pad; void *f; };
#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
typedef void *(*PFP)(void *);
typedef void (*PFVF)(void *, f32);

typedef struct SpellBCMartial {
    /* 0x00 */ char p0[0x10];
    /* 0x10 */ void *owner;
    /* 0x14 */ char p14[0x18];
    /* 0x2C */ char *vt;
} SpellBCMartial;

extern char D_003BB7F8[];
extern void Spell_destroy(void *, s32);
extern void FUN_0017b3b0(void *);

static inline void *get_anim(void *o)
{
    struct VE *e = VENT(o, 0x150);
    return ((PFP)e->f)((char *)o + e->d);
}

static inline void set_speed(void *o, f32 v)
{
    struct VE *e = VENT(o, 0x70);
    ((PFVF)e->f)((char *)o + e->d, v);
}

void SpellBCMartial_destroy(SpellBCMartial *self, s32 flags)
{
    self->vt = D_003BB7F8;
    set_speed(get_anim(self->owner), 1.0f);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
