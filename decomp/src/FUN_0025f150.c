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
extern f32 FUN_00258f98(VObj *, VObj *);

#define VTHIS(o, n) ((void *)((char *)(o) + (o)->vt[n].delta))

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline VObj *h_get(Handle *h)
{
    return FUN_00393d48(h);
}

/* Comando de script: medida float entre dois objetos, como inteiro. */
s32 FUN_0025f150(void *amx, s32 *args)
{
    Handle h[2];

    h_init(&h[0], args[1]);
    h_init(&h[1], args[2]);
    if (h[0].p != 0 && h[1].p != 0) {
        VObj *a = h_get(&h[0]);

        return (s32)FUN_00258f98(a, h_get(&h[1]));
    }
    return 0;
}
