#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 delta; s16 pad; void *fn; } VEnt;
typedef struct { char *vt; } Obj;
typedef struct Cmd { s32 pad0[3]; char *vt; } Cmd;

typedef struct {
    char pad0[0x390];
    V3 v390;
} Sub;

typedef struct {
    s32 pad0;
    s32 pad4;
    s32 pad8;
    void *fC;
} Tgt;

typedef struct Actor {
    char *vt;              /* 0x000 */
    s16 f4;                /* 0x004 */
    char pad6[0xA];
    u8 b10;                /* 0x010 */
    char pad11[0x5B];
    s32 f6C;               /* 0x06C */
    char pad70[0x144];
    Tgt *f1B4;             /* 0x1B4 */
    char pad1B8[0x1B0];
    s32 id;                /* 0x368 */
    char pad36C[0x70];
    s32 f3DC;              /* 0x3DC */
    char pad3E0[0x8];
    s32 f3E8;              /* 0x3E8 */
    char pad3EC[0x1B];
    u8 b407;               /* 0x407 */
    char pad408[0x94];
    Sub *f49C;             /* 0x49C */
    char pad4A0[0x11C];
    s32 f5BC;              /* 0x5BC */
    char pad5C0[0x14];
    s32 f5D4;              /* 0x5D4 */
    char pad5D8[0x154];
    Cmd *cmd[22];          /* 0x72C */
    s32 cur;               /* 0x784 */
    s32 pad788;
    s32 f78C;              /* 0x78C */
} Actor;

typedef struct {
    s32 state;             /* 0x00 */
    char pad4[0x50];
    s32 f54;               /* 0x54 */
    s32 f58;               /* 0x58 */
    char pad5C[0x5C];
} Player;                  /* 0xB8 */

typedef struct { char pad[0x5AC]; } Voice;

typedef struct {
    s32 pad0[4];
    s32 buttons;           /* 0x10 */
} In;

typedef struct {
    Actor *actor;          /* 0x00 */
    s32 pad4;
    s32 f8;                /* 0x08 */
    s32 padC;
    s32 timer;             /* 0x10 */
    s32 pad14[2];
    s32 f1C;               /* 0x1C */
} Self;

extern Player D_006C2D60[];
extern Voice D_006C1DF8[];
extern struct { s32 n; } D_003F736C;
extern struct { f32 v; } D_003F737C;
extern s32 D_003FACF0[2];

extern void FUN_001ca228(Actor *a, f32 t);
extern short FUN_001be750(Voice *v, s32 which, s32 idx);
extern s32 FUN_001c7b58(Actor *me, void *who, u32 flags, f32 scale, V3 *at);
extern f32 FUN_00142c98(s32 angle);
extern f32 FUN_00142d50(s32 angle);
extern s32 FUN_00186828(Actor *self, V3 *vel, void *other, s32 flag, void *outHit, s32 dry);
extern s32 FUN_001ca4f0(Actor *a);
extern s32 FUN_001c5478(Actor *self, s32 mode, In *in, V3 *dir);

#define VENT(o, off) ((VEnt *)((o)->vt + (off)))
#define THIS(o, e) ((char *)(o) + (e)->delta)

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline f32 clampf(f32 x, f32 lo, f32 hi)
{
    if (x > hi)
        x = hi;
    else if (x < lo)
        x = lo;
    return x;
}

static inline s32 ne(s32 a, s32 b) { return a != b; }

static inline f32 cl(f32 x, f32 lo, f32 hi) { if (x > hi) return hi; if (x < lo) return lo; return x; }

static inline void try_cmd(Actor *a, s32 n)
{
    Cmd *m = a->cmd[a->cur];
    VEnt *e = VENT(m, 0x28);
    if (((s32 (*)(void *, s32))e->fn)(THIS(m, e), n))
        a->f78C = n;
}

