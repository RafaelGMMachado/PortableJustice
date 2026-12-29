/* FUN_001d5ac8: agarrao no ar: o heroi sobe e desliza ate o alvo (0), golpeia no quadro do impacto (1) e, ao
 * terminar (3), solta as animacoes e volta ao estado normal. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;
typedef struct Key { s32 a, b; } Key;
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Clip { void *key; void *res; } Clip;
typedef struct Sub { char p0[0xC]; char *vt; } Sub;

typedef struct Slot {       /* 0x20 */
    void *a;
    void *b;
    f32 time;               /* 0x08 */
    f32 rate;               /* 0x0C */
    f32 weight;             /* 0x10 */
    f32 fade;               /* 0x14 */
    s32 g;
    s16 flags;              /* 0x1C */
    s16 i;
} Slot;

typedef struct Pool {
    void *owner;
    s8 count;               /* 0x04 */
    s8 max;
    u16 flags;
    Slot s[13];             /* 0x08 */
} Pool;

typedef struct Obj {
    char *vt;
    char p4[0xA4];
    Pool pool;              /* 0x0A8 */
    char p250[0x10];
    Clip *clips;            /* 0x260 */
    char p264[0x104];
    s32 idx;                /* 0x368 */
    char p36C[0x60];
    s32 f3CC;
    char p3D0[0x35C];
    Sub *sub[22];           /* 0x72C */
    s32 cur;                /* 0x784 */
    char p788[4];
    s32 state;              /* 0x78C */
} Obj;

struct Q;

typedef struct Self {
    Obj *obj;
    s32 start;              /* 0x04 */
    s32 end;                /* 0x08 */
    s32 fC;
    struct Q *ref;          /* 0x10: alvo */
    u8 phase;               /* 0x14 */
    s32 hit;                /* 0x18: quadro do impacto */
} Self;

typedef struct Hero { s32 id; char p4[0x50]; s32 f54; s32 f58; char p5C[0x10]; void *f6C; char p70[0x48]; } Hero;
typedef struct Moves { char p0[0x5AC]; } Moves;
typedef struct Move { s16 frames; s16 f2; s32 f4[3]; } Move;
struct Rng { u32 seed; };

#define VENT(o, off) ((VEnt *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })
#define VCALL2(T, o, off, x, y) ({ char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x, y); })
#define VRET(T, r, o, off) ({ V3 *r_ = (r); char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(r_, o_ + e_->d); })

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef s32 (*PFII)(void *, s32);
typedef s16 (*PFS)(void *);
typedef void (*PFVS)(void *, s16);
typedef s32 (*PFM)(void *, Key *, Key *, Key *);
typedef void (*PFVF)(void *, f32);
typedef void (*PFV1)(void *, void *);
typedef void (*PFV2)(void *, void *, void *);
typedef void (*PFR)(V3 *, void *);

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define ANG(o) VCALL(PFI, o, 0x18)
#define RADIUS(o) VCALL(PFF, o, 0x28)
#define BODY(o) VCALL(PFP, o, 0x118)
#define STATS(o) VCALL(PFP, o, 0x150)
#define TGT FUN_0025a298(ref)
#define FL(o) FUN_00188fc8(o)
#define BIT34 (((s64)0x8000) << 19)
#define BIT3436 (((s64)0xA000) << 21)

extern s32 abs(s32);
extern f32 sqrtf(f32);
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001085f8(void *);
extern void FUN_001252a0(void *, void *, void *, s32);
extern s16 FUN_00142d70(f32, f32);
extern void gads_manager_create(void);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern Key *string_key_make(Key *, char *);
extern s32 FUN_001be480(void *, void *, s32);
extern s32 FUN_001bf208(void *);
extern void FUN_001bf3a8(void *, s16 *, f32 *, s32, s32);
extern s16 FUN_001bf778(s32);
extern void FUN_001c4c88(void *, s16);
extern void FUN_001c4df8(void *);
extern s32 FUN_001c5478(Obj *, s32, void *, V3 *);
extern s32 FUN_001c7b58(void *, void *, s32, f32, V3 *);
extern void FUN_001ca648(void *);
extern f32 FUN_001cc7b0(void *);
extern s32 FUN_001ccca8(s32);
extern void FUN_001cd850(void *, s32);
extern void *handle_target(struct Q **);
extern s32 lib_fixunssfsi(f32);

