/* FUN_0025bca0: comando de script: repassa o objeto e um valor ao componente 7 da parte 36. Nomes são hipóteses. */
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
typedef s32 (*PFS)(void *, Obj *, s32);

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFO)e->f)((char *)o + e->d);
}

s32 FUN_0025bca0(void *ctx, s32 *args)
{
    Handle h;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    if (h.p != 0) {
        Obj *o = vget(vget(FUN_00393d48(&h), 36), 7);
        VEnt *e = &o->vt[5];
        char *self = (char *)o + e->d;

        return ((PFS)e->f)(self, FUN_00393d48(&h), args[2]);
    }
    return 0;
}
