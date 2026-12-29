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

/* Comando de script: testa a flag pedida em args[2]. */
s32 FUN_0025ea70(void *amx, s32 *args)
{
    Handle h;
    s32 r = 0;

    h_init(&h, args[1]);
    if (h.p != 0) {
        if (args[2] & 1) {
            r = 1;
            if (!(actor_get_flags(FUN_00393d48(&h)) & 0x200)) {
                r = 0;
            }
        } else if (args[2] & 4) {
            r = (get_s32(vget(FUN_00393d48(&h), 38), 4) & 1) && !(actor_get_flags(FUN_00393d48(&h)) & BIT(36));
        } else if (args[2] & 8) {
            r = 1;
            if (!(actor_get_flags(FUN_00393d48(&h)) & 0x200000)) {
                r = 0;
            }
        } else if (args[2] & 0x10) {
            r = FUN_00255798(FUN_00393d48(&h), 0) != 0;
        } else if (args[2] & 0x20) {
        } else if (args[2] & 0x4000) {
            r = 1;
            if (!(actor_get_flags(FUN_00393d48(&h)) & 0x800000)) {
                r = 0;
            }
        } else if (args[2] & 0x8000) {
            r = (actor_get_flags(FUN_00393d48(&h)) & BIT(33)) != 0;
        } else if (args[2] & 0x10000) {
            r = (actor_get_flags(FUN_00393d48(&h)) & BIT(34)) != 0;
        } else if (args[2] & 0x20000) {
            r = (actor_get_flags(FUN_00393d48(&h)) & BIT(35)) != 0;
        } else if (args[2] & 0x40000) {
            r = (actor_get_flags(FUN_00393d48(&h)) & BIT(36)) != 0;
        }
        if (args[2] & 0x80000) {
            r = (get_s64(vget(FUN_00393d48(&h), 41), 7) & BIT(32)) != 0;
        }
        if (args[2] & 0x100000) {
            r = (actor_get_flags(FUN_00393d48(&h)) & BIT(44)) != 0;
        }
    }
    return r;
}