extern s32 D_003F736C;
extern f32 D_003F737C;
extern struct Rng D_003F7278;
extern char **D_003F7540;
extern char D_003D82E8[];
extern char D_003F8890[];
extern Hero D_006C2D60[];
extern Moves D_006C1DF8[];

static inline V3 *v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; return v; }
static inline void v3add(V3 *r, V3 *a, V3 *b) { v3set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v2set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }
static inline f32 v2len(V2 *v) { return sqrtf(v->x * v->x + v->y * v->y); }

static inline f32 rsqrt_(f32 x) {
    union { f32 f; u32 i; } u;
    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}

static inline void v2norm(V2 *v, V2 *ret)
{
    f32 k = rsqrt_(v->x * v->x + v->y * v->y);

    v->x *= k;
    v->y *= k;
    *ret = *v;
}

static inline char **mgr(void)
{
    if (!D_003F7540)
        gads_manager_create();
    return D_003F7540;
}

#define QUERY(off, a, b, c, x, y, z) ({ \
    char **m_ = mgr(); \
    VEnt *e_ = VENT(m_, off); \
    char *self_ = (char *)m_ + e_->d; \
    FUN_001a74d8(a, x); \
    FUN_001a74d8(b, y); \
    FUN_001a74d8(c, z); \
    ((PFM)e_->f)(self_, a, b, c); })

static inline u32 irand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frand(void) { return (f32)(s32)irand() * 1.52587890625e-05f; }

static inline s32 setstate(Obj *o, s32 n)
{
    Sub *t = o->sub[o->cur];
    VEnt *e = (VEnt *)(t->vt + 0x28);

    if (!((PFII)e->f)((char *)t + e->d, n)) return 0;
    o->state = n;
    return 1;
}

/* apaga aos poucos as animacoes da faixa 4 em diante */
static inline void pool_fade(Obj *o)
{
    Pool *p = &o->pool;
    s32 i;

    if (p->count >= 5) {
        for (i = 4; i < p->count; i++) {
            o->pool.s[i].flags = 0;
            p->s[i].fade = -0.083333336f;
            p->s[i].time = 0.0f;
            p->s[i].rate = -0.083333336f;
            if (p->s[i].weight > 1.0f)
                p->s[i].weight = 1.0f;
        }
    }
}

