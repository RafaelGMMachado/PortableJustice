/* FUN_0025a360: comando de script: avisa no log e grava um valor na parte 39 do objeto. Nomes são hipóteses. */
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
typedef void (*PFS)(void *, s32);

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern void debug_print(s32 level, char *fmt, ...);
extern char D_003E1838[];

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFO)e->f)((char *)o + e->d);
}

s32 FUN_0025a360(void *ctx, s32 *args)
{
    Handle h;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    if (h.p != 0) {
        Obj *o;
        VEnt *e;

        debug_print(0x80000000, D_003E1838, args[2]);
        o = vget(FUN_00393d48(&h), 39);
        e = &o->vt[9];
        ((PFS)e->f)((char *)o + e->d, args[2]);
    }
    return 0;
}
