/* FUN_0025cb20: comando de script: entrega um texto ao alvo do ator. Nomes são hipóteses. */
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
} __attribute__((aligned(16))) Handle;

typedef Obj *(*GetFn)(void *);
typedef void (*PtrFn)(void *, void *);
typedef struct Str {
    char s[0x110];
} __attribute__((aligned(16))) Str;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern void FUN_0019d198(Str *s, void *ctx, s32 id);
extern char *FUN_0019d248(Str *s);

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

s32 FUN_0025cb20(void *ctx, s32 *args)
{
    Handle h;
    Str name;

    handle_open(&h, args[1]);
    if (h.p != 0) {
        Obj *o;
        VEnt *e;
        char *self;

        FUN_0019d198(&name, ctx, args[2]);
        o = target_of(&h);
        e = &o->vt[10];
        self = (char *)o + e->d;
        ((PtrFn)e->f)(self, FUN_0019d248(&name));
    }
    return 0;
}