void PlayerStateJumpAutoHit_v3(Self *s, void *in)
{
    union { V3 v; Key k; } a;               /* 0x00 */
    union { V3 v; V2 d; Key k; } b;         /* 0x10 */
    union { V3 v; Key k; } c;               /* 0x20 */
    union { V2 d; Move m; } u;              /* 0x30 */
    V3 to;                                  /* 0x40 */
    V3 step;                                /* 0x50 */
    s16 turn;                               /* 0x60 */
    f32 chance;                             /* 0x64 */

    FUN_001c5478(s->obj, 5, in, 0);
    if (s->phase == 0) {
        struct Q **ref = &s->ref;

        VRET(PFR, &a.v, BODY(s->obj), 0x28);
        v3set(&c.v, 0.0f, 0.0f, 300.0f);
        v3add(&b.v, &a.v, &c.v);
        a.v = b.v;
        VCALL2(PFV2, BODY(s->obj), 0x30, s->obj, &a.v);
        if (s->ref) {
            f32 len, ra, rb, dist;
            s16 ang;
            V3 *p, *q, *from;
            void *res;

            v2set(&b.d, POS(TGT)->x - POS(s->obj)->x, POS(TGT)->y - POS(s->obj)->y);
            len = v2len(&b.d);
            ra = RADIUS(TGT);
            rb = RADIUS(s->obj);
            dist = len - ra - rb;
            v2norm(&b.d, &u.d);
            {
                f32 k = (dist - FUN_001cc7b0(s->obj)) / 60.0f;

                from = POS(s->obj);
                v3set(&step, k * b.d.x, k * b.d.y, 0.0f);
            }
            v3add(&to, from, &step);
            VCALL1(PFV1, s->obj, 0x10, &to);
            ang = FUN_00142d70(b.d.y, b.d.x);
            if (abs(ANG(s->obj) - ang) >= 2) {
                s16 d = (ang - ANG(s->obj)) * 16 / 60;
                char *o = (char *)s->obj;
                VEnt *set = VENT(o, 0x20);
                char *self = o + set->d;
                VEnt *get = VENT(o, 0x18);

                /* sem macro: o retorno s16 somado direto e o setter void dao a ordem do C++ */
                ((PFVS)set->f)(self, ((PFS)get->f)(o + get->d) + d);
            }
            p = POS(s->obj);
            q = POS(TGT);
            if (q->z - VCALL(PFF, s->obj, 0x38) * 0.6f < p->z) {
                res = s->obj->clips[76].res;
                if (res) {
                    FUN_001be480(&D_006C1DF8[s->obj->idx], &u.m, 76);
                    s->start = D_003F736C;
                    s->end = D_003F736C + FUN_001085f8(res);
                    {
                        f32 speed = VCALL(PFF, STATS(s->obj), 0x68);

                        s->hit = D_003F736C + (s32)((f32)u.m.frames / speed);
                    }
                    FUN_00106938(&s->obj->pool, res, 0x802, 0.1f, 0.2f);
                    VCALL2(PFV2, BODY(s->obj), 0x30, s->obj, v3set(&step, 0.0f, 0.0f, 0.0f));
                    VCALL1(PFVF, BODY(s->obj), 0x50, D_003F737C * -0.5f / 60.0f);
                    {
                        void *t = TGT;

                        FUN_00188fd0(t, FL(TGT) & ~0x200);
                    }
                    s->phase = 1;
                } else
                    s->phase = 2;
            }
        } else
            s->phase = 2;
    } else if (s->phase == 1) {
        if (D_003F736C == s->hit) {
            s32 fl = 0x10000000;
            Hero *tab = &D_006C2D60[s->obj->idx];
            Moves *cam;
            s32 b34;

            FUN_001cd850(s->obj, 1);
            chance = -1.0f;
            turn = 0;
            cam = &D_006C1DF8[s->obj->idx];
            b34 = (FL(handle_target(&s->ref)) & BIT34) != 0;
            if (!b34) {
                if (QUERY(0x78, &a.k, &b.k, &c.k, D_003D82E8, *(char **)((char *)handle_target(&s->ref) + 0x2C), D_003F8890))
                    chance = 0;
                FUN_001bf3a8(cam, &turn, &chance, 1, 2);
                if (FUN_001bf208(cam))
                    fl |= 0x800;
            }
            if (s->obj->f3CC) {
                turn *= 3;
                FUN_001c4df8(s->obj);
            } else if (FL(handle_target(&s->ref)) & BIT3436) {
                s16 ang = b34 ? -FUN_001bf778(2) : FUN_001bf778(2);

                if (FUN_001ccca8(s->obj != D_006C2D60[0].f6C))
                    ang = (f32)ang * 0.6f;
                FUN_001c4c88(s->obj, ang);
            }
            tab->f54 = turn;
            tab->f58 = (f32)turn + frand() * 0.1f * (f32)turn;
            if (FUN_001c7b58(s->obj, handle_target(&s->ref), fl, 0.0f, 0) && !b34)
                FUN_001252a0(s->obj, handle_target(&s->ref), s->obj->clips[76].key, 1);
        } else if (D_003F736C >= s->end) {
            FUN_00106a88(0.2f, &s->obj->pool, s->obj->clips[23].res, 0x846);
            VCALL1(PFVF, BODY(s->obj), 0x50, -D_003F737C / 60.0f);
            s->phase = 2;
        }
    } else if (s->phase == 3) {
        FUN_001ca648(s->obj);
        pool_fade(s->obj);
        s->phase = 4;
        setstate(s->obj, 0);
    }
}
