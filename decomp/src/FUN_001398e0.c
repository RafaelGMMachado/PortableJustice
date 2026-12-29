/* FUN_001398e0: EffectScriptMsgHurt, recebe o aviso de dano: acumula as flags e guarda o agressor.
 * Nomes sao hipoteses. */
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

typedef struct Msg {
    s32 f00;
    Handle who;          /* 0x04 */
    char p08[8];
    s32 flags;           /* 0x10 */
} Msg;

extern void *handle_target(Handle *);
extern void handle_set(Handle *, void *);
extern s64 actor_get_flags(void *);
extern void FUN_00181ce8(void *);

static inline s32 handle_valid(Handle *h)
{
    return h->ref != 0 && h->ref->ptr != 0;
}

void EffectScriptMsgHurt_v3(Self *self, Msg *msg)
{
    s32 flags = msg->flags;

    self->flags |= flags;
    if (handle_valid(&msg->who))
        handle_set(&self->who, handle_target(&msg->who));
    if (!(actor_get_flags(handle_target(&self->actor)) & 0x10))
        FUN_00181ce8(handle_target(&self->actor));
}
