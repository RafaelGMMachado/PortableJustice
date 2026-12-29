#include "../include/function_names.h"
asm(".extern D_003F7598, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VE { s16 d; s16 i; void *f; };
struct VT0 { s16 off; s16 pad; void *ti; };
struct Out { s32 a, b, c, d; };
struct H { char p[12]; char *w; };
typedef struct H H;
struct Q { char p[12]; int fC; };

struct Obj {
    char *vt;       /* 0x00 */
    s16 ang;        /* 0x04 */
    char p6[6];
    f32 fC;         /* 0x0C */
    char p10[0x1C];
    void *f2C;      /* 0x2C */
    char p30[0x338];
    s32 f368;       /* 0x368 */
    char p36C[0x418];
    s32 f784;       /* 0x784 */
};

struct Hit {
    H *a;           /* 0x00 */
    H *b;           /* 0x04 */
    f32 amt;        /* 0x08 */
    f32 amt2;       /* 0x0C */
    u32 flags;      /* 0x10 */
    V3 pos;         /* 0x14 */
    s32 x20;        /* 0x20 */
    s32 x24;        /* 0x24 */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })

typedef void *(*PFP)(void *);
typedef void *(*PFP0)();
typedef s32 (*PFI)(void *);
typedef s8 (*PFB)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef s32 (*PFM)(void *, void *, void *, void *);

extern s64 actor_get_flags(void *);
extern f32 FUN_00166380(void);
extern f32 FUN_00166388(void);
extern s32 FUN_00111760(void *);
extern s32 FUN_00111770(void *);
extern void debug_print(s32, ...);
extern void FUN_00380f70(void *, s32);
extern void handle_set(H **, char *);
extern void *handle_target(void *);
extern void FUN_0025a108(void *);
extern void FUN_001ccbc8(void *);
extern s32 FUN_001ccca8(s32);
extern f64 lib_litodp(s32);
extern f64 lib_dpadd(f64, f64);
extern f64 lib_fptodp(f32);
extern f64 lib_fmod(f64, f64);
extern f32 lib_dptofp(f64);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *lump_get_entry(void *, void *, s32);
extern void FUN_001a43f8(void *, void *, f32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_001c87a0(s32, s32);
extern void FUN_001c4eb8(void *);
extern void lib_sprintf(V3 *, void *, s32);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void list_free_all(void *);
extern void *FUN_0017b380(s32);
extern void FlyingText_construct(void *, V3 *, V3 *, s32, s32, s32, s32, s32);
extern void gads_manager_create(void);
extern void *FUN_0016a1b0(void);
extern void FUN_0016a1e8(void *, void *, s32);
extern struct Out *string_key_make(struct Out *, void *);
extern void FUN_00165dd8(V3 *, s32);
extern float sqrtf(float);

extern char D_004C0120[];
extern char D_003CE458[];
extern char D_003CE4A0[];
extern char D_003CE4C0[];
extern char D_003CE4D0[];
extern char D_003CE4E0[];
extern char D_003F7618[];
extern char D_003F77F0[];
extern char D_005751E0[];
extern char Player_type[];
extern char ActorProjectile_type[];
extern char GameObject_type[];
extern void *D_006C2DCC[];
extern void **D_003F7540;
extern u32 D_003F7278;
extern s32 D_003F727C;
extern s32 D_003F7598;
extern s32 D_003FA9A4;

#define FL(o) FUN_00188fc8(o)
#define B35 (((s64)0x8000) << 20)
#define B36 (((s64)0x8000) << 21)

static inline void normalize(V3 *v)
{
    f32 s = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= s;
    v->y *= s;
    v->z *= s;
}

#define PUSH(S, T) \
    { \
        f32 fx, fy, fz; \
        T = d; \
        fx = T.x * (S); \
        fy = T.y * (S); \
        fz = T.z * (S); \
        v60.x = fx; \
        v60.y = fy; \
        v60.z = fz; \
        acc.x += fx; \
        acc.y += fy; \
        acc.z += fz; \
    }

#define QUERY(off, x, y, z, nm) ({ \
    void **mgr_; struct VE *e_; char *self_; \
    if (!D_003F7540) FUN_0015e4c0(); \
    mgr_ = D_003F7540; \
    e_ = (struct VE *)(*(char **)mgr_ + (off)); \
    self_ = (char *)mgr_ + e_->d; \
    FUN_001a74d8((x), D_003CE4D0); \
    FUN_001a74d8((y), (nm)); \
    FUN_001a74d8((z), D_003CE4E0); \
    ((PFM)e_->f)(self_, (x), (y), (z)); })

