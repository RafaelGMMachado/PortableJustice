/* FUN_0020bd40: a garra chega ao alvo: se ele está ao alcance, aplica o dano (com chance de atordoar e de
 * empurrar); depois encurta a corda e troca a animação do ator. Nomes são hipóteses. */
#include "../include/function_names.h"
asm(".extern D_003F8B64, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Mat { V3 x, y, z, p; } Mat;
typedef struct Node { V3 pos; V3 vel; } Node;

/* Corda (sistema de pontos). */
typedef struct Rope {
    s32 n;              /* 0x00 */
    s32 f4;
    f32 len;            /* 0x08 */
    char pC[8];
    Node *nodes;        /* 0x14 */
    V3 target;          /* 0x18 */
    s32 state;          /* 0x24 */
    char p28[0x58];
} Rope;

typedef struct Clip { s32 f0; s32 frames; } Clip;
typedef struct Track {
    Clip *clip;         /* 0x00 */
    char p4[0x14];
    f32 t;              /* 0x18 */
    char p1C[4];
} Track;

typedef struct Anim {
    s32 f0;
    s8 n;               /* 0x04 */
    char p5;
    u16 flags;          /* 0x06 */
    Track tracks[1];    /* 0x08 */
} Anim;

typedef struct V2 { f32 x, y; } V2;

typedef struct Actor {
    void *vt;           /* 0x000 */
    s16 ang;            /* 0x004 */
    char p6[0xA];
    u8 f10;             /* 0x010 */
    char p11[7];
    V2 half;            /* 0x018 */
    char p20[0xC];
    char *name;         /* 0x02C */
    char p30[0x3C];
    s32 f6C;            /* 0x06C */
    char p70[0x38];
    Anim anim;          /* 0x0A8 */
    char pD0[0x190];
    void **bank;        /* 0x260 */
    char p264[0x178];
    s32 f3DC;           /* 0x3DC */
} Actor;

/* SpellGrappleClaw. */
typedef struct Claw {
    s32 f0;
    u32 seed;           /* 0x04 */
    s32 level;          /* 0x08 */
    char *power;        /* 0x0C */
    Actor *owner;       /* 0x10 */
    s32 f14;
    s32 kind;           /* 0x18 */
    s32 f1C;
    s32 timer;          /* 0x20 */
    char p24[8];
    VE *vt;             /* 0x2C */
    void *model;        /* 0x30 */
    void *chain;        /* 0x34 */
    f32 delay;          /* 0x38 */
    s32 end;            /* 0x3C */
    s32 state;          /* 0x40 */
    Actor *target;      /* 0x44 */
    V3 pos;             /* 0x48 */
    Rope rope;          /* 0x54 */
    s32 trail;          /* 0xD4 */
    s32 flying;         /* 0xD8 */
    s32 fired;          /* 0xDC */
    s32 fE0;
    Clip *clip;         /* 0xE4 */
    s32 fE8;
    f32 dist;           /* 0xEC */
    s32 fF0;
    s32 tries;          /* 0xF4 */
} Claw;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFVS)(void *, s16);
typedef void (*PFVI)(void *, s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
/* Chamadas virtuais (vtable do g++ 2.95: s16 d, s16 i, função) */
static inline void *vptr(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vptr(o, 0x8))
#define ANG(o) vint(o, 0x18)
#define RADIUS(o) vflt(o, 0x28)
#define TALL(o) vflt(o, 0x38)
#define DRAWER(o) vptr(o, 0x138)

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

extern f32 sqrtf(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *handle_target(void *);
extern s64 actor_get_flags(void *);
static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

typedef struct Info { char p0[0x48]; u8 kind; } Info;

extern char D_003F89A8[], D_003D8E90[], D_003F89A0[], D_003D8E50[];
extern char *D_003A9DE8[];
extern struct { s32 n; } D_003F7F60;
extern s32 D_003F736C;
extern char *D_003F8B64;

extern void FUN_0018e298(s32);
extern f32 FUN_0019f790(Claw *);
extern void FUN_001acd30(Actor *, Actor *, char *);
extern f32 FUN_001ac028(s32, s32, Info *, char *, char *);
extern s32 lib_fixunssfsi(f32);
extern V3 FUN_001894d0(Actor *, s32);
extern void FUN_001ade60(V3 *, Actor *, Actor *, s32, f32);
extern s32 FUN_00163408(f32, f32, Actor *, Actor *, u32, s32, f32 *, s32 *, V3 *);
extern V3 FUN_0020b7d0(Claw *);
extern void FUN_00197080(Rope *, f32);
extern void FUN_00197400(Rope *);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, Clip **, f32);

static inline Actor *h_get(Actor **h) { return handle_target(h); }

static inline s32 level_of(s32 r)
{
    return (D_003F7F60.n >= 1 && D_003F7F60.n <= 5) ? D_003F7F60.n : r;
}
static inline f32 stat_of(Info *info, char *name, s32 r)
{
    return FUN_001ac028(0, info->kind, info, name, D_003A9DE8[(u8)level_of(r)]);
}
#define STAT(name) stat_of((Info *)(self->power + 0x308), name, self->level)

/* sorteio próprio do golpe, de 0 a 1 */
static inline s32 spell_rand(Claw *s)
{
    s->seed = s->seed * 0x19660D + 0x3C6EF35F;
    return s->seed >> 16;
}
static inline f32 spell_frand(Claw *s) { return spell_rand(s) * (1.0f / 65536.0f); }

static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline Actor *owner_of(Claw *c) { return c->owner; }
static inline void impact(V3 *p, Actor *by, Actor *to) { FUN_001ade60(p, by, to, 0, 12.0f); }
static inline void hurt(Actor *to, Actor *by, f32 dmg, f32 extra, u32 flags, V3 *push)
{
    FUN_00163408(dmg, dmg + dmg * extra, to, by, flags, 0, 0, 0, push);
}

void FUN_0020bd40(Claw *self)
{
    V3 d;
    V3 a;
    V3 b;
    V3 hand;
    Clip *clip;
    Actor **h = &self->target;
    f32 d2;
    f32 r;

    if (!*h) {
        self->state = 2;
        self->fE0 = 1;
        self->timer = D_003F736C + 20;
        return;
    }
    if (self->trail)
        FUN_0018e298(self->trail);
    v3_sub(&d, &self->pos, POS(self->owner));
    d2 = d.x * d.x + d.y * d.y;
    r = RADIUS(self->owner) + RADIUS(h_get(h)) + 24.0f;
    if (d2 <= r * r) {
        f32 dmg = FUN_0019f790(self);
        u32 flags;
        s32 i;

        FUN_001acd30(h_get(h), self->owner, self->power + 0x100);
        flags = 0x8000020;
        if (spell_frand(self) < STAT(D_003F89A8))
            flags = 0x8000820;
        if (spell_frand(self) < STAT(D_003D8E90)) {
            f32 push;

            flags |= 0x10000000;
            push = STAT(D_003F89A0) * 100.0f;
            a = d;
            v3_norm(&b, &a);
            v3_scale(&a, push);
            b = FUN_001894d0(self->owner, 2);
            impact(&b, owner_of(self), h_get(h));
            hurt(h_get(h), owner_of(self), dmg, STAT(D_003D8E50), flags, &a);
        } else {
            a = FUN_001894d0(self->owner, 2);
            impact(&a, owner_of(self), h_get(h));
            hurt(h_get(h), owner_of(self), dmg, STAT(D_003D8E50), flags, 0);
        }
        for (i = 99; i >= 0; i--)
            ;
    }
    hand = FUN_0020b7d0(self);
    v3_sub(&a, &self->pos, &hand);
    {
        Rope *rope = &self->rope;

        FUN_00197080(rope, v3_len(&a) * 0.5f);
        FUN_00197400(rope);
    }
    FUN_001f4ba0(self->owner, D_003F8B64, D_003F8B64, 0, 0x802, &clip, 0.1f);
    self->clip = clip;
    self->state = 2;
    self->owner->f6C = 0;
    if (vint(DRAWER(self->owner), 0x40) & 1)
        self->owner->f10 >>= 1;
    {
        void *o = DRAWER(self->owner);
        VE *e = VENT(o, 0x48);

        ((PFVI)e->f)((char *)o + e->d, 0);
    }
}
