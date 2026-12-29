/* FUN_0025c0a0: comando de script: repassa o ator e um valor a um componente dele. Nomes são hipóteses. */
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    s16 d;
    s16 i;
    void *f;
} VEnt;
/* Objeto polimórfico: ator do handle ou um componente dele. */
typedef struct Obj {
    VEnt *vt;       /* 0x00 */
    u8 pad04[0x28];
    char *name;     /* 0x2C */
} Obj;
typedef struct Handle {
    Obj *p;
} Handle;

typedef Obj *(*GetFn)(void *);
typedef void (*ActFn)(void *, Obj *, s32);

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);

/* Construtor do handle: zera e resolve o id. */
static inline void handle_open(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((GetFn)e->f)((char *)o + e->d);
}

s32 FUN_0025c0a0(void *ctx, s32 *args)
{
    Handle h;

    handle_open(&h, args[1]);
    if (h.p != 0) {
        Obj *o = vget(vget(FUN_00393d48(&h), 36), 7);
        VEnt *e = &o->vt[7];
        char *self = (char *)o + e->d;

        ((ActFn)e->f)(self, FUN_00393d48(&h), args[2]);
    }
    return 0;
}
