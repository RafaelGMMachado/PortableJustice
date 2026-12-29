/* FUN_0026a620 (Barrier): recebe dano: registra no log, tira a parte inteira da vida e destrói o objeto
 * quando ela acaba. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VE {
    s16 d;
    s16 pad;
    void *f;
} VE;

typedef struct Obj {
    VE *vt;
} Obj;

typedef struct Ref {
    char p0[0xC];
    void *obj;          /* 0x0C */
} Ref;

typedef struct Handle {
    Ref *p;
} Handle;

/* Evento de dano. */
typedef struct Ev {
    s32 f0;
    Handle from;        /* 0x04 */
    f32 force;          /* 0x08 */
} Ev;

extern char D_003E3178[];
extern s32 D_003F736C;
extern double lib_fptodp(f32);
extern void debug_print(s32, char *, ...);
extern void *handle_target(Handle *);
extern void FUN_00182110(void *);

#define VC(T, o, n) ({ Obj *o_ = (Obj *)(o); ((T (*)(void *))o_->vt[n].f)((char *)o_ + o_->vt[n].d); })

static inline s32 handle_ok(Handle *h)
{
    s32 r = 0;

    if (h->p)
        r = h->p->obj != 0;
    return r;
}

static inline void *handle_get(Handle *h)
{
    if (handle_ok(h))
        return handle_target(h);
    return 0;
}

void Barrier_v30(Obj *self, Ev *ev)
{
    f32 force;
    s32 whole;

    debug_print(0x800000, D_003E3178, D_003F736C, lib_fptodp(ev->force));
    force = ev->force;
    handle_get(&ev->from);
    whole = (s32)force;
    {
        Obj *o = VC(Obj *, self, 41);
        VE *e = &o->vt[10];
        char *t = (char *)o + e->d;
        f32 v = VC(f32, VC(Obj *, self, 41), 11);

        ((void (*)(void *, f32))e->f)(t, v - (f32)whole);
    }
    if (VC(f32, VC(Obj *, self, 41), 11) - force <= 0.0f)
        FUN_00182110(self);
}
