/* Maquina de estados de uma acao do ator: trata o pedido pendente em self->req e o devolve. Nomes
   sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void (*fn)();
} VEnt;

typedef struct State {
    char pad0[0xC];
    VEnt *vt;       /* 0x0C */
} State;

typedef struct Actor {
    char pad0[0x3DC];
    s32 busy;               /* 0x3DC */
    char pad3E0[0x1F4];
    s32 f5D4;               /* 0x5D4 */
    char pad5D8[0x154];
    State *states[22];      /* 0x72C */
    s32 state;              /* 0x784 */
    char pad788[4];
    s32 next;               /* 0x78C */
} Actor;

typedef struct Self {
    char pad0[0x6C];
    char f6C[0xD0];         /* 0x6C */
    Actor *actor;           /* 0x13C */
    char pad140[0x40];
    s32 req;                /* 0x180 */
    char f184[4];           /* 0x184 */
} Self;

extern void FUN_001df2f0(Self *, s32);
extern void StandardTarget_v10(void *, void *);

static inline s32 ne(s32 a, s32 b)
{
    return a != b;
}

static inline s32 can_act(Actor *a)
{
    s32 r = 0;

    if (ne(a->state, 6) && ne(a->state, 0xA)) {
        r = a->busy == 0;
    }
    return r;
}

static inline void request(Actor *a, s32 kind)
{
    State *s = a->states[a->state];
    VEnt *e = &s->vt[5];

    if (((s32 (*)(void *, s32))e->fn)((char *)s + e->d, kind)) {
        a->next = kind;
    }
}

s32 FUN_001e3478(Self *self)
{
    s32 r;

    switch (self->req) {
    case 1:
        if (can_act(self->actor)) {
            asm("" : : : "memory"); /* o jogo rele self->actor depois do teste */
            request(self->actor, 6);
            self->actor->f5D4 = 0;
        }
        break;
    case 5:
        if (can_act(self->actor)) {
            FUN_001df2f0(self, 7);
            request(self->actor, 6);
            self->actor->f5D4 = 0;
        }
        break;
    case 2:
        if (can_act(self->actor)) {
            asm("" : : : "memory"); /* o jogo rele self->actor depois do teste */
            request(self->actor, 6);
            self->actor->f5D4 = 0;
            FUN_001df2f0(self, 5);
        }
        break;
    case 3:
        StandardTarget_v10(self->f6C, self->f184);
        FUN_001df2f0(self, 4);
        break;
    case 4:
        FUN_001df2f0(self, 3);
        break;
    }
    r = self->req;
    self->req = 0;
    return r;
}
