/* FUN_0025c278: comando ActorTargetSet: define (ou limpa) o alvo do ator. Nomes são hipóteses. */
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
typedef void (*PtrFn)(void *, void *);

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern void debug_print(s32 level, const char *fmt, ...);
extern const char D_003E1A58[];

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

static inline void vsetp(Obj *o, s32 n, void *v)
{
    VEnt *e = &o->vt[n];
    ((PtrFn)e->f)((char *)o + e->d, v);
}

s32 FUN_0025c278(void *ctx, s32 *args)
{
    struct {
        Handle h;
        Handle t;
    } v;

    handle_open(&v.h, args[1]);
    if (v.h.p != 0) {
        Obj *o;

        handle_open(&v.t, args[2]);
        o = target_of(&v.h);
        if (v.t.p != 0) {
            vsetp(o, 5, v.t.p);
        } else {
            vsetp(o, 5, 0);
        }
    }
    debug_print(0x80000000, D_003E1A58, args[1], args[2], args[3]);
    return 0;
}
