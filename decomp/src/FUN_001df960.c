/* Atualizacao por quadro do parceiro controlado pela IA: efeitos, comandos e estado. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;
typedef struct VEnt { s16 delta; s16 index; void (*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Hero {
    VEnt *vt;
    char p4[0x3DC - 4];
    s32 f3DC;
    char p3E0[0x784 - 0x3E0];
    s32 f784;
} Hero;
typedef struct Input { char p0[0x18]; V2 dir; } Input;
typedef struct Self {
    VEnt *vt;
    char p4[0x6C - 4];
    char f6C[0x94 - 0x6C];
    char f94[0x124 - 0x94];
    V3 goal;
    V3 last;
    Hero *hero;
    s32 f140;
    Input *input;
    char p148[4];
    s32 h14C;
    V2 aim;
    s32 f158;
    s32 state;
    char p160[0x16C - 0x160];
    s32 wait;
    s32 timer;
    s32 moving;
    char p178[0x1EC - 0x178];
    s32 h1EC;
    s32 f1F0;
} Self;
typedef struct Cmd {
    Hero *hero;
    f32 scale;
    s32 a;
    s32 b;
    s32 c;
    s16 d;
    V2 move;
} Cmd;

extern f32 D_006BC800[];

extern void FUN_001df700(Self *);
extern void FUN_001e0238(Self *);
extern s32 FUN_001c76f0(Hero *);
extern f32 FUN_001cc7b0(Hero *);
extern void FUN_00181bb8(u64 *);
#ifdef __mips__
extern void FUN_001c9ed0(Hero *, s32, s64, s32, f32, f32, f32);
#else
extern void FUN_001c9ed0(Hero *, s32, TargetMask, s32, f32, f32, f32);
#endif
extern void FUN_00181bd0(void);
extern void *handle_target(void *);
extern s64 actor_get_flags(void *);
extern void handle_set(void *, void *);
extern void FUN_001e0f58(Self *, s32);
extern void FUN_001e3830(void *, Hero *, s32, V3 *);
extern void FUN_001dfea0(Self *);
extern void FUN_001e0188(Self *);
extern void FUN_001df730(Self *);
extern void FUN_001e0bb0(Self *);
extern s32 FUN_001e0358(Self *, V3 *);
extern void StandardTarget_v5(void *, s32);
extern void FUN_001df2f0(Self *, s32);
extern s32 FUN_001e0228(Self *, s32);
extern s32 FUN_001e0710(Self *, void *);
extern s32 lib_fixunssfsi(f32);
extern f32 fabsf(f32);

#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))_o->vt[n].fn)((char *)_o + _o->vt[n].delta); })

static inline Obj *brain(Hero *h)
{
    return VC(Obj *, VC(Obj *, h, 36), 12);
}

static inline void vel_to(V3 *r, Obj *o)
{
    ((void (*)(V3 *, void *))o->vt[5].fn)(r, (char *)o + o->vt[5].delta);
}

static inline void cmd_init(Cmd *c, Hero *h)
{
    c->hero = h;
    c->scale = 1.0f;
    c->a = 0;
    c->b = 0;
    c->c = 0;
    c->d = 0;
    c->move.x = 0;
}

static inline void v2set(V2 *r, f32 x, f32 y)
{
    r->x = x;
    r->y = y;
}

static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}

static inline void normalize2(V2 *v)
{
    f32 k = rsqrt_approx(v->x * v->x + v->y * v->y);

    v->x *= k;
    v->y *= k;
}

static inline f32 dot2(V2 *a, V2 *b)
{
    return a->x * b->x + a->y * b->y;
}

void StandardPlayerBot_v2(Self *self)
{
    f32 k;
    union { V3 v; V2 d; } u;
    s32 *h;

    if (!self->hero) {
        VEnt *e = &self->vt[1];

        ((void (*)(void *, s32))e->fn)((char *)self + e->delta, self->f158);
    }
    FUN_001df700(self);
    if (!self->f1F0) {
        s32 t = self->hero->f784;

        if (t == 0 || t == 8)
            FUN_001e0238(self);
    }
    if (FUN_001c76f0(self->hero))
        self->moving++;
    else
        self->moving = 0;
    h = &self->h1EC;
    k = FUN_001cc7b0(self->hero);
    {
        u64 v = 0xAC00800300ULL;

        FUN_00181bb8(&v);
    }
    FUN_001c9ed0(self->hero, self->hero->f3DC, (s64)1 << 36, 0, 0.0f, k, 80.0f);
    FUN_00181bd0();
    if (self->h1EC) {
        if (actor_get_flags(handle_target(h)) & 0x800000)
            handle_set(h, 0);
    }
    FUN_001e0f58(self, 1);
    u.v = self->goal;
    FUN_001e3830(self->f94, self->hero, self->f140, &u.v);
    if (self->wait > 0) {
        self->wait--;
        FUN_001dfea0(self);
    }
    FUN_001e0188(self);
    {
        Cmd cmd;
        Obj *o;
        VEnt *e;

        cmd_init(&cmd, self->hero);
        o = brain(self->hero);
        e = &o->vt[4];
        ((void (*)(void *, Cmd *, void *, s32))e->fn)((char *)o + e->delta, &cmd, self->f6C, 1);
    }
    switch (self->state) {
    case 0:
        break;
    case 1:
        FUN_001df730(self);
        FUN_001e0bb0(self);
        break;
    case 4:
        FUN_001df730(self);
        if (VC(s32, brain(self->hero), 3)) {
            s32 ok;

            vel_to(&u.v, brain(self->hero));
            ok = FUN_001e0358(self, &u.v);

            ok ^= 1;
            if (ok) {
                StandardTarget_v5(self->f6C, 0);
                FUN_001df2f0(self, 0);
            }
            if (FUN_001e0228(self, 0x3C)) {
                VC(void, brain(self->hero), 2);
                StandardTarget_v5(self->f6C, 0);
                FUN_001df2f0(self, 0);
            }
        } else {
            FUN_001df2f0(self, 0);
        }
        break;
    case 2:
        {
            s32 *t = &self->h14C;

            if (*t && FUN_001e0710(self, handle_target(t)))
                break;
        }
        FUN_001df2f0(self, 0);
        break;
    case 3:
    case 7:
        if (--self->timer <= 0) {
            FUN_001df2f0(self, 0);
        } else {
            V2 back;
            V2 side;
            V2 n;
            V2 r;
            Input *in;

            u.d = self->aim;
            v2set(&n, D_006BC800[2], D_006BC800[5]);
            in = self->input;
            normalize2(&n);
            side = n;
            v2set(&back, -side.x, -side.y);
            v2set(&side, side.y, -side.x);
            v2set(&r, dot2(&u.d, &side), dot2(&u.d, &back));
            if (fabsf(r.x) < 0.1f)
                r.x = 0.0f;
            if (fabsf(r.y) < 0.1f)
                r.y = 0.0f;
            in->dir.x = r.x;
            in->dir.y = r.y;
        }
        break;
    }
    self->last = *VC(V3 *, self->hero, 1);
}
