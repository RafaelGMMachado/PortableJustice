/* FUN_0025c518: comando de script: ajusta o alvo do ator com marcas opcionais. Nomes são hipóteses. */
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
typedef void (*SetFn)(void *, s32);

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

/* Componente de alvo do ator. */
static inline Obj *target_of(Handle *h)
{
    return vget(vget(vget(FUN_00393d48(h), 36), 9), 6);
}

static inline void vset(Obj *o, s32 n, s32 v)
{
    VEnt *e = &o->vt[n];
    ((SetFn)e->f)((char *)o + e->d, v);
}

s32 FUN_0025c518(void *ctx, s32 *args)
{
    Handle h;

    handle_open(&h, args[1]);
    if (h.p != 0) {
        s32 v = args[2];
        s32 a = args[3];
        s32 b = args[4];
        Obj *o;

        if (a == 0) {
            a = 2;
        }
        if (b == 0) {
            b = 2;
        }
        o = target_of(&h);
        vset(o, 12, v);
        vset(o, 14, (u16)a);
        vset(o, 16, (u16)b);
    }
    return 0;
}
