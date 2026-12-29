#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

asm(".extern D_003F8870, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Key { s32 a, b; } Key;
typedef union VK { V3 v; Key k; } VK;

struct VE { s16 d; s16 i; void *f; };
typedef struct H { char p[0xC]; char *w; } H;
struct Node { struct Node *next; char p4[8]; char *fC; };
struct Sub { char p0[0xC]; char *vt; };
struct Anim { void *f0; void *f4; };
struct Tint { char p0[4]; u8 r, g, b; };
struct Tab { s32 w; char p4[0x50]; s32 f54; s32 f58; char p5C[0x10]; void *f6C; char p70[0x10]; f32 f80; char p84[0x34]; };
struct Cam { char p[0x5AC]; };
struct In { char p0[0x10]; s32 btn; char p14[4]; f32 x; f32 y; };
struct Shot { s32 f0; char p4[8]; f32 fC; char p10[0x124]; H *f134; void *f138; void *f13C; };
struct Rng { u32 seed; };

struct Obj {
    char *vt;
    s16 ang; /* 0x4 */
    char p6[0xA2];
    char fA8[4]; /* 0xA8 */
    s8 bAC;
    char pAD[0x3];
    struct { void *res; char p4[0x1C]; } slot[8]; /* 0xB0 */
    char p1B0[0x4];
    struct Node *f1B4;
    char p1B8[0xA8];
    struct Anim *f260;
    char p264[0x104];
    s32 f368;
    char p36C[0x8];
    s32 f374;
    char p378[0x54];
    s32 f3CC;
    char p3D0[0xC];
    s32 f3DC;
    char p3E0[0x26];
    s8 b406;
    u8 b407;
    char p408[0x1CC];
    s32 f5D4;
    char p5D8[0x14];
    H *f5EC;
    char p5F0[0x40];
    s32 f630;
    char p634[0xF8];
    struct Sub *sub[19]; /* 0x72C */
    f32 f778;
    char p77C[0x8];
    s32 f784;
    char p788[0x4];
    s32 f78C;
    char p790[0xA0];
    struct Tint *f830;
};

struct Self {
    struct Obj *obj;
    s32 f4;
    s32 f8;
    char pC[4];
    struct Node *f10;
    H *h14;
    H *h18;
    H *h1C;
    s32 f20;
    s32 f24;
    s32 f28;
    char p2C[1];
    s8 b2D;
    s8 b2E;
    s8 b2F;
    s8 b30;
    char p31[1];
    s16 h32[8];
    s8 b42;
    s8 b43;
    s8 b44;
    s8 b45;
    s8 b46;
    u8 b47;
    s32 f48;
    s32 f4C;
    s8 b50;
    char p51[3];
    f32 f54;
    f32 f58;
    s32 f5C;
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VRET(T, r, o, off) ({ V3 *r_ = (r); char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(r_, o_ + e_->d); })

typedef char *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef s32 (*PFIP)(void *, void *);
typedef s32 (*PFII)(void *, s32);
typedef s32 (*PFM)(void *, Key *, Key *, Key *);
typedef void (*PFVP)(void *, void *, V3 *);
typedef void (*PFR)(V3 *, void *);

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define BIT34 (((s64)0x8000) << 19)
#define BIT36 (((s64)0x8000) << 21)
#define BIT38 (((s64)0x8000) << 23)
#define BIT3436 (((s64)0xA000) << 21)

extern f32 sqrtf(f32);
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern void FUN_00106f48(f32, void *, void *);
extern s32 FUN_001085f8(void *);
extern s32 FUN_00108660(void *, s32, f32);
extern s32 FUN_00108860(void *, void *, s32, s32);
extern s32 FUN_00111718(void *);
extern void FUN_0011f010(void *, s32);
extern void FUN_001252a0(void *, void *, void *, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void gads_manager_create(void);
extern void FUN_0015ead0(s32, f32);
extern s32 FUN_00167d10(void);
extern void FUN_00174ae0(void *);
extern void *FUN_0017b380(s32);
extern void FUN_0017e2c0(s32, V3 *, s16, void *, s32, V3 *, V3 *, f32);
extern s32 player_is_present(s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);
extern Key *string_key_make(Key *, char *);
extern void FUN_001ad6f8(V3 *, s32, s32, s32, s32, u32, f32);
extern void FUN_001adf40(void *, s32, s32, s32, s32, f32);
extern f32 FUN_001b6210(s32, V3 *, s32, f32);
extern f32 FUN_001bc138(s32, V3 *, V3 *, s32, f32);
extern s8 FUN_001be480(void *, s16 *, s32);
extern s16 FUN_001be750(void *, s32, s32);
extern void FUN_001bee18(V3 *, void *, void *, s32);
extern s32 FUN_001bf208(void *);
extern void FUN_001bf3a8(void *, s16 *, f32 *, s32, s32);
extern s32 FUN_001bf748(s32);
extern s16 FUN_001bf778(s32);
extern void FUN_001c4c88(void *, s16);
extern void FUN_001c4df8(void *);
extern s32 FUN_001c5478(struct Obj *, s32, struct In *, V3 *);
extern s32 FUN_001c7b58(void *, void *, s32, f32, V3 *);
extern s32 FUN_001c8be8(void *, f32);
extern void FUN_001c8d38(void *, struct In *);
extern s32 FUN_001c98d8(void *, struct In *);
extern char *FUN_001c9c40(void *, s32);
extern void FUN_001ca228(void *, f32);
extern void FUN_001ca4e8(void *, s32);
extern s32 FUN_001ca4f0(void *);
extern void FUN_001ca728(void *);
extern void FUN_001caf90(void *, s32);
extern s32 FUN_001cca60(void *);
extern s32 FUN_001ccca8(s32);
extern s32 FUN_001cd490(s32);
extern void FUN_001cd560(void *);
extern void FUN_001cd850(void *, s32);
extern char *FUN_001cdf00(struct Self *);
extern void FUN_001cdf40(struct Self *);
extern void FUN_001d0ee0(struct Self *);
extern void FUN_001d1130(struct Self *, void *, s32);
extern void FUN_001d12f0(struct Self *);
extern void FUN_001d15b0(struct Self *);
extern void FUN_001f7c10(void *, void *, void *, char *, char *, s32, s32, s32);
extern void FUN_001f8018(void *, s32, V3 *, V3 *);
extern void handle_set(H **, char *);
extern char *handle_target(H **);
extern char *ActorProjectile_construct_0027c0a8(void *, void *, V3 *, s32, V3 *, void *, void *, s32, char *);
extern void FUN_0027d468(void *, f32);
extern s32 lib_fixunssfsi(f32);
extern void *EffectStunned_type(void);
extern void *Power_BuffSpeedBurst_type(void);

extern s32 D_003F736C;
extern s32 D_003F7368;
extern s32 D_003F8870;
extern struct Rng D_003F7278;
extern char **D_003F7540;
extern s8 D_003F7D52;
extern s32 D_003FAA60;
extern s32 D_003FAC0C;
extern H *D_003FBB98;
extern s32 D_003FACE0[2];
extern s32 D_003FACE8[2];
extern s32 D_003FACF0[2];
extern s32 D_003FACF8[2];
extern s8 D_003A611B[];
extern char *D_003A684C[];
extern char *D_003A68E8[];
extern char D_003D7C50[];
extern char D_003D7C68[];
extern char D_003D7C78[];
extern char D_003D7C88[];
extern char D_003D7C98[];
extern char D_003F8878[];
extern char D_004C0120[];
extern struct Tab D_006C2D60[];
extern struct Cam D_006C1DF8[];
extern struct Shot D_006C2ED0;
extern H *D_006C3004[]; /* &D_006C2ED0.f134 */

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}

static inline V3 *v3subr(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
    return r;
}

static inline V3 *v3scaler(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
    return r;
}

static inline void v3mul(V3 *v, f32 k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

/* 1/sqrt(x) aproximado, pelos bits do float */
static inline V3 v3fastnorm(V3 *v)
{
    f32 sum = v->x * v->x + v->y * v->y + v->z * v->z;
    u32 bits = *(u32 *)&sum;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);
    f32 s = *(f32 *)&k;

    v3mul(v, s);
    return *v;
}

static inline void v3norm(V3 *v)
{
    v3mul(v, 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z));
}

static inline s32 pressed(struct In *in, s32 mask)
{
    s32 r = 0;

    if (in->btn & mask)
        r = 1;
    return r;
}

static inline s32 held(struct In *in, s32 i, s32 *tbl)
{
    return (in->btn & tbl[i]) != 0;
}

static inline s32 nobit(struct Obj *o)
{
    return (o->b407 & 1) == 0;
}

static inline s32 setstate(struct Obj *o, s32 n)
{
    struct Sub *t = o->sub[o->f784];
    struct VE *e = (struct VE *)(t->vt + 0x28);

    if (!((PFII)e->f)((char *)t + e->d, n))
        return 0;
    o->f78C = n;
    return 1;
}

static inline char **mgr(void)
{
    if (!D_003F7540)
        gads_manager_create();
    return D_003F7540;
}

static inline s32 query(s32 off, Key *a, char *x, char *y, char *z)
{
    char **m = mgr();
    struct VE *e = VENT(m, off);
    char *self = (char *)m + e->d;
    Key b, c;

    string_key_make(a, x);
    string_key_make(&b, y);
    string_key_make(&c, z);
    return ((PFM)e->f)(self, a, &b, &c);
}

#define QUERY(off, a, b, c, x, y, z) ({ \
    char **m_ = mgr(); \
    struct VE *e_ = VENT(m_, off); \
    char *self_ = (char *)m_ + e_->d; \
    FUN_001a74d8(a, x); \
    FUN_001a74d8(b, y); \
    FUN_001a74d8(c, z); \
    ((PFM)e_->f)(self_, a, b, c); })

