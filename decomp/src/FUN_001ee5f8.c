/* FUN_001ee5f8: Power::EffectFlashEvade::EffectFlashEvade. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8A74, 4");

typedef struct V3 { f32 x, y, z; } V3;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* Nó de controle do handle; obj é nulo quando o objeto já morreu. */
typedef struct Node { s32 f0, f4, f8; void *obj; } Node;

typedef struct Handle { Node *p; } Handle;

typedef struct StrRef { char *p; } StrRef;

/* Ator: objeto polimórfico com a vtable em +0. */
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x28];
    char *name;             /* 0x02C */
    char p030[0x78];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260: pacotes de recursos */
    char p264[0x104];
    s32 player;             /* 0x368 */
} Actor;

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

typedef struct V3i { s32 a, b, c; } V3i;

typedef void *(*PFP)(void *);

extern char D_003B8608[];

extern StrRef D_003F8A74;

extern void *handle_target(Handle *);

extern void handle_set(Handle *, void *);

extern void Effect_construct(Evade *, void *);

extern void *lump_get_entry(void *, char *, s32);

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

static inline void h_init(Handle *h, void *src)
{
    h->p = 0;
    handle_set(h, src);
}

static inline void v3i_clear(V3i *v)
{
    v->a = 0;
    v->b = 0;
    v->c = 0;
}

Evade *Power_EffectFlashEvade_construct(Evade *self, Actor *owner, void *target, s32 unused, s32 end, f32 damage)
{
    Effect_construct(self, owner);
    self->vt = D_003B8608;
    h_init(&self->target, target);
    self->end = end;
    self->timer = 0;
    self->state = 0;
    v3i_clear((V3i *)&self->from);
    v3i_clear((V3i *)&self->to);
    self->damage = damage;
    self->sound = lump_get_entry(owner->names[0], D_003F8A74.p, 1);
    if (self->target.p) {
        void *o = vcall(handle_target(&self->target), 0x120);
        VE *e = VENT(o, 0x28);
        char *p = (char *)o + e->d;

        ((void (*)(void *, s32))e->f)(p, vint(vcall(handle_target(&self->target), 0x120), 0x30) | 1);
    }
    self->lastSound = 0;
    return self;
}
