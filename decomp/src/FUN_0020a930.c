/* FUN_0020a930: atualização por quadro da garra (SpellGrappleClaw): dispara a corda, puxa o ator até o alvo e
 * encerra o golpe. Nomes são hipóteses. */
#include "../include/function_names.h"
asm(".extern D_003F8B60, 4");
#include "../include/common.h"
#include "../include/ee_abi.h"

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
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

extern f32 sqrtf(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *handle_target(void *);
extern s64 actor_get_flags(void *);
static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

typedef struct Key { s32 a, b; } Key;
typedef s32 (*PFM)(void *, Key *, Key *, Key *);

extern char D_003DBD80[], D_003DBD98[], D_003DBDB0[], D_003DBDC0[], D_003DBDD0[], D_003F8B68[];
extern char D_006C52B0[];
extern u32 D_003F7278;
extern s32 D_003F736C;
extern char *D_003F8B60;
extern struct { s32 n; } D_003FABF4;
extern char **D_003F7540;
extern char Blocker_type[], GameObject_type[], Swingable_type[];

extern void FUN_0020a7e8(Claw *);
extern void FUN_0020bad0(Claw *);
extern void FUN_0020bd40(Claw *);
extern V3 FUN_0020b7d0(Claw *);
extern void FUN_001974f0(Rope *, f32);
extern void FUN_001970a8(Rope *, f32);
extern void FUN_001970f8(V3 *, Rope *, f32);
extern void FUN_00197080(Rope *, f32);
extern void FUN_00197400(Rope *);
extern void FUN_001977c8(Rope *, f32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 FUN_00108860(void *, void *, s32, s32);
extern void FUN_001adf40(V3 *, s32, s32, s32, s32, f32);
#ifdef __mips__
extern s32 FUN_00106a88(Anim *, Clip *, f32, s32);
#else
extern s32 FUN_00106a88(f32, Anim *, Clip *, s32);
#endif
extern s32 FUN_001c5118(Actor *, V3 *, s32 *);
extern s32 FUN_00186828(Actor *, V3 *, Actor *, s32, Actor **, s32);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern s32 FUN_00185af8(Actor *, Actor *, V2 *);
extern s32 FUN_001856a0(Actor *, Actor *, V2 *);
extern V3 FUN_001894d0(Actor *, s32);
#ifdef __mips__
extern void FUN_001ade60(V3 *, f32, Actor *, Actor *, s32);
#else
extern void FUN_001ade60(V3 *, Actor *, Actor *, s32, f32);
#endif
#ifdef __mips__
extern s32 FUN_00163408(Actor *, Actor *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#else
extern s32 FUN_00163408(f32, f32, Actor *, Actor *, u32, s32, f32 *, s32 *, V3 *);
#endif
extern void gads_manager_create(void);
extern Key *string_key_make(Key *, char *);

static inline Actor *h_get(Actor **h) { return handle_target(h); }
static inline void heading(V3 *r, Actor *o) { v3_set(r, FUN_00142c98(o->ang), FUN_00142d50(o->ang), 0.0f); }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_inc(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
static inline void v3_dec(V3 *v, V3 *a) { v->x -= a->x; v->y -= a->y; v->z -= a->z; }
static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }
static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static inline s32 irand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline f32 frand(void) { return irand() * (1.0f / 65536.0f); }
static inline f32 srand1(void) { return 2.0f * frand() - 1.0f; }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline Track *track_at(Anim *a, s32 i) { return &a->tracks[i]; }
static inline Track *top_track(Actor *o) { return track_at(&o->anim, o->anim.n - 1); }
#ifdef __mips__
static inline void rope_tip(V3 *out, V3 *o, Rope *r) { FUN_001970f8(o, r, 1.0f); *out = *o; }
#else /* FUN_001970f8 escreve a posição e a direção: 24 bytes */
static inline void rope_tip(V3 *out, V3 *o, Rope *r) { Node n; FUN_001970f8(&n.pos, r, 1.0f); *out = *o = n.pos; }
#endif
static inline f32 progress(Actor *o)
{
    s32 i = o->anim.n - 1;

    return o->anim.tracks[i].t / (f32)o->anim.tracks[i].clip->frames;
}
/* sem alvo, ou alvo morto. O asm vazio só impede o jump2 do gcc 2.95 de adiantar o resultado 1. */
static inline s32 is_dead(Actor **h)
{
    if (!*h) {
        __asm__("");
        return 1;
    }
    if (actor_get_flags(h_get(h)) & ((s64)0x8000 << 26))
        return 1;
    return 0;
}
static inline void *rtti(char *p, VE *vt, void *ti) { return lib_dynamic_cast(vt->f, ti, 1, p + vt->d, GameObject_type, p); }
#define DCAST(p, ti) ((p) && rtti((char *)(p), *(VE **)(p), ti))

static inline char **mgr(void)
{
    if (!D_003F7540)
        gads_manager_create();
    return D_003F7540;
}
#define QUERY(off, a, b, c, x, y, z) ({ \
    char **m_ = mgr(); \
    VE *e_ = VENT(m_, off); \
    char *self_ = (char *)m_ + e_->d; \
    FUN_001a74d8(a, x); \
    FUN_001a74d8(b, y); \
    FUN_001a74d8(c, z); \
    ((PFM)e_->f)(self_, a, b, c); })
static inline s32 query(s32 off, Key *a, Key *b, Key *c, char *x, char *y, char *z)
{
    char **m = mgr();
    VE *e = VENT(m, off);
    char *self = (char *)m + e->d;

    string_key_make(a, x);
    string_key_make(b, y);
    string_key_make(c, z);
    return ((PFM)e->f)(self, a, b, c);
}
static inline s32 gave_up(Claw *self, s32 max) { return ++self->tries > max; }
static inline void finish(Claw *self)
{
    VE *e = &self->vt[2];

    ((PFP)e->f)((char *)self + e->d);
}

/* os trechos dividem as mesmas vagas da pilha */
typedef union Slot { V3 v; Key k; s32 pad[4]; } Slot;
#ifdef __mips__
void SpellGrappleClaw_v4(Claw *self, V3 pos)
#else
void SpellGrappleClaw_v4(Claw *self, BYREF_PARAM(V3, pos))
#endif
#ifdef __mips__
{
#else
{ BYREF_LOCAL(V3, pos)
#endif
    V3 s1;
    V3 s2;
    V3 s3;
    Slot s4, s5, s6, s7, s8, s9, s10;

    FUN_0020a7e8(self);
    switch (self->state) {
    case 0:
        FUN_0020bad0(self);
        if (!self->fired && (self->owner->anim.flags & 0x80) && top_track(self->owner)->clip == self->clip) {
            s32 i;

            FUN_001974f0(&self->rope, self->delay);
            heading(&s1, self->owner);
            s2 = FUN_0020b7d0(self);
            v3_mul(&s3, &s1, 2.0f);
            v3_inc(&s2, &s3);
            s2.z += 2.0f;
            FUN_001a4640(lump_get_entry(*self->owner->bank, D_003DBD80, 1), &s2, 1.0f);
            for (i = 9; i >= 0; i--) {
                V3 *q = &s5.v;
                f32 dot;
                f32 k;

                v3_mul(&s3, &s1, 5.0f);
                s5.v.x = srand1();
                s5.v.y = srand1();
                s5.v.z = srand1();
                k = invsqrt(s5.v.x * s5.v.x + s5.v.y * s5.v.y + s5.v.z * s5.v.z);
                v3_scale(q, k);
                s4.v = *q;
                dot = v3_dot(&s4.v, &s1);
                s6.v = s1;
                v3_mul(&s5.v, &s6.v, dot);
                v3_dec(&s4.v, &s5.v);
                s7.v = s4.v;
                v3_mul(&s5.v, &s7.v, 2.0f);
                v3_inc(&s3, &s5.v);
                particle_add(D_006C52B0, &s2, &s3, 0.0f);
            }
            self->fired = 1;
            self->timer = ((struct { s32 n; } *)&D_003F736C)->n + (s32)(self->delay * 60.0f + 0.5f);
            return;
        }
        if (self->fired)
            self->flying = 1;
        if (self->fE8 && !FUN_00108860(&self->owner->anim, self->clip, self->fE8, 1))
            self->fE8 = 0;
        if (self->fired && D_003F736C >= self->timer) {
            Actor **h = &self->target;

            if (is_dead(h)) {
                Rope *r = &self->rope;

                FUN_001970a8(r, 0.0f);
                FUN_00197400(r);
                self->state = 2;
                self->fE0 = 1;
                self->timer = D_003F736C + 20;
            } else {
                Rope *r = &self->rope;
                void *snd;
                f32 blend = 0.05f;

                FUN_001adf40(POS(h_get(h)), vint(h_get(h), 0x58), vint(h_get(h), 0x48), 0, 1, 6.0f);
                snd = lump_get_entry(*self->owner->bank, D_003DBD98, 1);
                rope_tip(&s1, &s2, r);
                FUN_001a4640(snd, &s1, 1.0f);
                FUN_001977c8(r, blend);
                self->clip = lump_get_entry(*self->owner->bank, D_003F8B60, 1);
#ifdef __mips__
                FUN_00106a88(&self->owner->anim, self->clip, blend, 0x806);
#else
                FUN_00106a88(blend, &self->owner->anim, self->clip, 0x806);
#endif
                self->state = 1;
            }
        }
        break;
    case 1: {
        s32 x;
        Actor *hit;
        Actor *by;
        Actor **h;
        s32 res;
        f32 r;
        f32 len;

        FUN_0020bad0(self);
        if (progress(self->owner) < 0.5f)
            return;
        r = RADIUS(self->owner) + 6.0f;
        v3_sub(&s1, &self->pos, POS(self->owner));
        len = v3_len(&s1);
        h = &self->target;
        if (!*h || (actor_get_flags(h_get(h)) & 0x800000) || len <= r || gave_up(self, 180)) {
            FUN_0020bd40(self);
        } else {
            v3_scale(&s1, 1.0f / len);
            s2 = s1;
            v3_scale(&s2, 960.0f);
            if (D_003FABF4.n >= 2) {
                x = 0;
                if (FUN_001c5118(self->owner, &s2, &x))
                    FUN_0020bd40(self);
            }
            by = self->owner;
            hit = 0;
            res = FUN_00186828(by, &s2, by, 0, &hit, 0);
            if (res & 3) {
                Actor *o = hit;
                s32 ok = 1;

                if (o) {
                    if (o == h_get(h) || DCAST(o, Blocker_type)) {
                        FUN_0020bd40(self);
                        return;
                    }
                    if (RADIUS(o) > RADIUS(self->owner) * 2.0f) {

                        ((V2 *)&s3)->x = 0.0f;
                        ((V2 *)&s3)->y = 0.0f;
                        if (actor_get_flags(o) & 0x2000) {
                            if (FUN_00185af8(self->owner, o, (V2 *)&s3))
                                ok = 0;
                        } else {
                            if (FUN_001856a0(o, self->owner, (V2 *)&s3))
                                ok = 0;
                        }
                        if (ok) {
                            FUN_0020bd40(self);
                            return;
                        }
                    } else if (!(actor_get_flags(o) & ((s64)0x8000 << 20))) {

                        s3 = FUN_001894d0(self->owner, 2);
#ifdef __mips__
                        FUN_001ade60(&s3, 12.0f, self->owner, o, 0);
#else
                        FUN_001ade60(&s3, self->owner, o, 0, 12.0f);
#endif
#ifdef __mips__
                        FUN_00163408(o, self->owner, 50.0f, 50.0f, 0, 0, 0, 0, 0);
#else
                        FUN_00163408(50.0f, 50.0f, o, self->owner, 0, 0, 0, 0, 0);
#endif
                    }
                }
                if ((res & 5) && ok)
                    FUN_0020bd40(self);
            } else {
                Actor *t;
                s32 cls;
                f32 k;

                t = h_get(h);
                if (DCAST(t, Swingable_type))
                    return;
                if (QUERY(0x78, (Key *)&s3, &s4.k, &s5.k, D_003DBDB0, h_get(h)->name, D_003DBDC0)
                    && query(0x58, &s8.k, &s9.k, &s10.k, D_003DBDB0, h_get(h)->name, D_003DBDC0))
                    return;
                cls = 0;
                if (QUERY(0x78, (Key *)&s3, &s4.k, &s5.k, D_003DBDD0, h_get(h)->name, D_003F8B68))
                    cls = query(0x58, &s6.k, &s7.k, &s8.k, D_003DBDD0, h_get(h)->name, D_003F8B68);
                k = 1.0f;
                if (cls == 2)
                    return;
                if (cls == 1)
                    k = 0.5f;
                if (!(actor_get_flags(h_get(h)) & 0x1000)) {
                    v3_neg(&s3, &s1);
                    v3_scale(&s3, k * 16.0f * 60.0f);
                    FUN_00186828(h_get(h), &s3, h_get(h), 0, 0, 0);
                }
            }
        }
        break;
    }
    case 2: {
        Rope *r = &self->rope;

        if (!r->state)
            FUN_00197080(r, r->len * 0.5f);
        if (top_track(self->owner)->clip != self->clip) {
            finish(self);
            return;
        }
        if (self->fE0 && D_003F736C >= self->timer)
            finish(self);
        break;
    }
    }
}
