/* FUN_001eda30 (EffectGLHammer): atualizacao: o martelo gira em volta do heroi, sobe, desce, bate no chao e some.
   Devolve 0 se o efeito foi cancelado. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
asm(".extern D_003F8A60, 4");

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 ang;                /* 0x004 */
    char p006[0x25A];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 player;             /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x3A4];
    s32 action;             /* 0x784 */
} Actor;

typedef struct Mat33 { f32 v[9]; } Mat33;
typedef struct Mat34 { f32 v[9]; V3 pos; } Mat34;

/* EffectGLHammer (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Self {
    s32 f00;
    Handle owner;           /* 0x004 */
    char *vt;               /* 0x008 */
    Actor *hero;            /* 0x00C */
    s32 level;              /* 0x010 */
    void *obj;              /* 0x014 */
    void *tex;              /* 0x018 */
    V3 pos;                 /* 0x01C */
    V3 off;                 /* 0x028 */
    V3 dir;                 /* 0x034 */
    V3 axis;                /* 0x040 */
    V3 fwd;                 /* 0x04C */
    Mat34 mtx;              /* 0x058 */
    f32 ground;             /* 0x088 */
    s32 f8C;
    char trail[0x58];       /* 0x090 */
    char emitter[0x30];     /* 0x0E8 */
    V3 emitPos;             /* 0x118 */
    char p124[0x34];
    s32 state;              /* 0x158 */
    f32 ang;                /* 0x15C */
    f32 speed;              /* 0x160 */
    f32 scale;              /* 0x164 */
    f32 base;               /* 0x168 */
    f32 damage;             /* 0x16C */
    f32 f170;               /* 0x170 */
    f32 radius;             /* 0x174 */
    f32 len;                /* 0x178 */
    V3 org;                 /* 0x17C */
    V3 f188;                /* 0x188 */
    s32 f194;               /* 0x194 */
    s32 ticks;              /* 0x198 */
    s32 grow;               /* 0x19C */
    void *markTex;          /* 0x1A0 */
    void *markObj;          /* 0x1A4 */
    V3 mark;                /* 0x1A8 */
    s32 alpha;              /* 0x1B4 */
    s32 push;               /* 0x1B8 */
    s32 stun;               /* 0x1BC */
    f32 force;              /* 0x1C0 */
} Self;

typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

