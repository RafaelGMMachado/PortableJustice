#include "../include/function_names.h"
#include "../include/common.h"

/* Investida de um ator contra o alvo: anda, avisa o rastro e termina quando o tempo acaba ou ja passou dele. */

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct State {
    char pad00[8];
    void *handler;           /* 0x08 */
    s32 pad0C;
    s32 kind;                /* 0x10 */
    s32 step;                /* 0x14 */
} State;

typedef struct Actor {
    VEnt *vt;                /* 0x000 */
    char pad004[0x55];
    u8 phase;                /* 0x059 */
    char pad05A[0x2A];
    State state;             /* 0x084 */
    char pad09C[0x3D4];
    s32 target;              /* 0x470 */
} Actor;

typedef struct Self {
    Actor *actor;            /* 0x00 */
    s32 f4;
    s32 timer;               /* 0x08 */
} Self;

typedef struct Tune {
    char pad00[0x20];
    f32 seconds;             /* 0x20 */
    f32 pad24;
    f32 reach;               /* 0x28 */
} Tune;

typedef struct Handle { Obj *obj; } __attribute__((aligned(16))) Handle;

extern char D_003EA0E0[];
extern char D_003F9D58[];
extern char D_003EA188[];
extern s32 D_003FBE00;
asm(".extern D_003FBE00, 4");
extern Tune D_006CDA68;
extern V3 D_006CDE78;

extern void FUN_00186828(Actor *, V3 *, s32, s32, s32, s32);
extern Obj *handle_target(void *);
extern void handle_set(Handle *, Obj *);
extern void list_free_all(Handle *);
extern void *lump_get_entry(void *, const char *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void FUN_003062b0(Actor *, V3 *, V3 *);
extern f32 sqrtf(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

static inline void *vptr(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 vint(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 wait_ticks(void)
{
    return (s32)(D_006CDA68.seconds * 60.0f) - 0x20;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline s32 below(f32 a, f32 b)
{
    s32 r = 1;

    if (!(a < b))
        r = 0;
    return r;
}

static inline void handle_zero(Handle *h)
{
    h->obj = 0;
}

static inline void handle_init(Handle *h, Obj *o)
{
    handle_set(h, o);
}

static inline Obj *handle_get(Handle *h)
{
    return handle_target(h);
}

static inline void handle_free(Handle *h)
{
    list_free_all(h);
}

static inline void set_state(State *s, void *handler, s32 kind, s32 step)
{
    s->handler = handler;
    s->kind = kind;
    s->step = step;
}

void GuardianMoveState_v3(Self *self)
{
    V3 vel;
    Handle h;
    s32 done;
    s32 near;
    s32 behind;

    {
        Obj *move = vptr(vptr(self->actor, 36), 8);
        VEnt *e = &move->vt[8];
        char *p = (char *)move + e->delta;

        ((void (*)(V3 *, void *, s32))e->fn)(&vel, p, vint(self->actor, 3));
    }
    FUN_00186828(self->actor, &vel, 0, 0, 0, 0);
    handle_zero(&h);
    handle_init(&h, handle_target(&self->actor->target));
    self->timer--;
    done = self->timer <= 0;
    if (self->timer == wait_ticks()) {
        void *anim = lump_get_entry(D_003EA0E0, D_003F9D58, 1);

        FUN_00106a88(0.1f, vptr(vptr(vptr(self->actor, 36), 8), 11), anim, 0x803);
    }
    if (D_003FBE00 == 0) {
        D_006CDE78.x = 0.0f;
        D_006CDE78.y = 0.0f;
        D_006CDE78.z = 0.0f;
        D_003FBE00 = 1;
    }
    {
        V3 pos = *(V3 *)vptr(self->actor, 1);

        if (self->timer < wait_ticks()) {
            FUN_003062b0(self->actor, &D_006CDE78, &pos);
        }
        D_006CDE78 = pos;
    }
    {
        V3 *q = (V3 *)vptr(handle_get(&h), 1);
        V3 *r = (V3 *)vptr(self->actor, 1);
        V3 d;

        v3_set(&d, q->x - r->x, q->y - r->y, 0.0f);
        near = below(sqrtf(d.x * d.x + d.y * d.y), D_006CDA68.reach);
        {
            f32 c = FUN_00142c98(vint(self->actor, 3));
            f32 s = FUN_00142d50(vint(self->actor, 3));
            V3 fwd;

            v3_set(&fwd, c, s, 0.0f);
            behind = below(fwd.x * d.x + fwd.y * d.y + d.z * fwd.z, 0.0f);
        }
    }
    if (done || near || behind) {
        set_state(&self->actor->state, D_003EA188, 3, 0);
        self->actor->phase = 4;
    }
    handle_free(&h);
}
