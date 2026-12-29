#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct { f32 x, y, z; } V3;

typedef struct {
    s16 delta;
    s16 pad;
    void *(*fn)();
} VEnt;

typedef struct {
    VEnt *vt;
    u8 pad4[0x59 - sizeof(VEnt *)];
    u8 f59;
} Actor;

typedef struct {
    VEnt *vt;
} Base;

typedef struct {
    u8 pad0[0x14];
    VEnt *vt;
} Handler;

typedef struct {
    Actor *actor;
    u8 pad4[0x9C - sizeof(Actor *)];
    Handler *h[6];
    u32 state;
} Self;

typedef void (*SetS)(void *, s16);
typedef s32 (*IntFn)(void *);
typedef V3 (*VecFn)(void *, s32);

extern s32 FUN_00186828(Actor *self, V3 *vel, void *other, s32 flag, void **outHit, s32 dry);

#define VSELF(o, i) ((char *)(o) + (o)->vt[i].delta)

static inline Base *get_part(Actor *a) { return a->vt[36].fn(VSELF(a, 36)); }
static inline Base *get_anim(Base *p) { return p->vt[8].fn(VSELF(p, 8)); }

void WMLeaderStateAttack_v3(Self *self)
{
    if (self->state < 6) {
        V3 v;
        void *hit;

        {
            Base *q = get_anim(get_part(self->actor));
            VEnt *e = &q->vt[8];
            char *qs = (char *)q + e->delta;
            Actor *a = self->actor;

            v = ((VecFn)e->fn)(qs, ((IntFn)a->vt[3].fn)(VSELF(a, 3)));
        }
        hit = 0;
        FUN_00186828(self->actor, &v, 0, 0, &hit, 0);
        {
            Base *q = get_anim(get_part(self->actor));
            s32 n = ((IntFn)q->vt[9].fn)(VSELF(q, 9));
            Actor *a = self->actor;
            VEnt *e = &a->vt[4];
            char *as = (char *)a + e->delta;

            ((SetS)e->fn)(as, ((IntFn)a->vt[3].fn)(VSELF(a, 3)) + n);
        }
        {
            Handler *h = self->h[self->state];

            if (!((s32 (*)(void *, Actor *))h->vt[4].fn)(VSELF(h, 4), self->actor)) {
                self->actor->f59 = 0;
            }
        }
    }
}