static inline void hinit(H **h, char *x)
{
    *h = 0;
    handle_set(h, x);
}

static inline void hzero(H **h)
{
    *h = 0;
}

static inline void hset(H **h, char *x)
{
    handle_set(h, x);
}

static inline void *hget(H **h)
{
    return handle_target(h);
}

static inline void hfree(H **h)
{
    list_free_all(h);
}

static inline s32 query2(s32 off, struct Out *x, struct Out *y, struct Out *z, void *nm)
{
    void **mgr_;
    struct VE *e_;
    char *self_;

    if (!D_003F7540)
        gads_manager_create();
    mgr_ = D_003F7540;
    e_ = (struct VE *)(*(char **)mgr_ + off);
    self_ = (char *)mgr_ + e_->d;
    string_key_make(x, D_003CE4D0);
    string_key_make(y, nm);
    string_key_make(z, D_003CE4E0);
    return ((PFM)e_->f)(self_, x, y, z);
}
#define QUERY2(off, x, y, z, nm) query2(off, x, y, z, nm)

static inline void hit_init(struct Hit *h, struct Obj *a, struct Obj *b)
{
    hzero(&h->a);
    hset(&h->a, (char *)a);
    hzero(&h->b);
    hset(&h->b, (char *)b);
    h->flags = 0;
    h->amt = 0.0f;
    h->amt2 = 0.0f;
    h->pos.x = 0.0f;
    h->pos.y = 0.0f;
    h->pos.z = 0.0f;
    h->x20 = 0;
    h->x24 = 1;
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline f32 frand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278 >> 16) * 0.000015258789f;
}

static inline void v3scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3add(V3 *v, V3 *w)
{
    v->x += w->x;
    v->y += w->y;
    v->z += w->z;
}

static inline s32 *imin(s32 *a, s32 *b)
{
    return (*b < *a) ? b : a;
}

static inline struct Obj *dcast(char *p)
{
    struct VT0 *vt;

    if (!p)
        return 0;
    vt = *(struct VT0 **)p;
    return lib_dynamic_cast(vt->ti, Player_type, 1, p + vt->off, GameObject_type, p);
}

