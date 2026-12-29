/* FUN_0025b588: comando de script: liga ou desliga o bit 0 das opções da parte 39 do objeto. Nomes são hipóteses. */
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
typedef s32 (*PFI)(void *);
typedef void (*PFS)(void *, s32);

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFO)e->f)((char *)o + e->d);
}

static inline s32 vint(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFI)e->f)((char *)o + e->d);
}

s32 FUN_0025b588(void *ctx, s32 *args)
{
    Handle h;
    s32 on;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    on = args[2];
    if (h.p != 0) {
        if (on != 0) {
            Obj *o = vget(FUN_00393d48(&h), 39);
            VEnt *e = &o->vt[15];
            char *self = (char *)o + e->d;

            ((PFS)e->f)(self, (u8)(vint(vget(FUN_00393d48(&h), 39), 14) & ~1));
        } else {
            Obj *o = vget(FUN_00393d48(&h), 39);
            VEnt *e = &o->vt[15];
            char *self = (char *)o + e->d;

            ((PFS)e->f)(self, (u8)(vint(vget(FUN_00393d48(&h), 39), 14) | 1));
        }
    }
    return 0;
}
