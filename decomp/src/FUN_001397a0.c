/* FUN_001397a0: EffectScriptMsgHurt, atualizacao por quadro: se houve dano, chama a funcao do script
 * com o ator, o agressor e se o dano tinha a flag 0x100. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Ref {
    char p00[0xC];
    void *ptr;           /* 0x0C */
} Ref;

typedef struct Handle {
    Ref *ref;
} Handle;

typedef struct Name {
    s32 f0;
    s32 hash;
} Name;

/* EffectScriptMsg*: chama uma funcao do script (Pawn) com argumentos empilhados */
typedef struct Self {
    s32 f00;
    Handle actor;        /* 0x04 */
    VEnt *vt;            /* 0x08 */
    Name func;           /* 0x0C */
    char p14[4];
    Handle who;          /* 0x18 */
    s32 flags;           /* 0x1C */
} Self;

extern void *handle_target(Handle *);
extern void handle_set(Handle *, void *);
extern void *FUN_00253da0(void *);
extern void *FUN_00253db8(void *);
extern void FUN_0019d108(Name *, s32);
extern s32 FUN_0019d150(Name *);

/* a celula do script (Pawn) tem 32 bits: o ponteiro do objeto e truncado aqui, num lugar so */
static inline void push_obj(Name *n, void *o)
{
    FUN_0019d108(n, (s32)(__SIZE_TYPE__)o);
}

/* delete self: destrutor virtual (vptr em +8) com 3 */
static inline void self_delete(Self *self)
{
    if (self) {
        VEnt *e = &self->vt[21];

        ((void (*)(void *, s32))e->fn)((char *)self + e->delta, 3);
    }
}

static inline s32 handle_valid(Handle *h)
{
    return h->ref != 0 && h->ref->ptr != 0;
}

s32 EffectScriptMsgHurt_v2(Self *self)
{
    Name *n = &self->func;

    if (n->hash == 0x7FFFFFFF) {
        self_delete(self);
    } else if (self->flags != 0 || handle_valid(&self->who)) {
        s32 one = 1; /* constante em variavel: o alvo a carrega antes do teste */
        s32 hit = 0;
        void *who = 0;

        if (self->flags & 0x100)
            hit = one;
        if (handle_valid(&self->who))
            who = handle_target(&self->who);
        push_obj(n, FUN_00253da0(handle_target(&self->actor)));
        push_obj(n, FUN_00253db8(who));
        FUN_0019d108(n, hit);
        FUN_0019d150(n);
        self->flags = 0;
        handle_set(&self->who, 0);
    }
    return 0;
}