s32 FUN_00163408(f32 lo, f32 hi, struct Obj *a, struct Obj *b, u32 flags, s32 unused, f32 *outAmt, s32 *outX, V3 *pdir)
{
    V3 dir;
    V3 d;
    struct Hit hit;
    V3 acc;
    V3 v60;
    V3 t70, t80;
    struct Out o90, oA0, oB0;
    s32 spD0;
    s32 spC4, spC0;
    f32 m;

    s32 n, k, isPlayer;
    f32 f20, f21;
    struct Hit *ph2;


    if (FL(a) & B35) {
        lo *= FUN_00166380();
        hi *= FUN_00166380();
    }
    m = 1.0f;
    if (b && (FL(b) & B35)) {
        m = FUN_00166388();
        lo *= m;
        hi *= m;
    }
    if (FL(a) & 0x800000)
        return 0;
    if (b && FUN_00111760(D_004C0120) && (FL(b) & B35)) {
        lo += lo;
        hi += hi;
    }
    if (a && FUN_00111770(D_004C0120) && (FL(a) & B35)) {
        lo *= 0.5f;
        hi *= 0.5f;
    }
    if (b && (FL(b) & 8)) {
        char *str = D_003CE458;
        void *ra0;
        void *r;
#ifdef __mips__
        asm volatile("move %0,$31" : "=r"(ra0));
#else
        ra0 = __builtin_return_address(0);
#endif
        r = ((PFP0)(*(void ***)a)[1])();
        debug_print(2, str, ra0, *(s32 *)r);
        return 0;
    }
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    if (a) {
        if (b) {
            V3 *pb, *pa;
            f32 dx;

            pb = VCALL(PFP, b, 0x8);
            pa = VCALL(PFP, a, 0x8);
            dx = pb->x - pa->x;
            pb = VCALL(PFP, b, 0x8);
            pa = VCALL(PFP, a, 0x8);
            v3set(&d, dx, pb->y - pa->y, 0.0f);
            dir = d;
        }
        if (FL(a) & 0x100000)
            FUN_001ccbc8(a);
    }
    if (b) {
        if (a && (FL(b) & 0x100000) && (FL(a) & B36))
            FUN_001ccbc8(b);
    }
    if (a && b && (FL(a) & (((s64)0x8000) << 19)) && (FL(b) & B35)) {
        lo = 0.0f;
        hi = lo;
    }
    if (flags & 0x0C000000) {
        u16 rr;

        D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
        rr = (D_003F7278 >> 16) % 100;
        if (VCALL(PFI, VCALL(PFP, VCALL(PFP, a, 0x120), 0x68), 0x98) < rr) {
            if (flags & 0x08000000) {
                D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
                rr = (D_003F7278 >> 16) % 100;
                if (!(VCALL(PFI, VCALL(PFP, VCALL(PFP, a, 0x120), 0x68), 0x98) < rr)) {
                    flags &= 0xF3FFFFFF;
                    flags |= 0x04000000;
                    goto done_flags;
                }
            }
            flags &= 0xF3FFFFFF;
        }
    }
done_flags:
    hit_init(&hit, a, b);
    hit.flags = flags;
    if (hi <= lo) {
        hit.amt = lo;
    } else {
        s32 rnd;
        f64 u;
        f64 p;

        D_003F727C = D_003F727C * 0x19660D + 0x3C6EF35F;
        rnd = D_003F727C >> 16;
        u = lib_litodp(rnd);
        if (rnd < 0)
            u = lib_dpadd(u, 65536.0);
        p = lib_fmod(u, lib_fptodp((hi - lo) + 1.0f));
        hit.amt = lib_dptofp(lib_dpadd(lib_fptodp(lo), p));
    }
    hit.amt2 = hit.amt;
    if (b) {
        VCALL1(PFV, VCALL(PFP, b, 0x150), 0x50, &hit);
    }
    if (pdir) {
        d = *pdir;
        hit.pos = d;
    } else if (dir.x != 0.0f || dir.y != 0.0f) {
        d.x = -dir.x;
        d.y = -dir.y;
        d.z = -dir.z;
        normalize(&d);
        acc.x = 0.0f;
        acc.y = 0.0f;
        acc.z = 0.0f;
        if ((hit.flags & 0x7C000000) && a) {
            if (hit.flags & 0x20000000) {
                f32 fx, fy;

                t70 = d;
                v3set(&v60, t70.x * 300.0f, t70.y * 300.0f, t70.z * 300.0f);
                acc.z = 200.0f;
                acc.x += v60.x;
                acc.y += v60.y;
            }
            if (hit.flags & 0x10000000)
                PUSH(1000.0f, t80)
            if (hit.flags & 0x40000000)
                PUSH(100.0f, t70)
            if (hit.flags & 0x08000000)
                PUSH(20.0f, t70)
            if (hit.flags & 0x04000000) {
                s8 kind = (s8)VCALL(PFI, a, 0x48);

                if (kind == 0)
                    PUSH(30.0f, t70)
                else if (kind == 1)
                    PUSH(10.0f, t70)
            }
        } else {
            if (hit.flags & 0x10000)
                PUSH(100.0f, t70)
            if (hit.flags & 0x20000)
                PUSH(150.0f, t70)
            if (hit.flags & 0x40000)
                PUSH(200.0f, t70)
            if (hit.flags & 0x80000)
                PUSH(300.0f, t70)
            if (hit.flags & 0x100000)
                PUSH(1000.0f, t70)
        }
        hit.pos = acc;
    }
    if (!(FL(a) & (((s64)0xF000) << 21))) {
        VCALL1(PFV, a, 0xF0, &hit);
        FUN_00380f70(&hit, 2);
        return 1;
    }
    spD0 = 0;
    if (b)
        FL(b);
    if (!(flags & 0x20)
        && (FUN_0025a108(a), (VCALL(PFI, VCALL(PFP, a, 0x148), 0x38) & 8)
            || *(u8 *)((char *)VCALL(PFP, VCALL(PFP, VCALL(PFP, a, 0x120), 0x38), 0x50) + 0x10) == 0x14)
        && a) {
        if (b) {
            f32 cs = FUN_00142c98(a->ang);
            f32 sn = FUN_00142d50(a->ang);

            f32 zero;

            d.z = 0.0f;
            zero = d.z;
            d.x = cs;
            d.y = sn;
            if (zero < d.x * dir.x + d.y * dir.y + dir.z * zero) {
                if (VCALL(PFI, VCALL(PFP, VCALL(PFP, a, 0x120), 0x38), 0x40) & 0x80) {
                    s32 i = 0;
                    f32 ten = 10.0f;
                    V3 *pp;

                    FUN_001a43f8(lump_get_entry(D_003F7618, D_003CE4A0, 1), a, 1.0f);
                    v3set(&acc, zero, zero, zero); v3set(&v60, zero, zero, zero);
                    acc.x = FUN_00142c98(VCALL(PFI, a, 0x18)) * ten;
                    acc.y = FUN_00142d50(VCALL(PFI, a, 0x18)) * ten;
                    acc.z = ten;
                    pp = VCALL(PFP, a, 0x8);
                    t70 = *pp;
                    t70.z += a->fC * 0.5f;
                    do {
                        u32 r;
                        f32 rx, ry, rz;

                        do {
                            rx = 2.0f * frand() - 1.0f;
                            ry = 2.0f * frand() - 1.0f;
                            rz = 2.0f * frand() - 1.0f;
                            v60.x = rx;
                            v60.y = ry;
                            v60.z = rz;
                        } while (rx * rx + ry * ry + rz * rz > 1.0f);
                        v3scale(&v60, 5.0f);
                        v3add(&acc, &v60);
                        i++;
                        particle_add(D_005751E0, &t70, &acc, 0.0f);
                    } while (i < 50);
                }
                if (!(hit.flags & 0x8000)) {
                    debug_print(2, D_003CE4C0);
                    FUN_00380f70(&hit, 2);
                    return 0;
                }
                hit.amt *= 0.5f;
            }
        }
    }
    if (hit.flags & 0x800) {
        spD0 = 1;
        if (b) {
            if (FL(b) & 0x100000)
                FUN_001c87a0(b->f368, 0xF);
        }
        hit.amt *= 3.0f;
    }
    n = 0;
    k = 0;
    if (hit.flags & 1) {
        if (VCALL(PFI, VCALL(PFP, a, 0x148), 0x38) & 4)
            n = 1;
        if (VCALL(PFI, VCALL(PFP, a, 0x148), 0x38) & 2)
            k = 1;
    }
    if (n)
        k = 2;
    isPlayer = 0;
    if (FL(a) & 0x100000)
        isPlayer = 1;
    if (D_003F7598 && isPlayer == 1)
        hit.amt *= 0.5f;
    if ((FL(a) & 0x100000) && FUN_001ccca8(a != D_006C2DCC[0]))
        hit.amt *= 0.6f;
    {
        s32 s1 = 0;
        s32 cnt;
        f32 fcnt;

        f20 = VCALL(PFF, VCALL(PFP, a, 0x148), 0x58);
        ph2 = &hit;
        VCALL1(PFV, a, 0xF0, ph2);
        f21 = VCALL(PFF, VCALL(PFP, a, 0x148), 0x58);
        cnt = (s32)(f20 - f21 + 0.5f);
        fcnt = (f32)cnt;
        lib_sprintf(&d, D_003F77F0, (s32)(fcnt / m));
        if (b) {
            if (FL(b) & (((s64)0x8000) << 16)) {
                void *w;

                s1 = 1;
                w = handle_target(VCALL(PFP, VCALL(PFP, b, 0x130), 0x30));
                if (!(FL(w) & B35))
                    s1 = 0;
            }
            if (cnt > 0 && ((FL(b) & B35) || s1) && (FL(a) & B36) && 0.0f < f21) {
                struct Obj *tgt = 0;

                if (s1) {
                    struct VT0 *vt;
                    char *p;

                    p = (char *)handle_target(VCALL(PFP, VCALL(PFP, b, 0x130), 0x30));
                    tgt = dcast(p);
                } else if (FL(b) & 0x40000000) {
                    struct VT0 *vt = *(struct VT0 **)b;
                    void *v = lib_dynamic_cast(vt->ti, ActorProjectile_type, 1, (char *)b + vt->off, GameObject_type, b);

                    if (v) {
                        char *p;

                        hzero((H **)&acc);
                        hset((H **)&acc, (char *)handle_target((char *)v + 0x5C));
                        p = (char *)hget((H **)&acc);
                        tgt = dcast(p);
                        hfree((H **)&acc);
                    }
                } else {
                    struct VT0 *vt = *(struct VT0 **)b;

                    tgt = lib_dynamic_cast(vt->ti, Player_type, 1, (char *)b + vt->off, GameObject_type, b);
                }
                if (tgt && !FUN_001ccca8(tgt->f368))
                    FUN_0016a1e8(FUN_0016a1b0(), a, tgt->f368);
            }
        }
        if (D_003F7598 && b && (FL(a) & 0x100000)) {
            if (a->f784 == 0xF)
                goto st_ok;
            if (a->f784 == 0x10) {
            st_ok:
                if (!(hit.flags & 0x8020)) {
                    f32 c = FUN_00142c98(a->ang);
                    f32 s = FUN_00142d50(a->ang);

                    v3set(&acc, c, s, 0.0f);
                }
            }
        }
        {
            s32 big = 1.0f <= fcnt;
            s32 bit23 = ((s32)hit.flags >> 23) & 1;
            s32 bthere = 0;
            u32 bit36;

            if (b) {
                bthere = 1;
                if (!(FL(b) & B35))
                    bthere = 0;
            }
            bit36 = (u32)((u64)FL(a) >> 36) & 1;
            if (D_003FA9A4 && big && !bit23 && (bthere || bit36)) {
                void *q = FUN_0017b380(0xA8);
                V3 *pp = VCALL(PFP, a, 0x8);

                acc = *pp;
                FlyingText_construct(q, &acc, &d, spD0, isPlayer, k, 0, 0);
            }
        }
    }
    if ((FL(a) & 0x100000) && 1.0f <= hit.amt)
        FUN_001c4eb8(a);
    if (a) {
        s32 s0 = (s32)(FL(a) >> 23) & 1;
        s32 v = (FL(a) & (((s64)0xC000) << 21)) != 0;

        if (s0 && v) {
            void *s2;
            V3 *pp;

            spC0 = 0;
            if (QUERY(0x78, (struct Out *)&acc, (struct Out *)&v60, (struct Out *)&t70, a->f2C)) {
                s2 = a->f2C;
                spC0 = QUERY2(0x58, &o90, &oA0, &oB0, s2);
            }
            if (FL(a) & (((s64)0x8000) << 27)) {
                spC4 = 0xD;
                spC0 = *imin(&spC0, &spC4);
            }
            if (FL(a) & (((s64)0x8000) << 28))
                spC0 = 0;
            pp = VCALL(PFP, a, 0x8);
            acc = *pp;
            FUN_00165dd8(&acc, spC0);
        }
    }
    if (outAmt)
        *outAmt = hit.amt;
    if (outX)
        *outX = hit.x20;
    FUN_00380f70(ph2, 2);
    return 1;
}
