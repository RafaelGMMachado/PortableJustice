#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    /* 0x00 */ s16 delta;
    /* 0x02 */ s16 pad;
    /* 0x04 */ void *(*fn)();
} VEnt;

typedef struct { VEnt *vt; } VObj;

/* Handle de objeto: só o ponteiro. */
typedef struct { void *p; } Handle;

extern void FUN_00393d30(Handle *, s32);
extern VObj *FUN_00393d48(Handle *);

#define VTHIS(o, n) ((void *)((char *)(o) + (o)->vt[n].delta))

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

/* Comando de script: método 34 do objeto com args[2]. */
s32 FUN_0025db88(void *amx, s32 *args)
{
    Handle h;

    h_init(&h, args[1]);
    if (h.p != 0) {
        VObj *o = FUN_00393d48(&h);

        o->vt[34].fn(VTHIS(o, 34), args[2]);
        return 1;
    }
    return 0;
}
