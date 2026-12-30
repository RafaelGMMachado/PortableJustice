/* FUN_00209e30: construtor de SpellGrappleClaw (base FUN_0019f2c8): escolhe o alvo à frente do ator, calcula o
 * ponto mirado e começa a animação do golpe. Nomes são hipóteses. */
#include "../include/function_names.h"
asm(".extern D_003F8B58, 4");
asm(".extern D_003F8B5C, 4");
#include "../include/common.h"
#include "../include/target_mask.h"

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

typedef struct Circle { V2 c; f32 r; } Circle;
typedef struct Box { V2 c; V2 half; V2 ax; V2 ay; f32 r; } Box;
typedef struct Info { char p0[0x48]; u8 kind; } Info;

extern VE D_003B95E8[];
extern char D_003DBD60[], D_003DBD70[], D_003F8978[];
extern char *D_003A9DE8[];
extern struct { s32 n; } D_003F7F60;
extern struct { s32 n; } D_003F736C;
extern s64 D_003F7D88;
extern char *D_003F8B58, *D_003F8B5C;

extern void Spell_construct(Claw *, s32, Actor *, char *, s32);
extern void handle_set(Actor **, Actor *);
extern void FUN_00196dc0(Rope *, s32, f32, f32, f32, f32);
extern void *lump_get_entry(void *, char *, s32);
extern f32 FUN_001ac028(s32, s32, Info *, char *, char *);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern Actor *FUN_001f4d80(Actor *, f32, f32, s32, f32, s32, s64, s32);
#else
extern Actor *FUN_001f4d80(Actor *, s32, s32, TargetMask, s32, f32, f32, f32);
#endif
extern void *lib_memset(void *, s32, s32);
extern s32 FUN_001873e0(V3 *, V3 *, s64, f32 *, V3 *, Actor **, f32, f32);
extern s32 FUN_00144680(Circle *, Box *, V2 *);
extern s32 FUN_001856a0(Actor *, Actor *, V2 *);
extern void FUN_0020bad0(Claw *);
#ifdef __mips__
extern void FUN_00106a88(Anim *, Clip *, f32, s32);
#else
extern void FUN_00106a88(f32, Anim *, Clip *, s32);
#endif
extern f32 FUN_0020b720(Claw *);
extern s32 FUN_001085f8(Clip *);
extern s32 FUN_00108660(Clip *, s32, f32);

static inline Actor *h_get(Actor **h) { return handle_target(h); }
static inline void h_init(Actor **h, Actor *o) { *h = 0; handle_set(h, o); }
static inline void heading(V3 *r, Actor *o) { v3_set(r, FUN_00142c98(o->ang), FUN_00142d50(o->ang), 0.0f); }

static inline s32 level_of(s32 r)
{
    return (D_003F7F60.n >= 1 && D_003F7F60.n <= 5) ? D_003F7F60.n : r;
}
static inline f32 stat_of(Info *info, char *name, s32 r)
{
    return FUN_001ac028(0, info->kind, info, name, D_003A9DE8[(u8)level_of(r)]);
}

static inline void v2_set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }
static inline void circle_init(Circle *c, V2 *p, f32 r) { c->c = *p; c->r = r; }
static inline void box_init(Box *b, V2 *c, V2 *h, f32 r, s32 ang, V2 *t)
{
    f32 s, k;

    b->c = *c;
    b->half = *h;
    b->r = r;
    s = FUN_00142c98(ang);
    k = FUN_00142d50(ang);
    v2_set(t, -k, s);
    b->ax = *t;
    v2_set(t, s, k);
    b->ay = *t;
}

/* O círculo de a (6 unidades menor) toca a caixa de b (idem)? */
static inline s32 touches(Actor *a, Actor *b, V2 *out)
{
    Circle c;
    V2 ta;
    Box box;
    V2 tb;
    V2 tc;
    V3 *x, *y;
    f32 r;
    Circle *pc;

    x = POS(a);
    y = POS(a);
    v2_set(&ta, x->x, y->y);
    circle_init(&c, &ta, RADIUS(a) - 6.0f);
    pc = &c;
    x = POS(b);
    y = POS(b);
    v2_set(&tb, x->x, y->y);
    r = RADIUS(b) - 6.0f;
    box_init(&box, &tb, &b->half, r, b->ang, &tc);
    return FUN_00144680(pc, &box, out);
}

