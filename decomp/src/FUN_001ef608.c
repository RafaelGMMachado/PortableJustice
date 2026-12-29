/* FUN_001ef608: Power::EffectFlashEvade, estado 2: espera o fim do efeito ou a interrupção pelo jogador. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* Nó de controle do handle; obj é nulo quando o objeto já morreu. */
typedef struct Node { s32 f0, f4, f8; void *obj; } Node;

typedef struct Handle { Node *p; } Handle;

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

extern s32 D_003F736C;

extern void *handle_target(Handle *);

extern void FUN_00106dc0(void *);

extern s32 FUN_001ee8a0(Evade *);

extern void FUN_001ef608(Evade *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void destroy(Evade *self)
{
    if (self) {
        VE *e = VENT(&self->vt, 0xA8);
        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

void FUN_001ef608(Evade *self)
{
    if (self->end == D_003F736C) {
        destroy(self);
    } else if (FUN_001ee8a0(self)) {
        FUN_00106dc0(((Actor *)handle_target(&self->owner))->pool);
        destroy(self);
    }
}
