/* FUN_0025ca08: comando de script: lê marcas do alvo do ator. Nomes são hipóteses. */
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
typedef s32 (*IntFn)(void *);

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

static inline s32 vgeti(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((IntFn)e->f)((char *)o + e->d);
}

s32 FUN_0025ca08(void *ctx, s32 *args)
{
    Handle h;
    s32 r;

    handle_open(&h, args[1]);
    r = 0;
    if (h.p != 0) {
        r = vgeti(target_of(&h), 17);
    }
    return r;
}
