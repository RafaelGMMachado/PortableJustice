/* FUN_002b4538: notifica o alvo do impacto, dispara os projeteis pendentes da rajada e desliga o
 * efeito quando o ataque termina. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;

typedef struct Flag {
    char pad0[0xC];
    s32 fC;
} Flag;

typedef struct Self {
    struct VEnt *vt;        /* 0x00 */
    char pad4[0xC4];
    s16 fC8;                /* 0xC8 */
    s16 fCA;                /* 0xCA */
    s16 fCC;                /* 0xCC */
    char padCE[0x1A];
    s8 shots;               /* 0xE8 */
    char padE9[0x13];
    s32 fFC;                /* 0xFC */
    s32 f100;               /* 0x100 */
    char pad104[0x20];
    void *sound;            /* 0x124 */
} Self;

typedef struct Msg {
    Self *owner;            /* 0x00 */
    f32 scale;              /* 0x04 */
    V3 dir;                 /* 0x08 */
    s16 f14;                /* 0x14 */
    s32 f18;                /* 0x18 */
    s32 f1C;
} Msg;

typedef struct Ref {
    void *p;
} Ref;

typedef struct Shot {
    Ref owner;              /* 0x00 */
    Ref target;             /* 0x04 */
    f32 speed;              /* 0x08 */
    s32 fC;
    s32 v[5];               /* 0x10 */
    s32 f24;                /* 0x24 */
} Shot;

extern void FUN_00181f50(Self *, s32);
extern void FUN_0026c7b8(Self *);
extern void FUN_00258758(Self *, Msg *);
extern void handle_set(Ref *, void *);
extern void FUN_00380f70(Shot *, s32);
extern void FUN_00182110(Self *);
extern s32 FUN_002a0df0(void *);
extern void FUN_002a0d08(void *, s32);

#define VCALL0(o, n, type) \
    (((type (*)(void *))(o)->vt[n].fn)((char *)(o) + (o)->vt[n].delta))

static inline void v3set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void msg_init(Msg *m, Self *owner)
{
    m->owner = owner;
    m->scale = 1.0f;
    v3set(&m->dir, 0.0f, 0.0f, 0.0f);
    m->f14 = 0;
    m->f18 = 0;
}

static inline void ref_init(Ref *r, void *o)
{
    r->p = 0;
    handle_set(r, o);
}

static inline void shot_init(Shot *s, Self *self)
{
    ref_init(&s->owner, self);
    ref_init(&s->target, 0);
    s->speed = 0.0f;
    s->v[0] = 0;
    s->v[1] = 0;
    s->v[2] = 0;
    s->v[3] = 0;
    s->v[4] = 0;
    s->f24 = 1;
}

static inline s32 busy(Flag *f)
{
    s32 r = 0;

    if (f != 0)
        r = f->fC != 0;
    return r;
}

void APCSpawnerCar_v23(Self *self)
{
    Msg msg;
    Obj *o;

    msg_init(&msg, self);
    {
        Obj *t = VCALL0(self, 36, Obj *);
        struct VEnt *e;
        char *p;

        o = VCALL0(t, 8, Obj *);
        e = &o->vt[2];
        p = (char *)o + e->delta;
        {
            Obj *u = VCALL0(self, 42, Obj *);

            ((void (*)(void *, Msg *, f32))e->fn)(p, &msg, VCALL0(u, 13, f32));
        }
    }
    {
        Obj *t = VCALL0(self, 38, Obj *);

        if (VCALL0(t, 9, s32) == 0) {
            FUN_00181f50(self, 0x258);
        }
    }
    if (self->f100) {
        Obj *t = VCALL0(self, 38, Obj *);

        if (busy(*VCALL0(t, 6, Flag **))) {
            FUN_0026c7b8(self);
        }
    }
    FUN_00258758(self, &msg);
    while (self->shots && self->fCA != self->fC8) {
        Shot s;

        shot_init(&s, self);
        s.speed = self->fCC;
        ((void (*)(void *, Shot *))self->vt[30].fn)((char *)self + self->vt[30].delta, &s);
        self->shots--;
        FUN_00380f70(&s, 2);
    }
    if (self->fFC) {
        FUN_00182110(self);
    }
    {
        Obj *t = VCALL0(self, 38, Obj *);
        s32 done = VCALL0(t, 10, s32);

        if (done == 0) {
            Obj *u = VCALL0(self, 38, Obj *);

            done = VCALL0(u, 9, s32);
        }
        if (done) {
            void *snd = self->sound;

            if (FUN_002a0df0(snd)) {
                FUN_002a0d08(snd, 0);
            }
        }
    }
}
