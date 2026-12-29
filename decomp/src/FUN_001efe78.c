/* FUN_001efe78: Power::EffectFlashEvade, atualização por quadro: mira no alvo e roda o estado. Nomes são hipóteses. */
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

extern char D_003D9AE8[];

extern void *handle_target(Handle *);

extern void debug_print(s32, char *, ...);

extern void FUN_001efc80(Evade *);

extern void FUN_001eea90(Evade *);

extern void FUN_001ef608(Evade *);

extern void FUN_001ef6a0(Evade *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline V3 *o_pos(void *o)
{
    VE *e = VENT(o, 0x8);
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

/* O handle ainda aponta para um objeto vivo? */
static inline s32 h_ok(Handle *h)
{
    s32 r = 0;
    if (h->p)
        r = h->p->obj != 0;
    return r;
}

static inline void destroy(Evade *self)
{
    if (self) {
        VE *e = VENT(&self->vt, 0xA8);
        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

s32 Power_EffectFlashEvade_v2(Evade *self)
{
    if (h_ok(&self->target)) {
        void *o = handle_target(&self->owner);
        VE *e = VENT(o, 0x180);
        char *p = (char *)o + e->d;

        V3 pos = *o_pos(handle_target(&self->target));

        ((void (*)(void *, s32, V3 *))e->f)(p, 0, &pos);
    }
    switch (self->state) {
    case 0:
        FUN_001efc80(self);
        break;
    case 1:
        FUN_001eea90(self);
        break;
    case 2:
        FUN_001ef608(self);
        break;
    case 3:
        FUN_001ef6a0(self);
        break;
    default:
        debug_print(2, D_003D9AE8);
        destroy(self);
        return 0;
    }
    return 1;
}
