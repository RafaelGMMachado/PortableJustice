/* FUN_0030eaf0: atualizacao de um estado de IA: segue um vetor, as vezes checa
 * a linha ate o alvo e troca de estado; no fim cola o ator no chao (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Actor {
    VEnt *vt;            /* 0x00 */
    char p4[0xCC];
    s32 handle;          /* 0xD0 */
} Actor;

typedef struct Handle { s32 v[4]; } Handle;

typedef struct Self {
    Actor *actor;        /* 0x00 */
    s32 p4;
    s32 state;           /* 0x08 */
    s32 pC;
    s32 count;           /* 0x10 */
    V3 pos;              /* 0x14 */
    s32 timer;           /* 0x20 */
    V3 move;             /* 0x24 */
} Self;

extern struct { u32 seed; } D_003F7278;
extern struct { void *world; } D_003F7368;

extern s32 FUN_002cb710(f32);
extern void FUN_0030aab8(Actor *);
extern void FUN_0030f148(Self *, s32);
extern void FUN_0030f290(Self *);
extern void FUN_0030f330(Self *, s32);
/* a definição recebe ponteiro e copia o V3 */
extern void FUN_0030a938(Actor *, V3 *, f32);
#define MOVE(a, v, k) FUN_0030a938(a, v, k)
extern void *handle_target(s32 *);
extern void handle_set(s32 *, void *);
extern void list_free_all(s32 *);
extern s32 lib_fixunssfsi(f32);
extern f32 FUN_001bc138(void *, V3 *, V3 *, s32, f32);
extern void FUN_00186828(Actor *, V3 *, s32, s32, s32 *, s32);
extern f32 world_ground_height(void *, V3 *, f32);

static inline Obj *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vfloat(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline V3 *vpos(void *o)
{
    VEnt *e = &((Obj *)o)->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline s32 is_state(Self *self, s32 st)
{
    return self->state == st;
}

static inline s32 has_target(Actor *a, s32 *h)
{
    s32 r;

    *h = 0;
    handle_set(h, handle_target(&a->handle));
    r = *h != 0;
    list_free_all(h);
    return r;
}

static inline void aim(Actor *a, V3 *dir, V3 *from, V3 *dv, V3 *to)
{
    Handle h;
    V3 *p;
    V3 off;

    h.v[0] = 0;
    handle_set(h.v, handle_target(&a->handle));
    p = vpos(handle_target(h.v));
    v3_mul(&off, dir, 36.0f);
    v3_add(to, p, &off);
    v3_sub(dv, to, from);
    list_free_all(h.v);
}

static inline void segue(Self *self, V3 *pd)
{
        V3 tgt;
        V3 *pt = &tgt;
        {
            Obj *o = vobj(vobj(self->actor, 36), 12);
            VEnt *e = &o->vt[5];

            ((void (*)(V3 *, void *))e->fn)(pt, (char *)o + e->delta);
        }
        v3_sub(pd, &tgt, vpos(self->actor));
        {
            V3 *p = pd;
            f32 s = invsqrt(pd->x * pd->x + pd->y * pd->y + pd->z * pd->z);

            v3_scale(p, s);
            tgt = *p;
        }
        MOVE(self->actor, pd, 0.1f);
}

static inline void segue2(Self *self, V3 *pd)
{
        V3 tgt;
        V3 *pt = &tgt;
        {
            Obj *o = vobj(vobj(self->actor, 36), 12);
            VEnt *e = &o->vt[5];

            ((void (*)(V3 *, void *))e->fn)(pt, (char *)o + e->delta);
        }
        v3_sub(pd, &tgt, vpos(self->actor));
        {
            V3 *p = pd;
            f32 s = invsqrt(p->x * p->x + p->y * p->y + p->z * p->z);

            v3_scale(p, s);
            tgt = *p;
        }
}

void WMLeaderStateMove_v3(Self *self)
{
    Obj *w;
    V3 d;

    if (FUN_002cb710(0.3f))
        FUN_0030aab8(self->actor);
    self->pos = *vpos(self->actor);
    w = vobj(vobj(vobj(self->actor, 36), 12), 3);
    if (!is_state(self, 1)) {
        if (++self->count >= 50)
            FUN_0030f148(self, 1);
    } else if (self->timer > 0) {
        d = self->move;
        MOVE(self->actor, &d, 0.1f);
        self->timer--;
    } else if (w && self->state == 1) {
        {
        segue2(self, &d); MOVE(self->actor, &d, 0.1f);
        if (FUN_002cb710(0.5f)) {
            if ((s32)(rnd() % 100) < 7) {
s32 h[4];
                if (has_target(self->actor, h)) {
#undef h

                    V3 dir;
                    V3 from;
                    V3 dv;
                    V3 to;

                    v3_set(&dir, 0.0f, 0.0f, 1.0f);
                    {
                        V3 *p = vpos(self->actor);

                        v3_mul(&dv, &dir, 36.0f);
                        v3_add(&from, p, &dv);
                    }
                    aim(self->actor, &dir, &from, &dv, &to);
                    if (FUN_001bc138(D_003F7368.world, &from, &dv, 15, 1.0f) == -1.0f)
                        { s32 half = 50; FUN_0030f148(self, (s32)(rnd() % 100) < half ? 3 : 2); }
                }
            }
        }
        }
    }
    {
        s32 z;
        Obj *o = vobj(vobj(self->actor, 36), 8);
        VEnt *e = &o->vt[8];

        d = ((V3 (*)(void *, void *))e->fn)((char *)o + e->delta, vobj(self->actor, 3));
        z = 0;
        FUN_00186828(self->actor, &d, 0, 0, &z, 0);
    }
    {
        V3 tgt;

        tgt = *vpos(self->actor);
        tgt.z = world_ground_height(D_003F7368.world, &tgt, vfloat(self->actor, 5));
        {
            VEnt *e = &self->actor->vt[2];

            ((void (*)(void *, V3 *))e->fn)((char *)self->actor + e->delta, &tgt);
        }
    }
    FUN_0030f290(self);
    FUN_0030f330(self, 60);
    vobj(vobj(vobj(self->actor, 36), 12), 3);
}