/* delete this: destrutor virtual com 3 */
static inline void self_delete(Self *self)
{
    if (self) {
        VE *e = (VE *)(self->vt + 0xA8);

        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
extern s32 D_003F75AC;
extern V3 D_004D5838;
extern s64 actor_get_flags(void *);
extern void *handle_target(void *);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *D_003F7368;
extern void *lib_memset(void *, s32, s32);
extern void FUN_00140f80(Mat33 *);
extern void FUN_001417d8(Mat33 *, s32, s16);
extern void FUN_001424a8(V3 *, Mat33 *, V3 *);
extern void FUN_00142640(V3 *, Mat34 *, V3 *);
extern f32 FUN_001b5610(void *, V3 *, f32);
extern void FUN_00173298(void *);
extern void FUN_001ee1d8(Self *);

extern struct { char *p; } D_003F8A60; /* objeto no C++ */

static inline const s32 *max_p(const s32 *a, const s32 *b) { return *a < *b ? b : a; }

static inline void v3_inc(V3 *r, V3 *a) { r->x += a->x; r->y += a->y; r->z += a->z; }

static inline s32 visible(Self *self) { return self->state != 4; }

/* espaco da pilha usado ora para a matriz, ora para tres vetores */
typedef union Tmp {
    Mat33 m;
    struct { V3 a; f32 p0; V3 b; f32 p1; V3 c; } v;
} Tmp;

s32 Power_EffectGLHammer_v2(Self *self)
{
    Tmp t;
    V3 d, e, f, g, h;
    s32 lvl, four;
    s32 axis;
    f32 k;

    if (D_003F75AC && ((actor_get_flags(self->hero) & 0x800000) || self->hero->action == 0xC)) {
        self_delete(self);
        return 0;
    }
    axis = 0;
    k = (f32)self->ticks / 25.0f;
    if (k > 1.0f)
        k = 1.0f;
    if (self->grow)
        self->ticks++;
    switch (self->state) {
    case 0:
        self->state = 1;
        FUN_001a43f8(lump_get_entry(self->hero->names[0], D_003F8A60.p, 1), handle_target(&self->owner), 1.0f);
        return 1;
    case 1: {
        s32 done = 0;

        if (self->ang >= 65534.0f)
            done = 1;
        if (self->ang < 49150.5f) {
            f32 c, s, r;

            t.v.a = self->fwd;
            self->pos = self->org;
            r = 18.0f;
            v3_set(&t.v.b, -t.v.a.y, t.v.a.x, 0.0f);
            c = FUN_00142c98((s32)self->ang);
            f = t.v.a;
            v3_mul(&e, &f, c);
            s = FUN_00142d50((s32)self->ang);
            h = t.v.b;
            v3_mul(&g, &h, s);
            v3_add(&d, &e, &g);
            v3_mul(&t.v.c, &d, r);
            v3_inc(&self->pos, &t.v.c);
        } else {
            self->grow = 1;
            four = 4;
            lvl = self->level + 1;
            v3_mul(&t.v.a, &self->fwd, self->len - *max_p(&lvl, &four) * 12.0f);
            self->off = t.v.a;
            v3_mul(&t.v.b, &self->off, k);
            v3_add(&t.v.a, &self->org, &t.v.b);
            self->pos = t.v.a;
        }
        axis = 2;
        if (done) {
            self->state = 2;
            self->speed = -1092.2333f;
            self->ang = 0.0f;
            self->off.z = 16.0f;
        }
        break;
    }
    case 2:
        self->speed *= 0.98f;
        v3_mul(&t.v.b, &self->off, k);
        v3_add(&t.v.a, &self->org, &t.v.b);
        self->pos = t.v.a;
        axis = 0;
        if (self->ang < -9830.101f) {
            self->state = 3;
            self->speed = 2184.4666f;
            self->off.z = -16.0f;
            v3_add(&t.v.a, &self->org, &self->off);
            self->ground = FUN_001b5610(D_003F7368, &t.v.a, 6.0f) - 6.0f;
        }
        break;
    case 3:
        self->speed *= 1.075f;
        v3_mul(&t.v.b, &self->off, k);
        v3_add(&t.v.a, &self->org, &t.v.b);
        self->pos = t.v.a;
        axis = 0;
        if (self->ang > 9830.101f || self->pos.z < self->ground) {
            self->state = 4;
            axis = -1;
            self->speed = 1456.3111f;
            self->ang = 0.0f;
            self->off = D_004D5838;
            FUN_001ee1d8(self);
        }
        break;
    case 4:
        axis = -1;
        self->alpha = self->ang / 65534.0f * 255.0f + 0.0f;
        if (self->ang > 65534.0f) {
            self_delete(self);
            return 1;
        }
        break;
    }
    if (axis >= 0) {
        lib_memset(&t.m, 0, 0x24);
        FUN_00140f80(&t.m);
        FUN_001417d8(&t.m, axis, (s32)self->ang % 65534);
        FUN_001424a8(&self->dir, &t.m, &self->axis);
        FUN_00142640(&self->dir, &self->mtx, &self->dir);
    }
    self->ang += self->speed;
    if (visible(self)) {
        t.v.c = self->dir;
        v3_mul(&t.v.b, &t.v.c, 36.0f);
        v3_sub(&t.v.a, &self->pos, &t.v.b);
        self->emitPos = t.v.a;
        FUN_00173298(self->emitter);
    }
    return 1;
}
