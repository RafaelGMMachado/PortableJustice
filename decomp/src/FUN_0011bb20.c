/* Construtor derivado de FUN_0011b358: solta de 15 a 24 particulas (tipo 0xA) em volta do dono, toca
 * o efeito e o som e se destroi (hipotese). Molde da irma FUN_0011c298. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct H { void *p; } H;
/* Handle local: o alinhamento de 16 deixa o struct na pilha desde a declaracao (slot sp+0). */
typedef struct HLocal { H h; } __attribute__((aligned(16))) HLocal;

struct VE { s16 d; s16 i; void *f; };

typedef struct Box {
    V2 center;      /* 0x00 */
    V2 half;        /* 0x08 */
    V2 ax[2];       /* 0x10 */
    f32 radius;     /* 0x20 */
} Box;

typedef struct Ent {
    char p0[0x11];
    u8 height;      /* 0x11 */
    char p12[6];
    V2 half;        /* 0x18 */
} Ent;

typedef struct Obj {
    s32 f0;             /* 0x00 */
    H h;                /* 0x04, handle do dono */
    void *vt;           /* 0x08 */
} Obj;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = (struct VE *)(*(char **)o_ + (off)); ((T)e_->f)(o_ + e_->d); })

extern char D_003B54F8[];
extern char D_003F7208[];
extern char D_003CAB28[];
extern u32 D_003F7278;

extern void Effect_construct(Obj *, void *);
extern void EffectBurstIceChunks_destroy(Obj *, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_001509a0(u32, V3 *, V3 *);
extern void FUN_00157da0(void *, void *, V3 *, s32, f32, f32, s32, s32);
extern void list_free_all(H *);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_00180d48(void *);
extern s64 actor_get_flags(void *);
extern void FUN_001a4640(void *, V3 *, f32);
extern void handle_set(H *, void *);
extern void *handle_target(H *);

static inline s32 imin(s32 a, s32 b)
{
    return a < b ? a : b;
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 rndf(void)
{
    return (f32) (s32) rnd() * 0.000015258789f;
}

static inline f32 jitter(f32 r, f32 a, f32 b)
{
    return r * a * 0.5f - b * 0.25f;
}

static inline void hinit(H *h)
{
    h->p = 0;
}

static inline void *hget(H *h)
{
    return handle_target(h);
}

static inline void v2_set(V2 *r, f32 x, f32 y)
{
    r->x = x;
    r->y = y;
}

static inline void v2_ref(V2 *r, f32 *x, f32 *y)
{
    v2_set(r, *x, *y);
}

static inline void box_init(Box *b, V2 *center, f32 radius, V2 *half, s32 ang)
{
    f32 c;
    f32 s;
    V2 t;

    b->center = *center;
    b->half = *half;
    b->radius = radius;
    c = FUN_00142c98(ang);
    s = FUN_00142d50(ang);
    v2_set(&t, -s, c);
    b->ax[0] = t;
    v2_set(&t, c, s);
    b->ax[1] = t;
}

static inline void v2_scale(V2 *r, V2 *p, f32 k)
{
    v2_set(r, p->x * k, p->y * k);
}

static inline void fswap(f32 *a, f32 *b)
{
    f32 t = *a;
    *a = *b;
    *b = t;
}

static inline void box_random(V2 *r, Box *b)
{
    f32 u;
    f32 v;
    f32 t;
    V2 a;
    V2 d;

    u = 2.0f * (rndf() - 0.5f);
    v = rndf();
    if (v < 0.5f)
        v = -0.9f;
    else
        v = 0.9f;
    if (b->half.x < b->half.y)
        fswap(&u, &v);
    if (rnd() > 0xC000)
        fswap(&u, &v);
    v2_scale(&a, &b->ax[0], u * b->half.x);
    v2_scale(&d, &b->ax[1], v * b->half.y);
    v2_set(r, a.x + d.x, a.y + d.y);
}

Obj *EffectBurstIceChunks_construct(Obj *self, void *actor, s32 kind)
{
    HLocal h;
    V3 pos;
    union {
        V3 vel;
        Box box;
    } u;
    s32 num;
    s32 max;
    s32 i;
    s32 n;

    Effect_construct(self, actor);
    self->vt = D_003B54F8;
    max = FUN_00180d48(VCALL(PFP, VCALL(PFP, handle_target(&self->h), 0x138), 0x10));
    num = imin(kind, max);
    hinit(&h.h);
    handle_set(&h.h, handle_target(&self->h));
    n = (u16) (rnd() % (u32) 10) + 15;
    for (i = 0; i < n; i++) {
        pos = *(V3 *) VCALL(PFP, hget(&h.h), 0x8);
        pos.z += (f32) ((Ent *) hget(&h.h))->height * 0.5f * rndf();
        if (!(actor_get_flags(hget(&h.h)) & 0x2000)) {
            pos.x += jitter(rndf(), VCALL(PFF, hget(&h.h), 0x28), VCALL(PFF, hget(&h.h), 0x28));
            pos.y += jitter(rndf(), VCALL(PFF, hget(&h.h), 0x28), VCALL(PFF, hget(&h.h), 0x28));
        } else {
            V2 c;
            f32 radius;
            Ent *e;

            v2_ref(&c, &((V3 *) VCALL(PFP, hget(&h.h), 0x8))->x, &((V3 *) VCALL(PFP, hget(&h.h), 0x8))->y);
            radius = VCALL(PFF, hget(&h.h), 0x28);
            e = (Ent *) hget(&h.h);
            box_init(&u.box, &c, radius, &e->half, VCALL(PFI, hget(&h.h), 0x18));
            box_random(&c, &u.box);
            pos.x += c.x;
            pos.y += c.y;
        }
        u.vel.x = 0.0f;
        u.vel.y = 0.0f;
        u.vel.z = 0.0f;
        FUN_001509a0(0xA, &pos, &u.vel);
    }
    {
        void *anim;
        void *model;

        anim = VCALL(PFP, VCALL(PFP, handle_target(&self->h), 0x138), 0x10);
        model = VCALL(PFP, VCALL(PFP, VCALL(PFP, handle_target(&self->h), 0x120), 0x40), 0x58);
        pos = *(V3 *) VCALL(PFP, handle_target(&self->h), 0x8);
        FUN_00157da0(anim, model, &pos, VCALL(PFI, handle_target(&self->h), 0x18), 1.0f, 0.0f, 0, num);
    }
    {
        void *snd;

        snd = lump_get_entry(D_003F7208, D_003CAB28, 1);
        pos = *(V3 *) VCALL(PFP, hget(&h.h), 0x8);
        FUN_001a4640(snd, &pos, 1.0f);
    }
    if (self != 0) {
        EffectBurstIceChunks_destroy(self, 3);
    }
    list_free_all(&h.h);
    return self;
}
