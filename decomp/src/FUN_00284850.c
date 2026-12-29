/* FUN_00284850: golpe no alvo; se o alvo esta preso perto demais, so o empurra. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void (*fn)();
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Target {
    char pad0[0x784];
    s32 state;          /* 0x784 */
} Target;

typedef struct Stats {
    char pad0[8];
    f32 dmg;            /* 0x08 */
} Stats;

typedef struct Self {
    Obj *actor;         /* 0x00 */
    Stats *stats;       /* 0x04 */
    char pad8[8];
    VEnt *vt;           /* 0x10 no jogo (EE) */
} Self;

typedef void (*VelFn)(V3 *, void *);
typedef void (*PushFn)(void *, V3 *, V3 *);

extern s64 actor_get_flags(void *);
extern s32 FUN_002ca5a0(void *, V3 *);
extern s32 FUN_00138ae8(void *, void *, void *, s32);
extern void FUN_00163408(f32, f32, void *, void *, s32, s32, void *, void *, s32);
extern u32 lib_fixunssfsi(f32 v);

static inline void *vptr(Obj *o, s32 slot)
{
    VEnt *e = &o->vt[slot];

    return ((void *(*)(void *))e->fn)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline f32 rsqrt_approx(f32 v)
{
    union {
        f32 f;
        u32 i;
    } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}

static inline V3 normalize(V3 *v)
{
    f32 k = rsqrt_approx(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_set(v, v->x * k, v->y * k, v->z * k);
    return *v;
}

void StickyLoogieEffect_v6(Self *self, void *owner, Target *target, void *a3, s32 *done)
{
    s32 hit = 1;

    if ((actor_get_flags(target) & 0x100000) && target->state == 0xF) {
        if (FUN_002ca5a0(target, vptr(self->actor, 1)) <= 0x3B)
            hit = 0;
    }
    if (hit) {
        void *a = vptr(vptr(self->actor, 39), 2);

        FUN_00138ae8(target, a, vptr(vptr(self->actor, 39), 4), 0x12C);
        FUN_00163408(self->stats->dmg, self->stats->dmg, target, owner, 0, 0, a3, done, 0);
    } else {
        V3 dir;
        Obj *body = vptr(self->actor, 35);
        VEnt *g = &body->vt[5];

        ((VelFn)g->fn)(&dir, (char *)body + g->d);
        {
            V3 n = normalize(&dir);
        }
        {
            VEnt *e = &self->vt[5];

            v3_set(&dir, -dir.x, -dir.y, -dir.z - 0.5f);
            ((PushFn)e->fn)((char *)self + e->d, vptr(self->actor, 1), &dir);
        }
        *done = 1;
    }
}
