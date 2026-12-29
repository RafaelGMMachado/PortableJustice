/* Monta a mensagem de ataque, entrega ao alvo atual e aplica o efeito em quem atacou. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *(*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Msg {
    Obj *src;
    void *dst;
    void *handle;
    s32 fC;
    s32 f10;
} Msg;

extern void handle_set(void **, void *);
extern void GameObject_v26(Obj *, void *, void *);
extern void FUN_00394208(Msg *, s32);

static inline void msg_ctor(Msg *m, Obj *src, void *dst, void *ref)
{
    m->src = src;
    m->dst = dst;
    m->handle = 0;
    handle_set(&m->handle, ref);
    m->fC = 0;
    m->f10 = 1;
}

void boss_WMLeader_v26(Obj *self, void *dst, void *ref)
{
    Msg msg;
    VEnt *e;
    Obj *o;
    VEnt *f;

    msg_ctor(&msg, self, dst, ref);
    e = &self->vt[42];
    o = (Obj *)e->fn((char *)self + e->delta);
    f = &o->vt[11];
    f->fn((char *)o + f->delta, &msg);
    GameObject_v26(self, dst, ref);
    FUN_00394208(&msg, 2);
}
