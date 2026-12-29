#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    /* 0x00 */ s16 delta;
    /* 0x02 */ s16 pad;
    /* 0x04 */ void *(*fn)();
} VEnt;

/* Objeto do jogo: vptr em +0 e nome em +0x2C. */
typedef struct Obj {
    /* 0x00 */ VEnt *vt;
    /* 0x04 */ u8 pad04[0x2C - 0x04];
    /* 0x2C */ char *name;
} Obj;

/* Handle de objeto: so o ponteiro. */
typedef struct Handle { Obj *p; } Handle;

extern void FUN_00393d30(Handle *, s32);
extern Obj *FUN_00393d48(Handle *);

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];

    return (Obj *)e->fn((char *)o + e->delta);
}

/* Comando de script: devolve ao objeto (metodo 2) um valor lido do seu corpo (36, 13 e 11). */
s32 FUN_00263ba0(void *vm, s32 *args)
{
    Handle h;

    h_init(&h, args[1]);
    if (h.p != 0) {
        Obj *o = FUN_00393d48(&h);
        VEnt *e = &o->vt[2];
        char *self = (char *)o + e->delta;

        e->fn(self, vget(vget(vget(FUN_00393d48(&h), 36), 13), 11));
    }
    return 0;
}
