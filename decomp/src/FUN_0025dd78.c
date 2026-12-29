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

/* std::max / std::min por referência. */
static inline const s32 *imax(const s32 *a, const s32 *b)
{
    return *a < *b ? b : a;
}

static inline const s32 *imin(const s32 *a, const s32 *b)
{
    return *b < *a ? b : a;
}

static inline s32 clamp(s32 lo, s32 x, s32 hi)
{
    return *imin(imax(&lo, &x), &hi);
}

/* Comando de script: método 22 do componente 36/13 com args[2] limitado a 0..100. */
s32 FUN_0025dd78(void *amx, s32 *args)
{
    Handle h;

    h_init(&h, args[1]);
    if (h.p != 0) {
        VObj *o = vget(vget(FUN_00393d48(&h), 36), 13);

        ((void (*)(void *, s8))o->vt[22].fn)(VTHIS(o, 22), clamp(0, args[2], 100));
    }
    return 0;
}
