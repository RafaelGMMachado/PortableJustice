/* FUN_0025bd50: comando de script: procura uma função pelo nome no modelo do objeto e a entrega como ação. Nomes são hipóteses. */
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
typedef struct { char s[0x110]; } __attribute__((aligned(16))) Name;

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
typedef struct { s32 x0; s32 x4; s32 x8; } __attribute__((aligned(16))) Ret;
typedef void (*PFR)(Ret *, void *, char *);
typedef void (*PFS)(void *, ActionFunction *);

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern void debug_print(s32 level, char *fmt, ...);
extern void FUN_0019d198(Name *out, void *ctx, s32 id);
extern char *FUN_0019d248(Name *n);
extern char *FUN_0019d240(Name *n);
extern Obj *FUN_00380ef8(Obj *);
extern ActionFunction *ScriptFunction_construct_0019d028(ActionFunction *, Ret *);
extern char D_003E1A18[];

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFO)e->f)((char *)o + e->d);
}

static inline void act_init(ActionFunction *a, Ret *r, s32 kind)
{
    ScriptFunction_construct_0019d028(a, r);
    a->vt = D_003B57F0;
    a->xC = 0;
    a->xE = 0;
    a->kind = kind;
}

static inline void act_done(ActionFunction *a)
{
    a->vt = D_003B57F0;
    ScriptFunction_destroy(a, 2);
}

s32 FUN_0025bd50(void *ctx, s32 *args)
{
    Handle h;
    Name name;
    ActionFunction act;
    Ret ret;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    if (h.p != 0) {
        Name *pn = &name;
        Ret *pr;

        FUN_0019d198(pn, ctx, args[2]);
        pr = &ret;
        {
            Obj *o = FUN_00380ef8(vget(vget(FUN_00393d48(&h), 40), 2));
            VEnt *e = &o->vt[1];
            char *self = (char *)o + e->d;

            ((PFR)e->f)(pr, self, FUN_0019d248(pn));
        }
        act_init(&act, pr, 0x13);
        ScriptFunction_destroy(pr, 2);
        if (act.x4 != 0x7FFFFFFF) {
            Obj *o = vget(vget(FUN_00393d48(&h), 36), 7);
            VEnt *e = &o->vt[9];

            ((PFS)e->f)((char *)o + e->d, &act);
        } else {
            char *fmt = D_003E1A18;
            char *title = FUN_00393d48(&h)->name;

            debug_print(4, fmt, title, FUN_0019d240(pn));
        }
        act_done(&act);
    }
    return 0;
}
