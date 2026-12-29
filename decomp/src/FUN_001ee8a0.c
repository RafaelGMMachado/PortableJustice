/* FUN_001ee8a0: Power::EffectFlashEvade: o jogador interrompeu o golpe? A regra depende do estado. Nomes são hipóteses. */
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

/* Estado do controle de um jogador. */
typedef struct Pad {
    char p00[0xC];
    u32 f0C, f10, f14;
    f32 x, y;               /* 0x18: direcional analógico */
} Pad;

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

extern char D_003D9AA0[];

extern u32 D_003FACE0[2];

extern u32 D_003FACE8[2];

extern u32 D_003FACF0[2];

extern u32 D_003FAD20[2];

extern void *handle_target(Handle *);

extern void debug_print(s32, char *, ...);

extern Pad *player_pad_input(s32);

extern s32 FUN_001ee8a0(Evade *);

static inline s32 pad_has(Pad *p, u32 mask)
{
    if ((p->f10 & mask) || (p->f0C & mask) || (p->f14 & mask))
        return 1;
    return 0;
}

s32 FUN_001ee8a0(Evade *self)
{
    Actor *o = handle_target(&self->owner);
    Pad *p = player_pad_input(o->player);

    switch (self->state) {
    case 0:
        return 0;
    case 1:
        if (p->x * p->x + p->y * p->y >= 0.01f)
            return 1;
        if (p->f10) {
            if (pad_has(p, D_003FAD20[o->player]))
                return 1;
            return (p->f10 & ~(D_003FACE0[o->player] | D_003FACE8[o->player])) != 0;
        }
        return 0;
    case 2:
        if (p->f10 || p->f14 || p->f0C)
            return 1;
        return 0;
    case 3:
        if (p->x * p->x + p->y * p->y >= 0.01f)
            return 1;
        if ((p->f10 & D_003FACF0[o->player]) || (p->f0C & D_003FACF0[o->player]) || (p->f14 & D_003FACF0[o->player]))
            return 1;
        return 0;
    default:
        debug_print(0x800, D_003D9AA0);
        return 1;
    }
}
