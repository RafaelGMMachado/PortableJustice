/* FUN_0025c368: comando ActorTargetGet: devolve o alvo do ator. Nomes são hipóteses. */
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

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern void *handle_target(void *h);
extern char *FUN_00253db8(char *p);
extern void debug_print(s32 level, const char *fmt, ...);
extern const char D_003E1A78[];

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

char *FUN_0025c368(void *ctx, s32 *args)
{
    Handle h;
    char *r = 0;

    handle_open(&h, args[1]);
    if (h.p != 0) {
        r = FUN_00253db8(handle_target(vget(target_of(&h), 6)));
    }
    debug_print(0x80000000, D_003E1A78, args[1], r);
    return r;
}
