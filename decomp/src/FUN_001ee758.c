/* FUN_001ee758: Power::EffectFlashEvade::~EffectFlashEvade. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* Nó de controle do handle; obj é nulo quando o objeto já morreu. */
typedef struct Node { s32 f0, f4, f8; void *obj; } Node;

typedef struct Handle { Node *p; } Handle;

/* Power::EffectFlashEvade */
typedef struct Evade {
    s32 f00;
    Handle owner;           /* 0x04 */
    void *vt;               /* 0x08 */
    s32 f0C;
    Handle target;          /* 0x10 */
    s32 end;                /* 0x14: quadro em que acaba */
    s32 timer;              /* 0x18: quadro em que a animação acaba */
    s32 state;              /* 0x1C */
    V3 from;                /* 0x20 */
    V3 to;                  /* 0x2C */
    void *sound;            /* 0x38 */
    f32 damage;             /* 0x3C */
    s32 lastSound;          /* 0x40: quadro do último som de passo */
} Evade;

typedef void *(*PFP)(void *);

extern char D_003B8608[];

extern void *handle_target(Handle *);

extern void list_free_all(Handle *);

extern void Effect_destroy(Evade *, s32);

extern void FUN_0017b3b0(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void *vcall(void *o, s32 off)
{
    VE *e = VENT(o, off);
    return ((PFP)e->f)((char *)o + e->d);
}

static inline s32 vint(void *o, s32 off)
{
    VE *e = VENT(o, off);
    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}

void Power_EffectFlashEvade_destroy(Evade *self, s32 flags)
{
    Handle *h = &self->target;

    self->vt = D_003B8608;
    if (self->target.p) {
        void *o = vcall(handle_target(h), 0x120);
        VE *e = VENT(o, 0x28);
        char *p = (char *)o + e->d;

        ((void (*)(void *, s32))e->f)(p, vint(vcall(handle_target(h), 0x120), 0x30) & ~1);
    }
    list_free_all(h);
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
