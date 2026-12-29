#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    /* 0x00 */ s16 delta;
    /* 0x02 */ s16 pad;
    /* 0x04 */ void *(*fn)();
} VEnt;

/* Objeto do jogo: vptr em +0 e nome em +0x2C. */
typedef struct {
    /* 0x00 */ VEnt *vt;
    /* 0x04 */ u8 pad04[0x2C - 0x04];
    /* 0x2C */ const char *name;
} VObj;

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

/* Comando de script: passa args[2], como float, ao método 8 do objeto. */
s32 FUN_002600b8(void *amx, s32 *args)
{
    Handle h;

    h_init(&h, args[1]);
    if (h.p != 0) {
        VObj *o = FUN_00393d48(&h);

        ((void (*)(void *, f32))o->vt[8].fn)(VTHIS(o, 8), (f32)args[2]);
    }
    return 0;
}
