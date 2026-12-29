/* Hipotese: FUN_00308368(self) move o ator e marca a flag 0x200 quando ele chega perto do ponto de destino. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Actor {
    VEnt *vt;
    char p4[0x218];
    s32 point;          /* 0x21C */
} Actor;
typedef struct Self { Actor *actor; } Self;

extern V3 D_006CDE50[];
extern s32 FUN_00186828(Actor *, V3 *, s32, s32, s32, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);

#define VT(o, n) (&((Obj *)(o))->vt[n])
#define VTHIS(o, e) ((void *)((char *)(o) + (e)->d))
#define VCALL(T, o, n) ({ void *o_ = (o); VEnt *e_ = VT(o_, n); ((T (*)(void *))e_->f)(VTHIS(o_, e_)); })

typedef V3 (*DirFn)(void *, void *);
#ifdef __mips__
typedef void (*DirOutFn)(V3 *, void *, void *);
#endif

static inline void dir_of(V3 *r, Obj *o, Actor *a)
{
    VEnt *e = VT(o, 8);
    void *t = VTHIS(o, e);
    void *arg = VCALL(void *, a, 3);
#ifdef __mips__
    ((DirOutFn)e->f)(r, t, arg);
#else
    *r = ((DirFn)e->f)(t, arg);
#endif
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *r, const V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

void GuardianDeathState_v3(Self *self)
{
    V3 step;
    V3 v;
    f32 speed;
    f32 r;
    Obj *part;
    V3 *out;

    speed = VCALL(f32, self->actor, 15);
    out = &v;
    part = VCALL(Obj *, VCALL(Obj *, self->actor, 36), 8);
    dir_of(out, part, self->actor);
    v3_scale(&step, &v, speed);
    FUN_00186828(self->actor, &step, 0, 1, 0, 0);
    v3_sub(&v, VCALL(V3 *, self->actor, 1), &D_006CDE50[self->actor->point]);
    r = VCALL(f32, self->actor, 5) * 2.0f;
    if (v.x * v.x + v.y * v.y < r * r)
        FUN_00188fd0(self->actor, actor_get_flags(self->actor) | 0x200);
    else
        FUN_00188fd0(self->actor, actor_get_flags(self->actor) & ~0x200);
}
