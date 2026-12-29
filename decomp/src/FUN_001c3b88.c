#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VE { s16 d; s16 i; void *f; };
struct Sub { char p0[0xC]; char *vt; };
struct Held { char p0[0x2C]; char *vt; };

struct Obj {
    char *vt;
    s16 ang; /* 0x4 */
    char p6[0xA2];
    char fA8[0x150]; /* 0xA8 */
    s32 f1F8;
    char p1FC[6];
    s16 f202;
    char p204[0x164];
    s32 f368;
    char p36C[0x24];
    s32 f390;
    s32 f394;
    char p398[0x38];
    s16 f3D0;
    char p3D2[0xA];
    s32 f3DC;
    char p3E0[0xEC];
    f32 f4CC; /* dano pendente */
    s32 f4D0; /* flags do golpe */
    char p4D4[0x94];
    char f568[0x190];
    char f6F8[0x34];
    struct Sub *sub[22]; /* 0x72C */
    s32 f784;
    char p788[4];
    s32 f78C;
};

struct Hero {
    char p0[0xC];
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    char p1C[0x50];
    struct Obj *f6C;
    char p70[0x48];
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VRET(T, r, o, off) ({ V3 *r_ = (r); char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(r_, o_ + e_->d); })

typedef char *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFII)(void *, s32);
typedef void (*PFVP)(void *, void *, V3 *);
typedef void (*PFR)(V3 *, void *);
typedef void (*PFV)(void *);

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))

