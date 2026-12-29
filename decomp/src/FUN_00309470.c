/* Empurra o ator na direcao do osso, mantem-no no chao e restaura o estado no fim do tempo.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj {
    struct VEnt *vt;
    u8 pad4[0x55];
    s8 f59;
} Obj;
typedef struct {
    Obj *actor;
    u8 pad4[8];
    s32 until;
    s8 saved;
} Self;

extern s32 D_003F736C;
extern void FUN_00186828(Obj *, V3 *, s32, s32, s32, s32);

typedef Obj *(*GetFn)(void *);
typedef V3 (*VecFn)(void *, void *);
typedef V3 *(*PosFn)(void *);
typedef f32 (*FltFn)(void *);
typedef void (*SetFn)(void *, V3 *);

#define VTHIS(o, i) ((void *)((char *)(o) + (o)->vt[i].delta))
#define GET(o, i) (((GetFn)(o)->vt[i].fn)(VTHIS(o, i)))

static inline Obj *part(Obj *o)
{
    Obj *a = GET(o, 36);
    return GET(a, 8);
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void set_flag(Obj *o, s32 v)
{
    o->f59 = v;
}

void GuardianTransitionState_v3(Self *self)
{
    V3 v;
    V3 w;
    f32 speed = ((FltFn)self->actor->vt[15].fn)(VTHIS(self->actor, 15));

    {
        V3 *r = &w;
        Obj *p = part(self->actor);
        struct VEnt *e = &p->vt[8];
        void *t = (char *)p + e->delta;

        ((void (*)(V3 *, void *, void *))e->fn)(r, t, GET(self->actor, 3));
    }
    v3_set(&v, w.x * speed, w.y * speed, w.z * speed);
    FUN_00186828(self->actor, &v, 0, 0, 0, 0);
    w = *((PosFn)self->actor->vt[1].fn)(VTHIS(self->actor, 1));
    {
        Obj *p = GET(self->actor, 39);

        w.z = ((FltFn)p->vt[16].fn)(VTHIS(p, 16));
    }
    ((SetFn)self->actor->vt[2].fn)(VTHIS(self->actor, 2), &w);
    if (D_003F736C >= self->until) {
        set_flag(self->actor, self->saved);
    }
}
