/* FUN_0029c960: aplica a um personagem os efeitos de um golpe (bits de estado e empurroes),
 * escolhidos pela mascara `flags` (nomes sao hipoteses). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Self {
    VEnt *vt;                   /* 0x000 */
    char pad4[0xF4 - 4];
    V2 spin;                    /* 0x0F4 */
    char padFC[0x100 - 0xFC];
    s16 timer;                  /* 0x100 */
    char pad102[0x134 - 0x102];
    u32 state;                  /* 0x134 */
} Self;

extern s32 D_003FAA60;

extern s64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, s64);
extern f32 FUN_00188c88(Self *);
extern void FUN_00181ce8(Self *);
extern void FUN_00181ef8(Self *);

#define VTHIS(o, e) ((char *)(o) + (e)->delta)

static inline Obj *body(Self *self)
{
    VEnt *e = &self->vt[35];

    return ((Obj *(*)(void *))e->fn)(VTHIS(self, e));
}

static inline f32 speed_z(Obj *o)
{
    VEnt *e = &o->vt[9];

    return ((f32 (*)(void *))e->fn)(VTHIS(o, e));
}

/* O metodo devolve um V3: o ponteiro de retorno vai no primeiro argumento. */
static inline void velocity(V3 *out, Obj *o)
{
    VEnt *e = &o->vt[5];

    ((void (*)(V3 *, void *))e->fn)(out, VTHIS(o, e));
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void add_flags(Self *self, u32 bits)
{
    self->state |= bits;
    FUN_00188fd0(self, actor_get_flags(self) | 0x04000000);
}

#define PUSH(o, x, y, z, v)                                                    \
    {                                                                       \
        Obj *o_ = (o);                                                      \
        VEnt *e_ = &o_->vt[6];                                              \
        char *p_ = VTHIS(o_, e_);                                           \
        v3_set(&(v), x, y, z);                                               \
        ((void (*)(void *, Self *, V3 *))e_->fn)(p_, self, &(v));            \
    }

void FUN_0029c960(Self *self, u32 flags)
{
    VEnt *e;
    V3 v, t, u;

    FUN_00188fd0(self, actor_get_flags(self) | 0x1808200);
    e = &self->vt[6];
    ((void (*)(void *, f32))e->fn)(VTHIS(self, e), 4.0f);
    if (flags & 0x8000)
        add_flags(self, 0x20);
    if (flags & 0x20000)
        add_flags(self, 0xA0);
    if (flags & 0x40000)
        add_flags(self, 0x120);
    if (flags & 0x100000)
        self->state |= 0x200;
    if (0.0f <= speed_z(body(self)))
        add_flags(self, 0xA0);
    if (flags & 0x100)
        self->state |= 2;
    if (flags & 1) {
        self->spin.x = (FUN_00188c88(self) - 0.5f) * 124.0f;
        self->spin.y = (FUN_00188c88(self) - 0.5f) * 124.0f;
    }
    if (flags & 8) {
        self->spin.x = (FUN_00188c88(self) - 0.5f) * 224.0f;
        self->spin.y = (FUN_00188c88(self) - 0.5f) * 224.0f;
    }
    if (flags & 0x10) {
        self->spin.x = (FUN_00188c88(self) - 0.5f) * 324.0f;
        self->spin.y = (FUN_00188c88(self) - 0.5f) * 324.0f;
        PUSH(body(self), 0.0f, 0.0f, FUN_00188c88(self) * 480.0f, v);
    }
    if ((flags & 0x20) && speed_z(body(self)) < 0.0f)
        PUSH(body(self), 0.0f, 0.0f, FUN_00188c88(self) * 30.0f + 130.0f, v);
    if ((flags & 0x40) && speed_z(body(self)) < 0.0f)
        PUSH(body(self), 0.0f, 0.0f, FUN_00188c88(self) * 60.0f + 260.0f, v);
    if (flags & 2)
        self->timer = 2000;
    FUN_00181ce8(self);
    if (flags & 0x1000)
        self->state |= 4;
    else if (flags & 0x2000)
        self->state |= 8;
    if (flags & 0x4000)
        self->state |= 0x10;
    if (flags & 0x80) {
        self->state |= 1;
        if (!(self->state & 0x20))
            FUN_00181ef8(self);
    }
    if (D_003FAA60 & 0x100) {
        velocity(&v, body(self));
        if (400.0f < v.z)
            PUSH(body(self), 0.0f, 0.0f, 400.0f, t);
        {
            Obj *o = body(self);
            VEnt *f = &o->vt[6];
            char *p = VTHIS(o, f);
            V3 *pu = &u;

            velocity(pu, body(self));
            v3_set(&v, pu->x * 0.25f, u.y * 0.25f, u.z * 0.25f);
            ((void (*)(void *, Self *, V3 *))f->fn)(p, self, &v);
        }
        {
            V2 *s = &self->spin;

            s->x *= 0.5f;
            s->y *= 0.5f;
        }
    }
}
