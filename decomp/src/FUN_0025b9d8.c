/* FUN_0025b9d8: comando de script: grava um percentual (0 a 100) num canal; fora da faixa, registra o erro. Nomes são hipóteses. */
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
typedef void (*PFS)(void *, s32, f32);

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern void debug_print(s32 level, char *fmt, ...);
extern char D_003E1988[];

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFO)e->f)((char *)o + e->d);
}

s32 FUN_0025b9d8(void *ctx, s32 *args)
{
    Handle h;
    u32 pct;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    pct = args[3];
    if (h.p != 0) {

        if (pct <= 100) {
            Obj *o = vget(vget(FUN_00393d48(&h), 36), 8);
            VEnt *e = &o->vt[4];

            ((PFS)e->f)((char *)o + e->d, (u8)args[2], (f32)(s32)pct / 100.0f);
        } else {
            char *fmt = D_003E1988;

            debug_print(4, fmt, FUN_00393d48(&h)->name, pct);
        }
    }
    return 0;
}
