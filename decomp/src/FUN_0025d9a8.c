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

static inline VObj *vget(VObj *o, s32 n)
{
    return o->vt[n].fn(VTHIS(o, n));
}

/* Comando de script: método 11 do componente 36/9 do objeto. */
s32 FUN_0025d9a8(void *amx, s32 *args)
{
    Handle h;

    h_init(&h, args[1]);
    if (h.p != 0) {
        vget(vget(vget(FUN_00393d48(&h), 36), 9), 11);
    }
    return 0;
}
