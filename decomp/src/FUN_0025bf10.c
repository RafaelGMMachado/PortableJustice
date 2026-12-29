/* FUN_0025bf10: comando de script: entrega uma ação vazia ao componente 7 da parte 36. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { char *p; } __attribute__((aligned(16))) Handle;
/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Obj {
    VEnt *vt;
    char pad04[0x28];
    char *name;     /* 0x2C */
} Obj;

typedef Obj *(*PFO)(void *);

/* ActionFunction: base (FUN_0019d000/FUN_0019d028), vtable D_003B57F0 e campos próprios. */
typedef struct ActionFunction {
    s32 x0;
    s32 x4;         /* 0x7FFFFFFF = não achou */
    char *vt;       /* 0x08 */
    s16 xC;
    s16 xE;
    s8 kind;        /* 0x10 */
} __attribute__((aligned(16))) ActionFunction;
extern char D_003B57F0[];
extern void ScriptFunction_destroy(void *self, s32 flags);
typedef void (*PFS)(void *, ActionFunction *);

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern ActionFunction *ScriptFunction_construct_0019d000(ActionFunction *);

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFO)e->f)((char *)o + e->d);
}

static inline void act_none(ActionFunction *a)
{
    ScriptFunction_construct_0019d000(a);
    a->vt = D_003B57F0;
    a->xC = 0;
    a->xE = 0;
    a->kind = 0;
}

static inline void act_done(ActionFunction *a)
{
    a->vt = D_003B57F0;
    ScriptFunction_destroy(a, 2);
}

s32 FUN_0025bf10(void *ctx, s32 *args)
{
    s32 id = args[1];
    Handle h;
    ActionFunction act;

    h.p = 0;
    FUN_00393d30(&h, id);
    if (h.p != 0) {
        Obj *o = vget(vget(FUN_00393d48(&h), 36), 7);
        VEnt *e = &o->vt[9];
        char *self = (char *)o + e->d;
        ActionFunction *p;

        act_none(&act);
        p = &act;
        ((PFS)e->f)(self, p);
        act.vt = D_003B57F0;
        ScriptFunction_destroy(p, 2);
    }
    return 0;
}
