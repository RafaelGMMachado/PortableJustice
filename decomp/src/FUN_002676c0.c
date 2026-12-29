/* FUN_002676c0: passo de um quadro de um personagem (nomes sao hipoteses): liga e
 * desliga a simulacao pela distancia, move com o deslocamento da animacao sem
 * atravessar o chao e, quando marcado como morto e longe, reposiciona. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;

typedef struct Flags2A8 { s32 f0; u8 flags; } Flags2A8;
typedef struct Self {
    VE *vt;
    char p4[0x54];
    char ctrl[0x18];
    char anim_ctrl[0x140];
    Obj model;
    char p1b4[0xF4];
    Flags2A8 st;
    char fx;
} Self;

typedef struct Msg {
    Self *owner;
    f32 scale;
    V3 move;
    u16 turn;
    s32 flags;
} Msg;

extern void *D_003F7368;
extern s32 D_003FAA60;

extern f32 FUN_00258e68(Self *self);
extern s64 actor_get_flags(Self *self);
extern void FUN_00188fd0(Self *self, s64 flags);
extern void FUN_00181ce8(Self *self);
extern void FUN_00181df0(Self *self);
extern void StandardExternalForce_v2(void *ctrl, Msg *msg);
extern void FUN_00257660(Self *self);
extern void CritterBehavior_v2(void *ctrl, Msg *msg);
extern void StandardEffects_v8(void *fx, Msg *msg);
extern f32 world_ground_height(void *world, V3 *pos, f32 r);
extern void FUN_00258558(Self *self);
extern void FUN_00258288(Self *self);

#define VENT(o, n) (&((Obj *)(o))->vt[n])

static inline void *vget(void *o, s32 n) {
    VE *e = VENT(o, n);
    return ((void *(*)(void *))e->f)((char *)o + e->d);
}

static inline f32 vflt(void *o, s32 n) {
    VE *e = VENT(o, n);
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline s32 vint(void *o, s32 n) {
    VE *e = VENT(o, n);
    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}

static inline void set_state(void *o, s32 a, s32 b) {
    VE *e = VENT(o, 26);
    ((void (*)(void *, s32, s32))e->f)((char *)o + e->d, a, b);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_scale(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }

static inline V3 v3_sub(const V3 *a, const V3 *b) {
    V3 r;

    v3_set(&r, a->x - b->x, a->y - b->y, a->z - b->z);
    return r;
}

static inline void msg_init(Msg *m, Self *owner) {
    m->owner = owner;
    m->scale = 1.0f;
    v3_set(&m->move, 0.0f, 0.0f, 0.0f);
    m->turn = 0;
    m->flags = 0;
}

static inline f32 maxf(f32 a, f32 b) {
    f32 r;

#ifdef __mips__
    __asm__ ("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}

static inline s32 not_above(f32 a, f32 b) {
    s32 r = 1;

    if (!(a <= b)) {
        r = 0;
    }
    return r;
}

static inline f32 range_sq(Self *self) {
    f32 r;

    if ((self->st.flags & 1) || (actor_get_flags(self) & 0x200000)) {
        return 230400.0f;
    }
    r = vflt(&self->model, 9);
    r = maxf(r, 480.0f);
    return r * r;
}

static inline s32 under_ground(Self *self, V3 *p, V3 *v) {
    f32 g = world_ground_height(D_003F7368, p, vflt(self, 5));

    return v->z < g;
}

static inline s32 over_ground(Self *self, V3 *p, V3 *v) {
    f32 g = world_ground_height(D_003F7368, p, vflt(self, 5));

    return g <= v->z;
}

void CritterActor_v23(Self *self) {
    Msg msg;
    f32 dist;
    s32 active;
    Flags2A8 *st = &self->st;

    msg_init(&msg, self);
    dist = FUN_00258e68(self);
    {
        f32 r;

        if ((st->flags & 1) || (actor_get_flags(self) & 0x200000)) {
            active = 1;
            r = 230400.0f;
        } else {
            active = 1;
            r = maxf(vflt(&self->model, 9), 480.0f);
            r *= r;
        }
        if (!(dist <= r)) {
            active = 0;
        }
    }
    if (active && !(actor_get_flags(self) & 0x200000) && !(actor_get_flags(self) & 0x10)) {
        FUN_00181ce8(self);
        msg.flags |= 1;
    } else if (!active) {
        if (actor_get_flags(self) & 0x10) {
            FUN_00181df0(self);
            msg.flags |= 2;
        }
        if (actor_get_flags(self) & 0x200000) {
            FUN_00188fd0(self, actor_get_flags(self) & ~0x200000);
        }
    }
    StandardExternalForce_v2(self->ctrl, &msg);
    FUN_00257660(self);
    CritterBehavior_v2(self->anim_ctrl, &msg);
    StandardEffects_v8(&self->fx, &msg);
    if (actor_get_flags(self) & 0x10) {
        V3 step, next;
        V3 *pn;
        f32 dz;
        f32 ground;

        {
            VE *e = VENT(self, 4);
            char *o = (char *)self + e->d;

            ((void (*)(void *, s16))e->f)(o, (s16)(msg.turn + vint(self, 3)));
        }
        v3_scale(&step, &msg.move, 0.016666668f);
        dz = step.z;
        if (D_003FAA60 & 0x400) {
            dz = 0.0f;
        }
        step.z = 0.0f;
        v3_add(&next, (V3 *)vget(self, 1), &step);
        pn = &next;
        if (under_ground(self, pn, &next)) {
            V3 probe;
            V3 *pp;
            f32 t;

            set_state(self, 1, 0);
            v3_set(&probe, 0.0f, 0.0f, 0.0f);
            for (t = 0.1f; t < 2.0f; t += 0.1f) {
                V3 back;

                pp = &probe;
                v3_scale(&back, &step, t);
                probe = v3_sub(&next, &back);
                if (over_ground(self, pp, &probe)) {
                    break;
                }
            }
            next = probe;
        }
        next.z += dz;
        ground = world_ground_height(D_003F7368, pn, 12.0f);
        if (next.z < ground) {
            set_state(self, 4, 0);
            next.z = ground + 0.01f;
        }
        {
            VE *e = VENT(self, 2);
            ((void (*)(void *, V3 *))e->f)((char *)self + e->d, pn);
        }
    }
    if (st->flags & 1) {
        if (!active) {
            Obj *anim = &self->model;

            FUN_00258558(self);
            FUN_00258288(self);
            FUN_00188fd0(self, actor_get_flags(self) | 0x200000);
            {
                VE *e = VENT(self, 2);
                char *o = (char *)self + e->d;

                ((void (*)(void *, V3 *))e->f)(o, (V3 *)vget(anim, 11));
            }
        }
    }
}