static inline f32 frand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.seed >> 16) * 1.52587890625e-05f;
}

static inline u32 irand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline s32 hok(H **h)
{
    return *h != 0;
}

static inline s32 hne(H **a, H **b)
{
    s32 r = 0;

    if ((!hok(a) && hok(b)) || (hok(a) && (!hok(b) || (*a)->w != (*b)->w)))
        r = 1;
    return r;
}

static inline s32 heq(H **a, H **b)
{
    s32 r = 0;

    if (*a && *b)
        r = (*a)->w == (*b)->w;
    return r;
}

static inline s32 hnull(H **a)
{
    s32 r = 0;

    if (!*a || !(*a)->w)
        r = 1;
    return r;
}

static inline void first(struct Self *s)
{
    FUN_001ca228(s->obj, 0.0f);
    s->f10 = s->obj->f1B4;
    handle_set(&s->h14, s->obj->f1B4 ? s->obj->f1B4->fC : 0);
}

#define GET14 FUN_0025a298(&s->h14)
#define FL(p) FUN_00188fc8(p)
#define TARGET FUN_0025a298((H **)VCALL(PFP, VCALL(PFP, s->obj, 0x128), 0x18))
#define ST FUN_001ca4f0(s->obj)

void PlayerStateAttack_v3(struct Self *s, struct In *in)
{
    V3 t10;
    VK u20, u30, u40;
    s16 turn;
    f32 chance;
    struct Obj *obj;
    s32 idx;
    struct Tab *tab;
    s32 el;
    s32 type;
    struct Cam *cam;
    s32 all, dirset, again, b34;
    s32 fl;
    s32 hold;
    f32 f1, f2, f3, f20, f21;
    s32 a, b, m0, m1;

#define t20 u20.v
#define t30 u30.v
#define t40 u40.v

    obj = s->obj;
    idx = obj->f368;
    tab = &D_006C2D60[idx];
    type = tab->w;
    el = D_003F736C - s->f4;
    if (s->f5C) {
        s32 m0 = D_003FACE0[idx];
        s32 m1 = D_003FACE8[idx];
        s32 pa = pressed(in, m0);
        s32 pb = pressed(in, m1);

        if (pa || pb) {
            s->f5C = 0;
        } else {
            if (!(D_003F736C < s->f8)) {
                if (obj->f3DC) {
                    if (obj->b407 & 1)
                        setstate(obj, 8);
                    else
                        setstate(obj, 10);
                } else
                    setstate(obj, 0);
            }
            FUN_001c5478(s->obj, 0, in, 0);
            return;
        }
    }
    FUN_001d12f0(s);
    FUN_001cdf00(s);
    s->f54 = s->f58 * VCALL(PFF, VCALL(PFP, s->obj, 0x150), 0x68);
    if (s->obj->f3DC && (s->obj->b407 & 1)) {
        f32 dz;
        struct Obj *o;
        struct VE *e;
        char *self;

        if (D_003F736C & 1)
            FUN_001cd560(s->obj);
        dz = POS(s->obj)->z - s->obj->f778;
        o = s->obj;
        e = VENT(o, 0x10);
        self = (char *)o + e->d;
        {
            V3 *p = POS(o);

            v3set(&t20, 0, 0, dz * 0.1f);
            {
                f32 x = p->x - t20.x, y = p->y - t20.y, z = p->z - t20.z;
                t10.x = x;
                t10.y = y;
                t10.z = z;
            }
            ((PFIP)e->f)(self, &t10);
        }
    }
    {
        f32 k = s->f54;

        if (k < 1.0f)
            k = 1.0f;
        FUN_001c8be8(s->obj, k);
    }
    if (hok(&s->h14)) {
        if (FL(GET14) & 0x800000) {
            s->f10 = 0;
            handle_set(&s->h14, 0);
        }
        if (hok(&s->h14) && el < s->f4C)
            FUN_001cdf40(s);
    }
    if (!D_003F7D52)
        hold = el == s->f4C;
    else {
        hold = el == 0;
        if (player_is_present(idx))
            FL(s->obj);
    }
    if (s->b50 == 1)
        FUN_001c5478(s->obj, 9, in, 0);
    else if (s->b50 == 2)
        FUN_001c5478(s->obj, 10, in, 0);
    else
        FUN_001c5478(s->obj, 4, in, 0);
    if (s->b50 == 5) {
        s32 k;

        v3set(&t10, 0, 0, 0);
        k = 0;
        if (type == 5 || type == 7 || type == 8)
            k = 1;
        if (k) {
            if (el >= 13 && el < 33) {
                s32 n = VCALL(PFI, VCALL(PFP, s->obj, 0x138), 0x10);

                t30 = *POS(s->obj);
                FUN_0017e2c0(n, &t30, s->obj->ang, s->obj->fA8, 1, &t10, 0, 1.0f);
                face_sprite_add(BYREF_ARG(t10), 50.0f, 6000.0f, s->obj->f830->r, s->obj->f830->g, s->obj->f830->b, 0x80 - el, D_003FAC0C, D_003F736C << 6, 7);
            }
        } else if (type == 9) {
            s32 i = 0x40;
            void *an;

            if (s->obj->f3DC)
                i = 0x69;
            an = s->obj->f260[i].f4;

            if (D_003F8870 && !FUN_00108860(s->obj->fA8, an, D_003F8870, 1)) {
                if (D_006C2ED0.f0) {
                    f32 pw;
                    char *shot;
                    char *q;
                    struct VE *e;

                    D_003F8870 = 0;
                    D_006C2ED0.f0 = 0;
                    pw = (f32)(query(0x58, &u40.k, D_003D7C50, D_003A68E8[D_003A611B[0]], D_003A684C[0]) >> 1);
                    v3set(&t30, 0, 0, 0);
                    v3set(&t40, 0, 0, 0);
                    FUN_001f8018(&D_006C2ED0, 0, &t30, &t40);
                    t40.z = 0;
                    {
                        V3 u = v3fastnorm(&t40);
                    }
                    shot = ActorProjectile_construct_0027c0a8(FUN_0017b380(0xD0), s->obj, &t30, -1, &t40, D_006C2ED0.f138,
                                        D_006C2ED0.f13C, 0x2C, D_003D7C68);
                    FUN_0027d468(shot, pw);
                    q = VCALL(PFP, shot, 0x118);
                    e = VENT(q, 0x30);
                    q += e->d;
                    {
                        V3 t50, t60, t70;

                        VRET(PFR, &t70, VCALL(PFP, shot, 0x118), 0x28);
                        ((PFVP)e->f)(q, shot, v3scaler(&t50, &t70, 800.0f));
                    }
                } else {
                    D_006C2ED0.f0 = 1;
                    D_003F8870 = FUN_00108660(an, 3, 1.4666667f);
                }
            }
        }
    }
    if (hold) {
        if (ST == 1 || ST == 4) {
            first(s);
            if (s->f24 && VCALL(PFF, TARGET, 0x28) > 90.0f) {
                V3 *p = POS(s->obj);
                s32 x = VCALL(PFI, TARGET, 0x58);
                s32 y = VCALL(PFI, TARGET, 0x48);

                FUN_001adf40(p, x, y, 1, 0, 12.0f);
            }
        } else {
            handle_set(&s->h14, FUN_001c9c40(s->obj, s->b30));
            s->f10 = s->obj->f1B4;
        }
        if (hok(&s->h14)) {
            s32 crit;

            cam = &D_006C1DF8[idx];
            v3set(&t10, 0, 0, 0);
            chance = -1.0f;
            turn = 0;
            fl = 0x4000000;
            all = 0;
            dirset = 0;
            again = 0;
            b34 = (FL(GET14) & BIT34) != 0;
            if (QUERY(0x78, &u20.k, &u30.k, &u40.k, D_003D7C78, *(char **)(GET14 + 0x2C), D_003F8878))
                chance = 0;
            tab->f54 = 0;
            tab->f58 = 0;
            if (s->b50 != 1)
                FUN_001cd850(s->obj, 1);
            if (s->b50 == 2) {
                if (!b34)
                    FUN_001bf3a8(cam, &turn, &chance, 1, 2);
                fl = FUN_00111718(D_004C0120) ? 0x10000000 : 0x8000000;
                s->b47 = 0;
            } else if (s->b50 == 3) {
                if (!b34)
                    FUN_001bf3a8(cam, &turn, &chance, 2, 3);
                if (s->b2E == s->b2D - 1) {
                    if (s->obj->f3DC) {
                        fl = 0x8000000;
                        if (!(FL(GET14) & BIT38)) {
                            fl = 0x50000000;
                            dirset = 1;
                            FUN_001bee18(&t20, cam, GET14, 0);
                            t10 = t20;
                        }
                    } else if ((VCALL(PFI, GET14, 0x98) & 1) && (FL(GET14) & BIT3436)) {
                        if (!(FL(GET14) & BIT38) && !(FL(GET14) & BIT34)) {
                            char *h;

                            fl = 0x20000000;
                            handle_set(&s->h1C, GET14);
                            dirset = 1;
                            h = handle_target(&s->h1C);
                            FUN_00188fd0(h, FL(handle_target(&s->h1C)) | 0x200);
                            t10.x = 0;
                            t10.y = 0;
                            t10.z = 380.0f;
                        } else
                            fl = 0x8000000;
                    }
                }
                s->b47 = 0;
            } else if (s->b50 == 4) {
                if (!b34)
                    FUN_001bf3a8(cam, &turn, &chance, 2, 4);
                if (s->b2E == s->b2D - 1) {
                    fl = 0x8000000;
                    if (!(FL(GET14) & BIT38)) {
                        fl = 0x20000000;
                        dirset = 1;
                        FUN_001bee18(&t20, cam, GET14, 1);
                        t10 = t20;
                    }
                }
                s->b47 = 0;
            } else if (s->b50 == 5) {
                if (!b34)
                    FUN_001bf3a8(cam, &turn, &chance, 3, 5);
                if (s->b2E == s->b2D - 1) {
                    fl = 0x8000000;
                    if (!(FL(GET14) & BIT38)) {
                        fl = 0x10000000;
                        dirset = 1;
                        FUN_001bee18(&t20, cam, GET14, 2);
                        t10 = t20;
                    }
                }
                s->b47 = 0;
            } else if (s->b50 == 6) {
                all = 1;
                fl = 0x8000000;
                if (VCALL(PFI, TARGET, 0x48) > 0)
                    fl = 0x10000000;
                if (!b34)
                    turn = FUN_001be750(cam, 1, s->b50);
                s->b47 = 0;
            } else if (s->b50 == 7) {
                fl = 0x10000000;
                if (!b34) {
                    turn = FUN_001be750(cam, 1, 7);
                    turn = turn * 150 / 100;
                }
                all = 1;
                s->b47 = 0;
            } else {
                if (!b34)
                    FUN_001bf3a8(cam, &turn, &chance, 0, s->b50);
                if (s->obj->f3CC || FUN_00111718(D_004C0120)) {
                    f32 dx = ((V3 *)VCALL(PFP, GET14, 0x8))->x - POS(s->obj)->x;
                    f32 dy = ((V3 *)VCALL(PFP, GET14, 0x8))->y - POS(s->obj)->y;

                    v3set(&t20, dx, dy, 0);
                    t10 = t20;
                    v3norm(&t10);
                    t30 = t10;
                    dirset = 1;
                    v3scale(&t20, &t30, 700.0f);
                    t10 = t20;
                } else
                    fl = 0x4000000;
                if ((VCALL(PFI, GET14, 0x98) & 1) && (FL(GET14) & BIT3436)) {
                    {
                    H **q = &s->h18;

                    if (!s->h18 || s->b42 != 1 || hne(&s->h14, q)) {
                        handle_set(q, GET14);
                        s->b47 = 1;
                    } else if (++s->b47 >= 5) {
                        s->b47 = 0;
                        again = 1;
                        handle_set(q, 0);
                    }
                    }
                }
            }
            crit = FUN_001bf208(cam);
            if (crit || again || ({
                char *p = VCALL(PFP, GET14, 0x150);
                struct VE *e = VENT(p, 0x20);
                p += e->d;
                ((PFIP)e->f)(p, EffectStunned_type());
            })) {
                crit = 1;
                fl |= 0x800;
            }
            if (s->obj->f3CC) {
                fl |= 0x10000000;
                turn *= 3;
                FUN_001c4df8(s->obj);
            }
            if (s->b50 == 6)
                turn = turn * 150 / 100;
            tab->f54 = turn;
            tab->f58 = (f32)turn + frand() * 0.1f * (f32)turn;
            if (heq(&s->h14, &D_003FBB98))
                again = 0;
            if (-1.0f < chance) {
                u32 r = D_003F736C * 0x19660D + 0x3C6EF35F;

                r = r * 0x19660D + 0x3C6EF35F;
                r = r * 0x19660D + 0x3C6EF35F;
                if ((f32)(s32)(r >> 16) * 1.52587890625e-05f < chance)
                    fl |= 0x100;
            }
            if (all) {
                struct Node *n;
                s32 any = 0;

                for (n = s->obj->f1B4; n; n = n->next) {
                    if (n->fC) {
                        FUN_001c7b58(s->obj, n->fC, fl, 0.0f, 0);
                        if (again)
                            FUN_0011f010(n->fC, FUN_001bf748(idx));
                        if (s->b50 == 6 || s->b50 == 7)
                            any = 1;
                    }
                }
                if (any) {
                    s->obj->b406++;
                    if (s->obj->b406 >= 5) {
                        if (s->b50 == 6)
                            FUN_001caf90(s->obj, 1);
                        else
                            FUN_001ca728(s->obj);
                        s->obj->b406 = 0;
                        s->b46 = 0;
                    }
                }
            } else {
                s32 hit;

                if (dirset)
                    hit = FUN_001c7b58(s->obj, GET14, fl, 0.0f, &t10);
                else
                    hit = FUN_001c7b58(s->obj, GET14, fl, 0.0f, 0);
                if (!s->obj->f3CC && (FL(GET14) & BIT36) && hit) {
                    s16 ang;

                    ang = b34 ? -FUN_001bf778(s->b50) : FUN_001bf778(s->b50);
                    if (FUN_001ccca8(s->obj != D_006C2D60[0].f6C))
                        ang = (f32)ang * 0.6f;
                    FUN_001c4c88(s->obj, ang);
                }
                if (!(FL(GET14) & BIT34)) {
                    s32 kind;

                    if (FUN_00111718(D_004C0120))
                        kind = 2;
                    else if (crit)
                        kind = 3;
                    else if (s->b50 == 3 || s->b50 == 4) {
                        FUN_0015ead0(1, 20.0f);
                        kind = 1;
                    } else if (s->b50 == 5) {
                        FUN_0015ead0(1, 20.0f);
                        kind = 2;
                    } else
                        kind = s->b50 == 2 ? 2 : 0;
                    if (again)
                        FUN_0011f010(GET14, FUN_001bf748(idx));
                    if (hit)
                        FUN_001252a0(s->obj, GET14, s->obj->f260[s->b30].f0, kind);
                }
            }
            if (FL(GET14) & 0x800000) {
                FUN_00174ae0(s->f10);
                s->f10 = 0;
                handle_set(&s->h14, 0);
            }
        } else {
            f32 reach = 36.0f;
            s16 ang;
            f32 r;

            t10 = *POS(s->obj);
            ang = s->obj->ang;
            v3set(&t20, t10.x, t10.y, t10.z + 50.0f);
            v3set(&t30, 0, 0, 0);
            v3set(&t40, 0, 0, 0);
            t40.x = FUN_00142c98(ang) * reach;
            t40.y = FUN_00142d50(ang) * reach;
            t40.z = 0;
            r = FUN_001bc138(D_003F7368, &t20, &t40, 0, 1200.0f);
            if (0.0f <= r && r < 1.0f) {
                v3set(&t30, t20.x + t40.x * r, t20.y + t40.y * r, t20.z + t40.z * r);
                if (tab->w == 3 && FUN_00167d10() == 11 && ST <= 0)
                    FUN_001ad6f8(&t30, 0x14, 0, 4, 0, 2, 10.0f);
                else if (tab->w == 11 && ST <= 0)
                    FUN_001ad6f8(&t30, 0x15, 0, 4, 0, 2, 10.0f);
                else
                    FUN_001ad6f8(&t30, 1, 0, 4, 0, 2, 10.0f);
            }
            s->b47 = 0;
        }
        if (s->obj->f3DC && nobit(s->obj)) {
            setstate(s->obj, 10);
            return;
        }
        if (s->b2E < s->b2D - 1) {
            s->b2E++;
            s->f4C = (s32)(f32)s->h32[s->b2E];
        }
    }
    f20 = (f32)FUN_001085f8(s->obj->slot[s->obj->bAC - 1].res);
    f3 = 4.0f;
    if (s->f20)
        f1 = f20 - 2.0f;
    else if (s->b50 == 1)
        f1 = (f32)s->f4C + 15.0f;
    else
        f1 = (f32)s->f4C + 18.0f;
    if (s->obj->f3DC)
        f2 = f20 - 2.0f;
    else
        f2 = f1 + 1.0f;
    f3 /= s->f54;
    f1 /= s->f54;
    f20 /= s->f54;
    f21 = f2 / s->f54;
    m0 = D_003FACE0[idx];
    m1 = D_003FACE8[idx];
    a = pressed(in, m0);
    b = pressed(in, m1);
    if (s->obj->f3DC && nobit(s->obj)) {
        s->b46 = 0;
        a = 0;
        b = 0;
    }
    if (a || b || s->b46) {
        if (f1 < (f32)el) {
            s32 s1, s2, k;
            void *p;

            s->b45++;
            s->b44 = s->b43;
            s->b43 = s->b42;
            s->b42 = s->b50;
            if (a || b) {
                if (ST == 4) {
                    s->b50 = 6;
                    s->b45 = 1;
                } else if (ST == 1) {
                    s->b50 = 7;
                    s->b45 = 1;
                } else if (a)
                    s->b50 = 1;
                else
                    s->b50 = 2;
            } else {
                if (ST == 4) {
                    if (s->b46 == 6)
                        s->b50 = s->b46;
                    else
                        s->b50 = 0;
                    s->b45 = 1;
                } else if (ST == 1) {
                    if (s->b46 == 7)
                        s->b50 = s->b46;
                    else
                        s->b50 = 0;
                    s->b45 = 1;
                } else
                    s->b50 = s->b46;
            }
            s->b46 = 0;
            s->obj->f374 = 0;
            if (s->b50 == 2 && !(D_003FAA60 & 0x400) && hok(&s->h1C)) {
                if (!(FL(handle_target(&s->h1C)) & 0x800000)) {
                    char *t = handle_target(&s->h1C);

                    handle_set(&s->obj->f5EC, t);
                    setstate(s->obj, 7);
                    return;
                }
                handle_set(&s->h1C, 0);
            }
            s->f20 = 0;
            if (s->b45 == 3) {
                if (s->b50 == 2 && s->b42 == 1 && s->b43 == 1) {
                    s->f20 = 1;
                    s->b50 = 3;
                    s->b45 = 0;
                } else if (s->b50 == 1 && s->b42 == 2 && s->b43 == 1) {
                    s->f20 = 1;
                    s->b50 = 4;
                    s->b45 = 0;
                }
            } else if (s->b45 == 4) {
                if (s->b50 == 2 && s->b42 == 1 && s->b43 == 1 && s->b44 == 2) {
                    s->f20 = 1;
                    s->b50 = 5;
                    s->b45 = 0;
                }
            }
            s1 = -1;
            s2 = -1;
            if (s->f20) {
                void *an;

                switch (s->b50) {
                case 3:
                    s1 = s->obj->f3DC ? 0x67 : 0x3E;
                    break;
                case 4:
                    s1 = s->obj->f3DC ? 0x68 : 0x3F;
                    break;
                case 5:
                    s1 = s->obj->f3DC ? 0x69 : 0x40;
                    break;
                }
                an = s->obj->f260[s1].f4;
                if (an && type == 9) {
                    D_003F8870 = FUN_00108660(an, 3, 0.083333336f);
                    if (hnull(&D_006C3004[0])) {
                        FUN_001f7c10(&D_006C2ED0, s->obj, s->obj->f260[0].f0, D_003D7C88, D_003D7C98, 1, 0, 0x1555);
                        D_006C2ED0.fC = 1.25f;
                    }
                }
            } else {
                FUN_001d0ee0(s);
                switch (s->b50) {
                case 1:
                    s1 = s->obj->f3DC ? 0x5F : 0x36;
                    s2 = s1;
                    k = s2 - 1;
                    s1 = k + s->b2F;
                    break;
                case 6:
                    s1 = s->obj->f3DC ? 0x5B : 0x2C;
                    s2 = s1;
                    s1 += irand() % 3;
                    break;
                case 7:
                    s1 = s->obj->f3DC ? 0x4F : 0x19;
                    s2 = s1;
                    s1 += irand() % 3;
                    break;
                default:
                    s1 = s->obj->f3DC ? 0x63 : 0x3A;
                    s2 = s1;
                    k = s2 - 1;
                    s1 = k + s->b2F;
                    break;
                }
                if (s->b50 == 7) {
                    if (s1 == 0x19 || s1 == 0x4F)
                        s->f24 = 1;
                    else {
                        s->f24 = 0;
                        if (s1 == 0x1A || s1 == 0x50)
                            s->f28 = 1;
                        else
                            s->f28 = 0;
                    }
                }
            }
            p = s->obj->f260[s1].f4;
            if (!p) {
                s->b2F = 1;
                s1 = s2;
                p = s->obj->f260[s1].f4;
                s->b45 = 0;
            }
            s->b30 = s1;
            s->f4 = D_003F736C;
            s->b2E = 0;
            s->f4C = -1;
            s->f8 = FUN_001085f8(p) + D_003F736C;
            s->f48 = (f32)FUN_001085f8(p) / s->f54;
            s->b2D = FUN_001be480(&D_006C1DF8[idx], s->h32, s->b30);
            if (s->b2D > 0)
                s->f4C = (f32)s->h32[0] / s->f54;
            FUN_00106938(s->obj->fA8, p, 0x802, 0.1f, 0.1f);
            FUN_001d15b0(s);
            FUN_001d1130(s, p, s1);
            if (s->b50 == 2) {
                handle_set(&s->h14, FUN_001cdf00(s));
                if (!hok(&s->h14))
                    first(s);
            } else
                first(s);
            FUN_001cdf40(s);
            return;
        } else if (!s->b46 && f3 < (f32)el) {
                if (ST == 4)
                    s->b46 = 6;
                else if (ST == 1)
                    s->b46 = 7;
                else if (in->btn & D_003FACE0[idx])
                    s->b46 = 1;
                else
                    s->b46 = 2;
            }
    }
    if (nobit(s->obj) && s->obj->f3DC && !(D_003F736C < s->f8))
        setstate(s->obj, 10);
    s->f58 = tab->f80;
    if (tab->w == 4) {
        char *q = VCALL(PFP, s->obj, 0x150);
        struct VE *e = VENT(q, 0x20);

        q += e->d;
        if (!((PFIP)e->f)(q, Power_BuffSpeedBurst_type())) {
            if (ST == 4 || ST == 1)
                s->f58 *= 1.5f;
        } else {
            s->f58 *= 2.0f;
            if (ST == 4 || ST == 1)
                s->f58 = tab->f80 * 1.75f;
        }
    }
    {
        s32 mv;
        s32 p1;
        s32 p2;
        s32 p3;

        mv = 0;
        if (!s->f20)
            mv = 0.8f < sqrtf(in->x * in->x + in->y * in->y);
        p1 = !s->obj->f3DC && (in->btn & D_003FACF8[idx]);
        p2 = 0;
        if (!ST)
            p2 = FUN_001c98d8(s->obj, in) != 0;
        if (p2) {
            setstate(s->obj, 0x11);
            return;
        }
        p3 = (D_003FAA60 & 0x400) ? 0 : (in->btn & D_003FACF0[idx]) != 0;
        if (p3) {
            if (s->obj->f3DC) {
                if (FUN_001cd490(s->obj->f368) && setstate(s->obj, 10))
                    s->obj->f630 = 0;
            } else {
                t10 = *POS(s->obj);
                if (FUN_001b6210(D_003F7368, &t10, 8, VCALL(PFF, s->obj, 0x28)) < 0.1f) {
                    setstate(s->obj, 6);
                    s->obj->f5D4 = 0;
                }
            }
            return;
        }
        if (p1 && !ST) {
            s32 m = FUN_001cca60(s->obj);

            if (m == 1) {
                setstate(s->obj, 0xD);
                return;
            }
            if (m == 2) {
                setstate(s->obj, 0xE);
                return;
            }
            p1 = 0;
        }
        if (p1 || (mv && !s->f20 && (f21 < (f32)el || !(D_003F736C < s->f8)))
            || (!s->f20 && f20 <= (f32)el) || (s->f20 && !(D_003F736C < s->f8))) {
            if (p1) {
                if (ST == 1) {
                    FUN_00106938(s->obj->fA8, s->obj->f260[0x25].f4, 0x802, 0.1f, 0.1f);
                    FUN_001ca4e8(s->obj, 2);
                } else if (ST == 4) {
                    FUN_00106938(s->obj->fA8, s->obj->f260[0x2F].f4, 0x802, 0.1f, 0.1f);
                    FUN_001ca4e8(s->obj, 5);
                }
            } else if (mv && D_003F736C < s->f8) {
                *&s->f5C = 1;
                s->f8 = D_003F736C + 0x12;
                FUN_00106f48(0.3f, s->obj->fA8, s->obj->slot[s->obj->bAC - 1].res);
                return;
            }
            if (s->obj->f3DC) {
                if (s->obj->b407 & 1)
                    setstate(s->obj, 8);
                else
                    setstate(s->obj, 10);
            } else
                setstate(s->obj, 0);
        } else
            FUN_001c8d38(s->obj, in);
    }
}