extern s32 FUN_00111728(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_001509a0(u32, V3 *, V3 *);
extern void FUN_00157498(void *, void *, void *, V3 *, s16, s32, f32, f32);
extern void players_refresh_lists(void);
extern void FUN_00164e10(s32);
extern void FUN_00170c10(void *, s32);
extern s32 player_is_present(s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern char *FUN_001a5e98(void);
extern f32 FUN_001b6210(s32, V3 *, s32, f32);
extern void FUN_001c4690(void *, f32);
extern s32 FUN_001ccca8(s32);
extern void FUN_001ccd58(s32);
extern void FUN_001cd1e0(s32);
extern struct Held *FUN_001d2720(void *);
extern void FUN_001d87e8(void *, V3 *);

extern s32 D_003F7360;
extern s32 D_003F7368;
extern s32 D_003F736C;
extern s8 D_003F758D;
extern s32 D_003F7598;
extern void *D_003F7AE0;
extern s8 D_003F7D52;
extern s8 D_003F7D58;
extern struct { s32 n; } D_003FABF0;
extern void *D_003FBB98;
extern char D_004C0120[];
extern struct Hero D_006C2D60[];

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3mul(V3 *v, f32 k)
{
    v3set(v, v->x * k, v->y * k, v->z * k);
}

static inline void v3add(V3 *v, V3 *a)
{
    v3set(v, v->x + a->x, v->y + a->y, v->z + a->z);
}

static inline s32 ne(s32 a, s32 k)
{
    return a != k;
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

static inline s32 notin(struct Obj *o, s32 a, s32 b)
{
    s32 st = o->f784;
    return ne(st, a) && ne(st, b);
}

void FUN_001c3b88(struct Obj *o)
{
    V3 v;
    V3 t;
    V3 a;
    V3 b;
    s16 ang;
    s8 lvl;
    s32 big;

    if (o->f784 >= 3 && o->f784 <= 5) {
        o->f4CC = 0.0f;
        o->f4D0 = 0;
        return;
    }
    ang = o->f202 - o->ang;
    lvl = 0;
    big = D_003FBB98 != 0;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (o->f4D0 & 0x7C1F0000) {
        v.x = FUN_00142c98(o->f202);
        v.y = FUN_00142d50(o->f202);
        v.z = 0.0f;
        if (o->f4D0 & 0x4000000) {
            lvl = 1;
        } else if (o->f4D0 & 0x8000000) {
            a = v;
            v3scale(&t, &a, 100.0f);
            v = t;
            lvl = 1;
        } else if (o->f4D0 & 0x40000000) {
            v.z = -0.5f;
            b = v;
            v3scale(&t, &b, 200.0f);
            v = t;
            lvl = 2;
        } else if (o->f4D0 & 0x20000000) {
            v.z = 0.5f;
            a = v;
            v3scale(&t, &a, 300.0f);
            v = t;
            lvl = 3;
            big = 1;
        } else if (o->f4D0 & 0x10000000) {
            if (FUN_00111728(D_004C0120)) {
                a = v;
                v3scale(&t, &a, 100.0f);
                v = t;
                lvl = 1;
            } else {
                a = v;
                v3scale(&t, &a, 360.0f);
                v = t;
                lvl = 4;
                big = 1;
            }
        }
        if (!big) {
            if (o->f784 == 0xF)
                v3mul(&v, 0.2f);
            if (D_003F7598)
                v3mul(&v, 0.2f);
        }
        VRET(PFR, &t, VCALL(PFP, o, 0x118), 0x28);
        v3add(&t, &v);
        {
            char *p = VCALL(PFP, o, 0x118);
            struct VE *e = VENT(p, 0x30);

            ((PFVP)e->f)(p + e->d, o, &t);
        }
    }
    if (D_003F7598 && lvl)
        lvl--;
    if (lvl > 0) {
        if (!big && o->f784 == 0xF && (ang < -0x5FFF || ang >= 0x6000))
            lvl--;
        if (lvl == 1) {
            if (!(o->f4D0 & 0x200000))
                setstate(o, 2);
        } else if (lvl == 2) {
            if (notin(o, 3, 5)) {
                f32 r;

                t = *POS(o);
                r = FUN_001b6210(D_003F7368, &t, 8, VCALL(PFF, o, 0x28));
                if (o->f3DC && D_003F758D && r != 0.0f)
                    setstate(o, 2);
                else
                    setstate(o, 3);
            }
        } else if (lvl != 3) {
            if (notin(o, 4, 5)) {
                f32 r;

                t = *POS(o);
                r = FUN_001b6210(D_003F7368, &t, 8, VCALL(PFF, o, 0x28));
                if (o->f3DC && D_003F758D && r != 0.0f) {
                    /* Barreira do 1o cse: sem ela o 2 daqui e o do ramo lvl == 2 viram o mesmo
                       registrador e o cc1 junta os dois finais. Provavel macro vazia no original. */
                    do { } while (0);
                    setstate(o, 2);
                } else {
                    FUN_001d87e8(o->f568, &v);
                    setstate(o, 4);
                }
            }
        }
    }
    if (o->f4CC > 0.0f && !(actor_get_flags(o) & 0x800000)) {
        FUN_001c4690(o, o->f4CC);
        {
            V3 *p1 = POS(o);
            V3 *p2 = POS(o);
            V3 *p3 = POS(o);

            v3set(&t, p1->x, p2->y, p3->z + 36.0f);
        }
        if ((D_003F7360 > 0 || D_003F7D52) && (o->f4D0 & 7)) {
            if (D_003F7360 > 0) {
                v3set(&a, 0.0f, 0.0f, 0.0f);
                FUN_001509a0(1, &t, &a);
            }
        }
        if ((o->f4D0 & 8) && D_006C2D60[o->f368].fC <= 0.0f) {
            char *slot = o->fA8;
            char *h = VCALL(PFP, VCALL(PFP, o, 0x138), 0x10);

            a = *POS(o);
            FUN_00157498(o, h, slot, &a, o->ang, 0, 1.0f, 0.0f);
        }
        o->f4CC = 0.0f;
        if (D_006C2D60[o->f368].fC <= 0.0f) {
            char *held = o->f6F8;

            FUN_001a5e98();
            D_006C2D60[o->f368].fC = 0.0f;
            D_006C2D60[o->f368].f18 = 0.0f;
            FUN_00188fd0(o, actor_get_flags(o) | 0x800200);
            FUN_00170c10(D_003F7AE0, o->f394);
            o->f390 = 0;
            o->f394 = -1;
            if (FUN_001d2720(held)) {
                struct Held *q = FUN_001d2720(held);
                struct VE *e = (struct VE *)(q->vt + 0x10);

                ((PFV)e->f)((char *)q + e->d);
            }
            setstate(o, 0xC);
            o->f1F8 = D_003F736C;
            if (D_003FABF0.n == 1 && !FUN_001ccca8(o->f368) && D_006C2D60[o->f368 ^ 1].fC > 0.0f)
                FUN_001cd1e0(o->f368);
            if (FUN_001ccca8(o->f368))
                FUN_001ccd58(o->f368);
            players_refresh_lists();
            if (player_is_present(o->f368)) {
                FUN_00164e10(1);
                D_003F7D58 = 1;
            }
            if (!D_003F7598) {
                s32 k = o->f368 ^ 1;
                struct Obj *p = D_006C2D60[k].f6C;
                f32 r = D_006C2D60[k].fC / D_006C2D60[k].f10;

                if (p && r > 0.25f)
                    p->f3D0 = 0x1E;
            }
        }
    }
    o->f4D0 = 0;
}