void PlayerStateFalling_v3(Self *self, In *in)
{
    Player *pl = &D_006C2D60[self->actor->id];
    V3 v;
    V3 dir;
    V3 vel;
    V3 g;

    if (self->actor->f49C) {
        v3_set(&v, 0.0f, 0.309998f, 0.619996f);
        self->actor->f49C->v390 = v;
    }

    if (pl->state == 4 && self->actor->f5BC == 2) {
        if (self->actor->f3E8 == 0) {
            if (D_003F736C.n % 10 == 0) {
                Tgt *t;
                FUN_001ca228(self->actor, 0.0f);
                t = self->actor->f1B4;
                if (t) {
                    void *who = t->fC;
                    pl->f54 = pl->f58 = FUN_001be750(&D_006C1DF8[self->actor->id], 0, 1);
                    FUN_001c7b58(self->actor, who, 0x04000000, 0.0f, 0);
                }
            }
            if (D_003F736C.n >= self->f8 - 1) {
                VEnt *e = VENT(self->actor, 0x118);
                Obj *o = ((Obj *(*)(void *))e->fn)(THIS(self->actor, e));
                f32 z;
                e = VENT(o, 0x28);
                v = ((V3 (*)(void *))e->fn)(THIS(o, e));
                v.z -= D_003F737C.v * 4.5f * 0.016666668f;
                v.z = cl(v.z, -500.0f, 0.0f);
                {
                    VEnt *e2 = VENT(self->actor, 0x118);
                    Obj *o2 = ((Obj *(*)(void *))e2->fn)(THIS(self->actor, e2));
                    e2 = VENT(o2, 0x30);
                    ((void (*)(void *, Actor *, V3 *))e2->fn)(THIS(o2, e2), self->actor, &v);
                }
                {
                    Actor *a = self->actor;
                    f32 s = FUN_00142c98(a->f4);
                    f32 c = FUN_00142d50(a->f4);
                    vel.z = 0.0f;
                    v3_set(&dir, s * 4.0f, c * 4.0f, vel.z);
                    v3_set(&vel, dir.x * 60.0f, dir.y * 60.0f, vel.z);
                    FUN_00186828(self->actor, &vel, 0, 0, 0, 0);
                }
            }
        }
    } else {
        VEnt *e = VENT(self->actor, 0x118);
        Obj *o = ((Obj *(*)(void *))e->fn)(THIS(self->actor, e));
        VEnt *set = VENT(o, 0x30);
        char *that = THIS(o, set);
        V3 *r_ = &dir;
        VEnt *e2 = VENT(self->actor, 0x118);
        Obj *o2 = ((Obj *(*)(void *))e2->fn)(THIS(self->actor, e2));
        VEnt *get = VENT(o2, 0x28);
        ((void (*)(V3 *, void *))get->fn)(r_, THIS(o2, get));
        v3_set(&g, 0.0f, 0.0f, D_003F737C.v * 0.016666668f * 1.000995f);
        v3_sub(&v, &dir, &g);
        ((void (*)(void *, Actor *, V3 *))set->fn)(that, self->actor, &v);
    }

    FUN_001c5478(self->actor, (FUN_001ca4f0(self->actor) == 1 || FUN_001ca4f0(self->actor) == 4) ? 6 : 0, in, 0);

    if (self->f1C == 0) {
        if (pl->state == 2 && self->actor->f6C) {
            VEnt *e = VENT(self->actor, 0x8);
            V3 *pos = ((V3 *(*)(void *))e->fn)(THIS(self->actor, e));
            VEnt *e2 = VENT(self->actor, 0x138);
            Obj *o = ((Obj *(*)(void *))e2->fn)(THIS(self->actor, e2));
            e2 = VENT(o, 0x80);
            if (pos->z - ((f32 (*)(void *))e2->fn)(THIS(o, e2)) < 7.25f) {
                {
                    VEnt *e3 = VENT(self->actor, 0x138);
                    Obj *o3 = ((Obj *(*)(void *))e3->fn)(THIS(self->actor, e3));
                    VEnt *e4 = VENT(o3, 0x40);
                    if (((s32 (*)(void *))e4->fn)(THIS(o3, e4)) & 1)
                        self->actor->b10 >>= 1;
                }
                {
                    VEnt *e3 = VENT(self->actor, 0x138);
                    Obj *o3 = ((Obj *(*)(void *))e3->fn)(THIS(self->actor, e3));
                    VEnt *e4 = VENT(o3, 0x48);
                    ((void (*)(void *, s32))e4->fn)(THIS(o3, e4), 0);
                }
                self->actor->f6C = 0;
            }
        }
        {
            Actor *a = self->actor;
            if (a->f3DC == 0 && self->timer > 0) {
                if (pl->state == 4) {
                    if (!(in->buttons & D_003FACF0[a->id]))
                        goto done;
                } else {
                    if (!(in->buttons & D_003FACF0[a->id]))
                        goto done;
                    if (!((a->b407 ^ 1) & 1))
                        goto other;
                }
                {
                    s32 ok = 0;
                    s32 one = 1;
                    if (ne(FUN_001ca4f0(a), 1))
                        if (ne(FUN_001ca4f0(self->actor), 4))
                            ok = one;
                    if (ok) {
                        try_cmd(self->actor, 6);
                        self->actor->f5D4 = 1;
                    }
                }
                goto done;
            other:
                try_cmd(a, 6);
                self->actor->f5D4 = 1;
            done:;
            }
        }
    }

    if (--self->timer < 0)
        self->timer = 0;
}
