#include "../include/function_names.h"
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
extern s64 actor_get_flags(VObj *);
extern s32 FUN_00255798(VObj *, VObj *);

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

static inline s32 get_s32(VObj *o, s32 n)
{
    return ((s32 (*)(void *))o->vt[n].fn)(VTHIS(o, n));
}

static inline s64 get_s64(VObj *o, s32 n)
{
    return ((s64 (*)(void *))o->vt[n].fn)(VTHIS(o, n));
}

#define BIT(n) ((s64)1 << (n))

/* Comando de script: monta a máscara com todas as flags do objeto. */
s32 FUN_0025ece8(void *amx, s32 *args)
{
    Handle h;
    s32 r = 0;

    h_init(&h, args[1]);
    if (h.p != 0) {
        s64 f = actor_get_flags(FUN_00393d48(&h));

        if (f & 0x200) {
            r |= 1;
        }
        if ((get_s32(vget(FUN_00393d48(&h), 38), 4) & 1) && !(actor_get_flags(FUN_00393d48(&h)) & BIT(36))) {
            r |= 4;
        }
        if (f & 0x200000) {
            r |= 8;
        }
        if (FUN_00255798(FUN_00393d48(&h), 0)) {
            r |= 0x10;
        }
        if (f & 0x800000) {
            r |= 0x4000;
        }
        if (f & BIT(33)) {
            r |= 0x8000;
        }
        if (f & BIT(34)) {
            r |= 0x10000;
        }
        if (f & BIT(35)) {
            r |= 0x20000;
        }
        if (f & BIT(36)) {
            r |= 0x40000;
        }
        if (get_s64(vget(FUN_00393d48(&h), 41), 7) & BIT(32)) {
            r |= 0x80000;
        }
        if (f & BIT(44)) {
            r |= 0x100000;
        }
    }
    return r;
}
