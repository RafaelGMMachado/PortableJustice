/* FUN_0025cf40: comando de script: lê um valor de um componente do ator e registra. Nomes são hipóteses. */
#include "../include/function_names.h"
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
extern void debug_print(s32 level, const char *fmt, ...);
extern const char D_003E1B48[];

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

static inline s32 vgeti(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((IntFn)e->f)((char *)o + e->d);
}

s32 FUN_0025cf40(void *ctx, s32 *args)
{
    Handle h;
    s32 r = 0;

    handle_open(&h, args[1]);
    if (h.p != 0) {
        r = vgeti(vget(vget(FUN_00393d48(&h), 36), 12), 3);
    }
    debug_print(0x80000000, D_003E1B48, r);
    return r;
}
