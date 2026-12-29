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
extern f32 sqrtf(f32); /* FUN_0036e610 */
extern short FUN_00142d70(f32, f32);

#define VTHIS(o, n) ((void *)((char *)(o) + (o)->vt[n].delta))

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline V3 *get_pos(VObj *o)
{
    return ((V3 *(*)(void *))o->vt[1].fn)(VTHIS(o, 1));
}

static inline VObj *h_get(Handle *h)
{
    return FUN_00393d48(h);
}

/* Comando de script: elevação, em graus, do objeto até o alvo; args[3] soma à altura. */
s32 FUN_0025fb38(void *amx, s32 *args)
{
    Handle h[2];

    h_init(&h[0], args[1]);
    h_init(&h[1], args[2]);
    if (h[0].p != 0 && h[1].p != 0) {
        V3 *b = get_pos(h_get(&h[1]));
        V3 *a = get_pos(h_get(&h[0]));
        f32 dx = b->x - a->x;
        f32 dy = b->y - a->y;
        f32 dist = sqrtf(dx * dx + dy * dy);

        b = get_pos(h_get(&h[1]));
        a = get_pos(h_get(&h[0]));
        return (s32)(FUN_00142d70(b->z - (a->z + (f32)args[3]), dist) * (1.0f / 16384.0f) * 90.0f);
    }
    return 0;
}
