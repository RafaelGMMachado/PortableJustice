#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    /* 0x00 */ s16 delta;
    /* 0x02 */ s16 pad;
    /* 0x04 */ void *(*fn)();
} VEnt;

typedef struct { VEnt *vt; } VObj;

typedef struct { f32 x, y, z; } __attribute__((aligned(16))) V3;

/* Handle de objeto: só o ponteiro. */
typedef struct { void *p; u8 pad04[0x10 - 0x04]; } Handle;

extern void FUN_00393d30(Handle *, s32);
extern VObj *FUN_00393d48(Handle *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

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

static inline void v3_set(V3 *o, f32 x, f32 y, f32 z)
{
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void v3_scale(V3 *o, const V3 *a, f32 s)
{
    v3_set(o, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *a, const V3 *b)
{
    v3_set(a, a->x + b->x, a->y + b->y, a->z + b->z);
}

/* Comando de script: move o objeto por um deslocamento local (args[2..4]). */
s32 FUN_0025e2a0(void *amx, s32 *args)
{
    Handle h;
    V3 pos;
    V3 tmp;
    V3 dir;
    V3 side;

    h_init(&h, args[1]);
    if (h.p != 0) {
        VObj *o;
        VEnt *e;
        void *self;
        VObj *a;
        V3 *r;

        v3_set(&pos, 0.0f, 0.0f, (f32)args[4]);
        v3_set(&dir, FUN_00142c98(get_s32(FUN_00393d48(&h), 3)),
               FUN_00142d50(get_s32(FUN_00393d48(&h), 3)), 0.0f);
        v3_scale(&tmp, &dir, (f32)args[2]);
        v3_add(&pos, &tmp);
        v3_set(&side, FUN_00142c98(get_s32(FUN_00393d48(&h), 3) - 0x4000),
               FUN_00142d50(get_s32(FUN_00393d48(&h), 3) - 0x4000), 0.0f);
        v3_scale(&tmp, &side, (f32)args[3]);
        v3_add(&pos, &tmp);
        o = vget(FUN_00393d48(&h), 35);
        e = &o->vt[6];
        self = (char *)o + e->delta;
        a = FUN_00393d48(&h);
        r = &dir;
        o = vget(FUN_00393d48(&h), 35);
        o->vt[5].fn(r, VTHIS(o, 5));
        v3_set(&tmp, dir.x + pos.x, dir.y + pos.y, dir.z + pos.z);
        e->fn(self, a, &tmp);
    }
    return 0;
}
