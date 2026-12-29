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

typedef struct { f32 x, y, z; } V3;

/* Handle de objeto: só o ponteiro. */
typedef struct { void *p; } Handle;

extern void FUN_00393d30(Handle *, s32);
extern VObj *FUN_00393d48(Handle *);
extern short FUN_00142d70(f32, f32);

#define VTHIS(o, n) ((void *)((char *)(o) + (o)->vt[n].delta))

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline s32 get_s32(VObj *o, s32 n)
{
    return ((s32 (*)(void *))o->vt[n].fn)(VTHIS(o, n));
}

static inline V3 *get_pos(VObj *o)
{
    return ((V3 *(*)(void *))o->vt[1].fn)(VTHIS(o, 1));
}

static inline VObj *h_get(Handle *h)
{
    return FUN_00393d48(h);
}

/* Comando de script: diferença absoluta, em graus, entre a frente do objeto e o alvo. */
s32 FUN_0025f9e0(void *amx, s32 *args)
{
    Handle h[2];
    s32 r;

    h_init(&h[0], args[1]);
    h_init(&h[1], args[2]);
    r = 0;
    if (h[0].p != 0 && h[1].p != 0) {
        f32 dy = get_pos(h_get(&h[1]))->y - get_pos(h_get(&h[0]))->y;
        s32 ang = FUN_00142d70(dy, get_pos(h_get(&h[1]))->x - get_pos(h_get(&h[0]))->x);
        s32 d = (s16)(ang - get_s32(h_get(&h[0]), 3));

        r = (s32)(__builtin_abs(d) * (360.0f / 65535.0f));
    }
    return r;
}
