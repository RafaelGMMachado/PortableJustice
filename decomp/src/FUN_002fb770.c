#include "../include/function_names.h"
typedef signed char s8; typedef signed short s16; typedef signed int s32; typedef float f32;

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *(*fn)(); };
typedef struct Obj {
    struct VEnt *vt;
    char pad4[0x55];
    s8 f59;
} Obj;
typedef struct Self {
    Obj *actor;
    char pad4[8];
    s32 until;
} Self;

extern s32 D_003F736C;
s32 FUN_00186828(Obj *, V3 *, s32, s32, s32, s32);

typedef Obj *(*GetFn)(void *);
typedef V3 (*VecFn)(void *, void *);

#define VTHIS(o, i) ((void *)((char *)(o) + (o)->vt[i].delta))
#define GET(o, i) (((GetFn)(o)->vt[i].fn)(VTHIS(o, i)))

static inline Obj *part(Obj *o) { Obj *a = GET(o, 36); return GET(a, 8); }

void TheKeyStateEvade_v3(Self *self)
{
    V3 v;
    Obj *p;
    struct VEnt *e;
    void *t;

    if (D_003F736C >= self->until) {
        self->actor->f59 = 0;
    }
    p = part(self->actor);
    e = &p->vt[8];
    t = (char *)p + e->delta;
    v = ((VecFn)e->fn)(t, GET(self->actor, 3));
    FUN_00186828(self->actor, &v, 0, 0, 0, 0);
}
