#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    /* 0x00 */ s16 delta;
    /* 0x02 */ s16 pad;
    /* 0x04 */ void *(*fn)();
} VEnt;

/* Objeto do jogo: vptr em +0 e nome em +0x2C. */
typedef struct Obj {
    /* 0x00 */ VEnt *vt;
    /* 0x04 */ u8 pad04[0x2C - 0x04];
    /* 0x2C */ char *name;
} Obj;

/* Componente: tipo em +0x10 e vptr em +8. */
typedef struct Comp {
    /* 0x00 */ s32 f0;
    /* 0x04 */ s32 f4;
    /* 0x08 */ VEnt *vt;
    /* 0x0C */ s32 fC;
    /* 0x10 */ s32 kind;
} Comp;

/* Handle de objeto: so o ponteiro. */
typedef struct Handle { Obj *p; } Handle;

extern void FUN_00393d30(Handle *, s32);
extern char D_006C7400[];
extern void *EffectSteadyParticleStream_type(void);

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

/* get() inline do handle: devolve o objeto nulo quando vazio. */
static inline Obj *h_get(Handle *h)
{
    if (h->p)
        return h->p;
    return (Obj *)D_006C7400;
}

/* Procura no gerente de componentes (metodo 42) o do tipo pedido (metodo 4). */
static inline Comp *find_comp(Obj *o)
{
    VEnt *e = &o->vt[42];
    Obj *m = (Obj *)e->fn((char *)o + e->delta);
    VEnt *f = &m->vt[4];
    char *self = (char *)m + f->delta;

    return (Comp *)f->fn(self, EffectSteadyParticleStream_type());
}

/* delete pelo destrutor virtual (metodo 21). */
static inline void comp_delete(Comp *c)
{
    VEnt *e = &c->vt[21];

    e->fn((char *)c + e->delta, 3);
}

/* Comando de script: remove do objeto o efeito de numero args[2]. */
s32 FUN_00263488(void *vm, s32 *args)
{
    Handle h;
    Obj *o;
    Comp *c;

    h_init(&h, args[1]);
    o = h_get(&h);
    if (o != 0) {
        switch (args[2]) {
        case 1:
        case 13:
            c = find_comp(o);
            if (c != 0 && c->kind == 0)
                comp_delete(c);
            break;
        case 4:
            c = find_comp(o);
            if (c != 0 && c->kind == 1)
                comp_delete(c);
            break;
        case 5:
            c = find_comp(o);
            if (c != 0 && c->kind == 2)
                comp_delete(c);
            break;
        case 6:
            c = find_comp(o);
            if (c != 0 && c->kind == 3)
                comp_delete(c);
            break;
        case 10:
            c = find_comp(o);
            if (c != 0 && c->kind == 0)
                comp_delete(c);
            break;
        }
    }
    return 0;
}
