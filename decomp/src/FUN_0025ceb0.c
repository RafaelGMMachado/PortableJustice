/* FUN_0025ceb0: comando de script: procura o melhor alvo para o ator. Nomes são hipóteses. */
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

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern void FUN_00253dd0(Obj *o, u8 mode, u16 flags, s64 *mask, s64 *filter);
extern Obj *FUN_00253f68(Obj *o, s16 flags, s64 mask, s64 filter);
extern Obj *FUN_00253db8(Obj *o);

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

Obj *FUN_0025ceb0(void *ctx, s32 *args)
{
    Handle h;
    s64 mask;
    s64 filter;
    Obj *r;

    handle_open(&h, args[1]);
    r = 0;
    if (h.p != 0) {
        mask = 0;
        filter = 0;
        FUN_00253dd0(FUN_00393d48(&h), (u8)args[2], (u16)args[3], &mask, &filter);
        r = FUN_00253f68(FUN_00393d48(&h), (s16)args[3], mask, filter);
    }
    return FUN_00253db8(r);
}
