/* FUN_0025bab8: comando de script: devolve o valor de um canal em percentual. Nomes são hipóteses. */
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
typedef f32 (*PFF)(void *, s32);

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFO)e->f)((char *)o + e->d);
}

s32 FUN_0025bab8(void *ctx, s32 *args)
{
    Handle h;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    if (h.p != 0) {
        Obj *o = vget(vget(FUN_00393d48(&h), 36), 8);
        VEnt *e = &o->vt[5];

        return (s32)(((PFF)e->f)((char *)o + e->d, (u8)args[2]) * 100.0f);
    }
    return 0;
}
