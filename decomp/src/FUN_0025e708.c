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
extern void FUN_00188fd0(VObj *, s64);
extern void FUN_00183178(void *);
extern char D_006C7400[];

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

/* Comando de script: liga as flags pedidas em args[2]. */
s32 FUN_0025e708(void *amx, s32 *args)
{
    Handle h;

    h_init(&h, args[1]);
    if (h.p != 0) {
        if (args[2] & 1) {
            VObj *o = FUN_00393d48(&h);

            FUN_00188fd0(o, actor_get_flags(FUN_00393d48(&h)) | 0x1A00);
        }
        if (args[2] & 8) {
            VObj *o = FUN_00393d48(&h);

            FUN_00188fd0(o, actor_get_flags(FUN_00393d48(&h)) | 0x200000);
        }
        if (args[2] & 0x10) {
            VObj *o = vget(FUN_00393d48(&h), 38);
            VEnt *e = &o->vt[3];
            void *self = (char *)o + e->delta;

            ((void (*)(void *, u8))e->fn)(self, get_s32(vget(FUN_00393d48(&h), 38), 4) | 1);
        }
        if (args[2] & 0x20) {
            void *p = h.p;

            if (p == 0) {
                p = D_006C7400;
            }
            FUN_00183178(p);
        }
        if (args[2] & 0x8000) {
            VObj *o = FUN_00393d48(&h);

            FUN_00188fd0(o, actor_get_flags(FUN_00393d48(&h)) | BIT(33));
        } else if (args[2] & 0x10000) {
            VObj *o = FUN_00393d48(&h);

            FUN_00188fd0(o, actor_get_flags(FUN_00393d48(&h)) | BIT(34));
        } else if (args[2] & 0x20000) {
            VObj *o = FUN_00393d48(&h);

            FUN_00188fd0(o, actor_get_flags(FUN_00393d48(&h)) | BIT(35));
        } else if (args[2] & 0x40000) {
            VObj *o = FUN_00393d48(&h);

            FUN_00188fd0(o, actor_get_flags(FUN_00393d48(&h)) | BIT(36));
        }
        if (args[2] & 0x80000) {
            VObj *o = vget(FUN_00393d48(&h), 41);
            VEnt *e = &o->vt[6];
            void *self = (char *)o + e->delta;

            ((void (*)(void *, s64))e->fn)(self, get_s64(vget(FUN_00393d48(&h), 41), 7) | BIT(32));
        }
        if (args[2] & 0x100000) {
            VObj *o = FUN_00393d48(&h);

            FUN_00188fd0(o, actor_get_flags(FUN_00393d48(&h)) | BIT(38));
            o = FUN_00393d48(&h);
            FUN_00188fd0(o, actor_get_flags(FUN_00393d48(&h)) | BIT(44));
        }
    }
    return 0;
}
