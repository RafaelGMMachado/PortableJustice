/* FUN_00267bd8: monta uma mensagem com handle, entrega a fila e ao objeto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj { u8 p0[0x2B0]; u8 queue[4]; } Obj;
typedef struct Handle { void *p; } Handle;
typedef struct Msg { Obj *from; s32 kind; Handle h; s32 extra; s32 type; } Msg;

extern void handle_set(Handle *, void *);
extern void StandardEffects_v11(void *, Msg *);
extern void FUN_00258ae8(Obj *, Msg *);
extern void FUN_00394208(Msg *, s32);

static inline void msg_init(Msg *m, Obj *from, s32 kind, void *target) {
    m->from = from;
    m->kind = kind;
    m->h.p = 0;
    handle_set(&m->h, target);
    m->type = 1;
    m->extra = 0;
}

void CritterActor_v26(Obj *self, s32 kind, void *target) {
    Msg msg;

    msg_init(&msg, self, kind, target);
    StandardEffects_v11(self->queue, &msg);
    FUN_00258ae8(self, &msg);
    FUN_00394208(&msg, 2);
}
