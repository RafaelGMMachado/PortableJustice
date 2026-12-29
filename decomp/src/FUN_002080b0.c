/* FUN_002080b0 (SpellBatSwarm), estado 0: no evento da animação, lança o projétil da mão do dono e passa ao estado 1.
 * Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Slot { void *anim; char p4[0x1C]; } Slot;

typedef struct Pool {
    char p0[4];
    s8 n;                   /* 0x04 */
    char p5;
    u16 flags;              /* 0x06 */
    Slot s[1];              /* 0x08 */
} Pool;

typedef struct Owner {
    char *vt;               /* 0x000 */
    char p4[0xA4];
    Pool pool;              /* 0x0A8 */
    char pD0[0x190];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x3A4];
    s32 action;             /* 0x784 */
} Owner;

typedef struct Info {
    char p0[0x48];
    u8 kind;                /* 0x48 */
} Info;

typedef struct Def {
    char p0[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Handle { void *p; } Handle;

typedef struct SpellBatSwarm {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    char *vt;               /* 0x2C */
    s32 state;              /* 0x30 */
    s32 time;               /* 0x34 */
    s32 limit;              /* 0x38 */
    s32 waves;              /* 0x3C */
    f32 radius;             /* 0x40 */
    f32 range;              /* 0x44 */
    s32 follow;             /* 0x48 */
    Handle swarm;           /* 0x4C */
    Handle target;          /* 0x50 */
    Handle shot;            /* 0x54 */
    V3 v58;                 /* 0x58 */
    V3 v64;                 /* 0x64 */
    V3 pos;                 /* 0x70 */
    void *anim;             /* 0x7C */
    s32 ev;                 /* 0x80 */
} SpellBatSwarm;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline void *m_10(void *o) { VE *e = VENT(o, 0x10); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }
static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }

static inline void self_v(SpellBatSwarm *self, s32 off)
{
    VE *e = (VE *)(self->vt + off);

    ((void (*)(void *))e->f)((char *)self + e->d);
}

typedef void (*PFR)(V3 *, void *);
typedef void (*PFVP)(void *, void *, V3 *);
typedef struct Params { f32 speed; } Params;
typedef struct Weapon { s32 f0; Params *params; } Weapon;
typedef struct Proj {
    char *vt;               /* 0x00 */
    char p4[0x54];
    Weapon *weapon;         /* 0x58 */
} Proj;

extern char D_003DBAC0[], D_003DBAD0[], D_003DBAE0[], D_003DBAF8[];

extern s32 FUN_00108860(Pool *, void *, s32, s32);
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *lump_get_entry(char *, char *, s32);
extern void *FUN_0017b380(s32);
extern Proj *ActorProjectile_construct_0027c0a8(void *, Owner *, V3 *, s16, V3 *, void *, void *, s32, void *);
extern void handle_set(Handle *, void *);
extern void *handle_target(Handle *);
extern f32 FUN_0019f790(SpellBatSwarm *);
extern void FUN_0027d468(Proj *, f32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern char *FUN_001c0498(s32);
extern s32 FUN_001a4640(void *, V3 *, f32);

static inline void *o_118(void *o) { VE *e = VENT(o, 0x118); return ((PFP)e->f)((char *)o + e->d); }
static inline void o_turn(void *o, s32 a) { VE *e = VENT(o, 0x20); ((void (*)(void *, s32))e->f)((char *)o + e->d, a); }
static inline Proj *shoot(void *m, Owner *o, V3 *p, V3 *d, void *a, void *b, s32 w, void *n)
{
    return ActorProjectile_construct_0027c0a8(m, o, p, 0, d, a, b, w, n);
}
static inline V3 *v3_scaled(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); return r; }

void FUN_002080b0(SpellBatSwarm *self)
{
    V3 org;
    V3 a;
    V3 vel;
    V3 dir;

    if (self->ev && !FUN_00108860(&self->o->pool, self->anim, self->ev, 1)) {
        Proj *shot;
        s32 ang;

        self->ev = 0;
        v3_set(&org, 0.0f, 0.0f, 0.0f);
        {
            void *m = m_10(o_138(self->o));

            a = *o_pos(self->o);
            FUN_0017e2c0(m, BYREF_ARG(a), o_yaw(self->o), &self->o->pool, 0, &org, 0, 1.0f);
        }
        ang = o_yaw(self->o);
        {
            f32 s = FUN_00142c98(ang);
            f32 c = FUN_00142d50(ang);

            v3_set(&a, s, c, 0.0f);
        }
        {
            void *m1 = lump_get_entry(self->o->names[0], D_003DBAC0, 1);
            void *m2 = lump_get_entry(self->o->names[0], D_003DBAD0, 1);

            shot = shoot(FUN_0017b380(0xD0), self->o, &org, &a, m1, m2, 50, D_003DBAE0);
        }
        handle_set(&self->shot, shot);
        o_turn(shot, ang);
        {
            char *q = o_118(shot);
            V3 *pt;
            VE *e = VENT(q, 0x30);
            char *t = q + e->d;
            void *who = handle_target(&self->shot);
            void *w;
            char *r;
            VE *g;

            pt = &dir;
            w = handle_target(&self->shot);
            r = o_118(w);
            g = VENT(r, 0x28);

            ((PFR)g->f)(pt, r + g->d);
            ((PFVP)e->f)(t, who, v3_scaled(&vel, &dir, 500.0f));
        }
        shot->weapon->params->speed = 500.0f;
        FUN_0027d468(shot, FUN_0019f790(self));
        FUN_00188fd0(shot, (actor_get_flags(shot) & (((s64)(s32)0x87FFFFFF << 6) | 0x3F)) | ((s64)0x8000 << 20));
        self->limit = 0;
        self->state = 1;
        self->time = 0;
        self->f18 = 0;
        self_v(self, 0x30);
        FUN_001a4640(lump_get_entry(FUN_001c0498(2), D_003DBAF8, 1), &org, 1.0f);
    }
}