Claw *SpellGrappleClaw_construct(Claw *self, s32 a1, s32 a2, s32 level, Actor *owner, char *power)
{
    V3 hit;
    Actor *found[32];
    union { V3 v; V2 n; } u;
    s64 mask;
    Actor **h = &self->target;
    f32 range;
    Actor *a;
    Clip *clip;
    V3 *d;

    Spell_construct(self, level, owner, power, 1);
    self->vt = D_003B95E8;
    h_init(h, 0);
    v3_set(&self->pos, 0.0f, 0.0f, 0.0f);
    FUN_00196dc0(&self->rope, 100, 10.0f, 288.0f, 100.0f, 0.5f);
    self->trail = 0;
    self->kind = 3;
    self->fF0 = 0;
    self->model = lump_get_entry(*self->owner->bank, D_003DBD60, 1);
    self->chain = lump_get_entry(*self->owner->bank, D_003DBD70, 1);
    range = stat_of((Info *)(self->power + 0x308), D_003F8978, self->level) * 12.0f;
    mask = D_003F7D88 | (((s64)0xA000 << 24) | 0x20200);
    FUN_00181bb8(&mask);
#ifdef __mips__
    handle_set(h, FUN_001f4d80(self->owner, 6.0f, range, self->owner->f3DC, 70.0f, 1, (s64)0x8000 << 21, 0));
#else
    handle_set(h, FUN_001f4d80(self->owner, self->owner->f3DC, 1, (s64)0x8000 << 21, 0, 6.0f, range, 70.0f));
#endif
    if (!*h)
#ifdef __mips__
        handle_set(h, FUN_001f4d80(self->owner, 6.0f, range, self->owner->f3DC, 70.0f, 1, (s64)0x8000 << 18, 0));
#else
        handle_set(h, FUN_001f4d80(self->owner, self->owner->f3DC, 1, (s64)0x8000 << 18, 0, 6.0f, range, 70.0f));
#endif
    v3_set(&hit, 0.0f, 0.0f, 0.0f);
    lib_memset(found, 0, 0x80);
    {
        V3 *q = POS(self->owner);
        f32 r;

        heading(&u.v, self->owner);
        d = &u.v;
        r = RADIUS(self->owner);
        FUN_001873e0(q, d, (s64)0x9000 << 21, &self->dist, &hit, found, r, 120.0f);
    }
    FUN_00181bd0();
    a = found[0];
    if (a && !(actor_get_flags(a) & ((s64)0x8000 << 24)) && self->dist > 6.0f && self->dist < range)
        handle_set(h, a);
    if (self->target) {
        v2_set(&u.n, 0.0f, 0.0f);
        if (actor_get_flags(h_get(h)) & 0x2000) {
            Actor *o = self->owner;

            if (touches(o, h_get(h), (V2 *)d))
                handle_set(h, 0);
        } else {
            if (FUN_001856a0(h_get(h), self->owner, (V2 *)d))
                handle_set(h, 0);
        }
    }
    {
        V3 off;
        V3 dir;
        V3 *q = POS(self->owner);

        heading(&dir, self->owner);
        v3_mul(&off, &dir, range);
        v3_add(&u.v, q, &off);
        self->pos = u.v;
        self->pos.z += TALL(self->owner) * 0.5f;
    }
    FUN_0020bad0(self);
    if (self->owner->f3DC)
        clip = lump_get_entry(*self->owner->bank, D_003F8B58, 1);
    else
        clip = lump_get_entry(*self->owner->bank, D_003F8B5C, 1);
#ifdef __mips__
    FUN_00106a88(&self->owner->anim, clip, 0.2f, 0x806);
#else
    FUN_00106a88(0.2f, &self->owner->anim, clip, 0x806);
#endif
    self->clip = clip;
    self->delay = FUN_0020b720(self);
    if (self->delay > 0.33f)
        self->delay = 0.33f;
    self->timer = D_003F736C.n + (s32)(self->delay * 60.0f + 0.5f) + FUN_001085f8(clip);
    self->end = D_003F736C.n + FUN_001085f8(clip);
    self->state = 0;
    self->fired = 0;
    self->flying = 0;
    self->fE0 = 0;
    self->tries = 0;
    self->fE8 = FUN_00108660(self->clip, 3, 0.15f);
    return self;
}
