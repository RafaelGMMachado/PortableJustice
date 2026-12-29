/* FUN_002a98d8: atualização de um efeito preso a um objeto; o estado (char em 0x14C) escolhe o poder.
 * Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Ref { char p0[0xC]; void *fC; } Ref;
typedef struct H { Ref *p; } H;
typedef struct Tgt { H h; char p4[8]; s32 anim; } Tgt;
typedef struct Mtx { f32 m[12]; } Mtx;
typedef struct Emitter { char p0[0x58]; } Emitter;

struct Obj {
    char *vt;           /* 0x000 */
    char p4[0x114];
    Tgt t118;           /* 0x118 */
    char p128[4];
    V3 f12C;            /* 0x12C */
    V3 f138;            /* 0x138 */
    s32 f144;           /* 0x144 */
    s32 frames;         /* 0x148 */
    s8 state;           /* 0x14C */
    char p14d[3];
    s32 f150;           /* 0x150 */
    char p154[4];
    H h158;             /* 0x158 */
    H h15C;             /* 0x15C */
    H h160;             /* 0x160 */
    u16 f164, f166, f168, f16A;
    s32 f16C;           /* 0x16C */
    s32 hit[2];         /* 0x170 */
    s32 f178;           /* 0x178 */
    s32 f17C;           /* 0x17C */
    void *snd;          /* 0x180 */
};

struct Msg { struct Obj *o; f32 k; V3 v; u16 h; s32 n; };

struct Hit {
    H a;                /* 0x00 */
    H b;                /* 0x04 */
    f32 amt;            /* 0x08 */
    f32 amt2;           /* 0x0C */
    u32 flags;          /* 0x10 */
    V3 pos;             /* 0x14 */
    s32 x20;            /* 0x20 */
    s32 x24;            /* 0x24 */
};

struct Trail { s32 fx; V3 a; V3 b; s32 time; H h; };
struct Mgr { char p0[0x5C]; s32 count; char p60[0x194]; struct Trail *slot[60]; };

struct Player { char p0[0x6C]; char *obj; char p70[0x48]; };

struct Ray2 { V2 o; V2 d; };
struct Circle { V2 c; f32 r; };

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFVI)(void *, s32);
typedef void (*PFVPI)(void *, void *, s32);
typedef s32 (*PFII)(void *, s32);

static inline void *vget(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))
#define SETPOS(o, p) VCALL1(PFV, o, 0x10, p)
#define YAW(o) vint(o, 0x18)
#define SETYAW(o, v) VCALL1(PFVI, o, 0x20, (s16)(v))
#define GET(h) ((char *)FUN_0025a298(h))

extern s32 FUN_00181f50(void *, s32);
extern void FUN_00258758(void *, struct Msg *);
extern void FUN_00188d68(V3 *, void *);
extern void *handle_target(H *);
extern void handle_set(H *, void *);
extern void FUN_00380f70(void *, s32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00140fb0(Mtx *);
extern void FUN_00141bf0(Mtx *, s32, s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern void FUN_001a36b8(s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s16 FUN_00142d70(f32, f32);
extern void FUN_001427d0(V3 *, Mtx *, V3 *);
extern void particle_add(Emitter *, V3 *, V3 *, f32);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00188c88(void *);
extern void FUN_0011dd38(void *, f32, s32, s32, s32, s32, s32);
extern struct Mgr *FUN_00296300(void);
/* operator new do jogo. O gcc 2.95 so' marca o retorno como "sem alias" pelo nome da funcao; sem isso muda a
 * ordem do store de `time` em relacao aos argumentos da chamada seguinte. */
#ifdef __mips__
extern void *__builtin_new(s32) __asm__("FUN_0017c778");
#else
extern void *FUN_0017c778(s32);
#define __builtin_new FUN_0017c778
#endif
#ifdef __mips__
extern s32 FUN_0018eb40(V3 *, V3 *, f32, s32, s32, u32, f32);
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif
extern void FUN_00174ae0(void *);
#ifdef __mips__
extern s32 FUN_002a0f28(s32);
#else
extern unsigned short FUN_002a0f28(s32);
#endif
#ifdef __mips__
extern s32 FUN_002a1390(s32);
#else
extern unsigned short FUN_002a1390(s32);
#endif
extern s32 FUN_002a0df0(s32);
extern void FUN_002a0d88(s32, s32);
extern void FUN_002a0d08(s32, s32);
extern void FUN_001894d0(V3 *, void *, s32);
extern s32 lib_fixunssfsi(f32);
extern f32 FUN_002ca018(void *, u32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_002ab930(void *);
extern s32 FUN_00180d48(void *);
extern void FUN_00180f88(void *, void *, V3 *, s32, s32, V3 *, s32 *, s32, f32);
extern s32 FUN_0018e238(s32);
extern s32 FUN_0018de00(s32, s32, f32, s32, s32, s32, s32, s32);
extern void FUN_0018e058(s32, V3 *, V3 *, f32);
extern void FUN_00259670(void *, s32, V3 *);
extern s32 FUN_00145630(struct Ray2 *, struct Circle *, f32 *);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);

asm(".extern D_003FBB20, 4");
asm(".extern D_003FBB24, 4");
extern s32 D_003FBB20;
extern f32 D_003FBB24;
extern s32 D_003F736C;
extern V3 D_006CA798;
extern V3 D_004D5838;
extern char D_003E56F0[];
extern char D_003E5708[];
extern char D_003E5830[];
extern char D_003E5840[];
extern char D_003E5858[];
extern char D_003E5868[];
extern char D_003E5878[];
extern Emitter D_006CADD8;
extern Emitter D_006CAE30;
extern Emitter D_006CAE88;
extern Emitter D_006CB040;
extern Emitter D_006CB098;
extern struct Player D_006C2D60[];
extern void *D_006C2DCC[], *D_006C2E84[];

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v2set(V2 *v, f32 x, f32 y)
{
    v->x = x;
    v->y = y;
}
static inline void vzero(V3 *v)
{
    v->x = 0.0f;
    v->z = 0.0f;
    v->y = 0.0f;
}
static inline V3 *v3addp(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
    return r;
}
static inline void v3copy(V3 *d, V3 *s)
{
    *d = *s;
}
static inline void mtx_zero(Mtx *m)
{
    lib_memset(m, 0, 0x30);
}
static inline void cir_zero(struct Circle *c, V2 *z)
{
    v2set(z, 0.0f, 0.0f);
    c->c = *z;
    c->r = 0.0f;
}
static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}
static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline V3 v3subr(V3 *a, V3 *b)
{
    V3 r;

    v3set(&r, a->x - b->x, a->y - b->y, a->z - b->z);
    return r;
}
static inline V3 v3addr(V3 *a, V3 *b)
{
    V3 r;

    v3set(&r, a->x + b->x, a->y + b->y, a->z + b->z);
    return r;
}
static inline void v3addto(V3 *v, V3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}
static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}
static inline void v3mul(V3 *v, f32 k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}
static inline void v3crossp(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}
static inline V3 v3cross(V3 *a, V3 *b)
{
    V3 r;

    v3set(&r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
    return r;
}

/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline V3 v3norm(V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3mul(v, s);
    return *v;
}
static inline V2 v2norm(V2 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y);

    v->x *= s;
    v->y *= s;
    return *v;
}

static inline void v3lift(V3 *r, V3 *a, V3 *b, f32 h)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z + h);
}
static inline void vzero3(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}
static inline void trail_init(struct Trail *t)
{
    vzero3(&t->a);
    vzero3(&t->b);
    t->h.p = 0;
    handle_set(&t->h, 0);
}

static inline void hit_init(struct Hit *h, void *a, void *b)
{
    h->a.p = 0;
    handle_set(&h->a, a);
    h->b.p = 0;
    handle_set(&h->b, b);
    h->amt = 0.0f;
    h->flags = 0;
    v3set(&h->pos, 0.0f, 0.0f, 0.0f);
    h->x20 = 0;
    h->x24 = 1;
}

/* os ramos dividem a mesma região da pilha, como no C++ original (CODEGEN_MAP C34) */
union Locals {
    struct { V3 d; s32 p0; V3 t; s32 p1; struct Hit hit; } f;
    struct { Mtx m; V3 v; s32 p0; V3 x; s32 p1; V3 p; s32 p2; V3 tmp; } a;
    struct { V3 a; s32 p0; V3 b; } bt;
    struct { V3 v; } bs;
    struct { V3 dir; s32 p0; V3 p; s32 p1; V3 v; } bl;
    struct {
        V3 p; s32 p0; V3 d; s32 p1;
        union {
            struct { V3 r; } n;                                 /* 0x40 */
            struct { V3 q; s32 p0; V3 w; s32 p1; V3 v; } l;     /* 0x40 */
            struct {
                V3 e; s32 p0; V3 up; s32 p1; V3 s; s32 p2; s32 pad70[8];
                V3 tmp; s32 p3; V3 a; s32 p4; V3 t; s32 p5; V3 neg; s32 p6;
            } g;
        } u;
    } d;
    struct {
        V3 p; s32 p0; V3 c; s32 p1; V3 r; s32 p2; V3 d; s32 p3;
        union { V3 w; V2 from; } s; s32 p4;                     /* 0x60 */
        V2 to; s32 p5[2];                                       /* 0x70 */
        struct Ray2 ray;                                        /* 0x80 */
        union { V2 v; struct Circle cir; } t9; s32 p6;          /* 0x90 */
        V2 ta; s32 p7[2];                                       /* 0xA0 */
        s32 pad[8];
        V2 td;                                                  /* 0xD0 */
    } e;
};

void ScientificTank_v23(struct Obj *o)
{
    struct Msg msg;
    union Locals l;

    if (o->f178 == 0 && FUN_00181f50(o, 0x258) == 0)
        return;

    msg.o = o;
    msg.k = 1.0f;
    {
        V3 *mv = &msg.v;
        vzero3(mv);
    }
    msg.h = 0;
    msg.n = 0;
    FUN_00258758(o, &msg);

    if (o->f150) {
        if (!D_003FBB20) {
            vzero3(&D_006CA798);
            D_003FBB20 = 1;
        }
        if (++o->frames == 1) {
            D_006CA798 = *POS(o);
            D_003FBB24 = vflt(vget(o, 0x148), 0x58) * 0.25f;
        }
        FUN_00188d68(&l.f.t, o);
        v3set(&l.f.d, l.f.t.x * 2.5f, l.f.t.y * 2.5f, 0.0f);
        SETPOS(o, v3addp(&l.f.t, &D_006CA798, &l.f.d));
        {
        H *hh = &o->h158;
        if (hh->p) {
            char *a = GET(hh);

            SETPOS(a, v3addp(&l.f.t, &D_006CA798, &l.f.d));
        }
        }
        {
        H *hh = &o->h15C;
        if (hh->p) {
            char *a = GET(hh);

            SETPOS(a, v3addp(&l.f.t, &D_006CA798, &l.f.d));
        }
        }
        if (o->frames >= 0xF) {
            hit_init(&l.f.hit, o, 0);
            l.f.hit.amt = D_003FBB24;
            VCALL1(PFV, o, 0xF0, &l.f.hit);
            o->frames = 1;
            FUN_00380f70(&l.f.hit, 2);
        }
    } else if (o->state == 'A') {
        Mtx *pm;
        s32 i;

        SETYAW(o, YAW(o) + 0x64);
        mtx_zero(&l.a.m);
        pm = &l.a.m;
        FUN_00140fb0(pm);
        o->f144 += 0x5DC;
        if (o->f144 > 0xFFFE)
            o->f144 = 0;
        FUN_00141bf0(pm, 0, (s16)o->f144);
        if (!o->snd) {
            o->snd = lump_get_entry(D_003E5830, D_003E5840, 1);
            if (o->snd) {
                l.a.v = *POS(o);
                FUN_001a36b8(o->f17C = FUN_001a4640(o->snd, &l.a.v, 1.0f));
            }
        }
        for (i = 0; i <= 0xFFFD; i += 0x2710) {
            f32 c, s, s2;

            c = FUN_00142c98(i + D_003F736C);
            s = FUN_00142d50(i + D_003F736C);
            s2 = FUN_00142d50(i + D_003F736C);
            v3set(&l.a.p, c, s, s2);
            v3scale(&l.a.v, &l.a.p, 6.0f);
            FUN_001427d0(&l.a.v, pm, &l.a.v);
            v3add(&l.a.p, &o->f12C, &l.a.v);
            particle_add(&D_006CADD8, &l.a.p, &D_004D5838, 0.0f);
            v3sub(&l.a.tmp, &o->f138, &l.a.v);
            l.a.p = l.a.tmp;
            particle_add(&D_006CAE30, &l.a.p, &D_004D5838, 0.0f);
        }
    } else if (o->state == 'B') {
        SETYAW(o, YAW(o) - 0x3E8);
        if (FUN_00188c60(o) % 200 == 100) {
            s32 time = FUN_00188c60(o) % 60 + 0x3C;
            struct Mgr *mgr;
            V3 *pa = &o->f12C;
            V3 *pb = &o->f138;
            s32 i;

            FUN_0011dd38(o, 0.0f, time, 0, 0xFF, 0x64, 0x78);
            mgr = FUN_00296300();
            for (i = 0; i < 0x3C; i++) {
                if (!mgr->slot[i]) {
                    struct Trail *t = __builtin_new(0x24);

                    trail_init(t);
                    t->a = *pa;
                    t->b = *pb;
                    t->time = time;
                    handle_set(&t->h, 0);
                    {
                    Ref *rf = t->h.p;

                    v3copy(&l.bt.a, pa);
                    v3copy(&l.bt.b, pb);
                    if (rf) {
                        V3 *q;

                        q = POS(GET(&t->h));
                        l.bt.a.x += q->x;
                        l.bt.a.y += q->y;
                        l.bt.a.z += q->z;
                        q = POS(GET(&t->h));
                        l.bt.b.x += q->x;
                        l.bt.b.y += q->y;
                        l.bt.b.z += q->z;
                    }
                    }
#ifdef __mips__
                    t->fx = FUN_0018eb40(&l.bt.a, &l.bt.b, 1.0f, 0x12C, 8, 0xC87864FF, 0.5f);
#else
                    t->fx = FUN_0018eb40(&l.bt.a, &l.bt.b, 0x12C, 8, 0xC87864FF, 1.0f, 0.5f);
#endif
                    mgr->slot[i] = t;
                    mgr->count++;
                    break;
                }
            }
        }
        if (!o->snd) {
            o->snd = lump_get_entry(D_003E5858, D_003E5840, 1);
            if (o->snd) {
                l.bs.v = *POS(o);
                FUN_001a36b8(o->f17C = FUN_001a4640(o->snd, &l.bs.v, 1.0f));
            }
        }
        if (D_003F736C % 15 == 0) {
            s32 i;

            for (i = 0; i <= 0xFFFD; i += 0x3E8) {
                f32 c, s;

                c = FUN_00142c98(i);
                s = FUN_00142d50(i);
                v3set(&l.bl.dir, c, s, 0.0f);
                v3set(&l.bl.v, l.bl.dir.x * 12.0f, l.bl.dir.y * 12.0f, l.bl.dir.z);
                v3lift(&l.bl.p, &o->f12C, &l.bl.v, 25.0f);
                particle_add(&D_006CAE88, &l.bl.p, &D_004D5838, 0.0f);
            }
        }
    } else if (o->state == 'C') {
        SETYAW(o, YAW(o) + 0xFA);
    } else if (o->state == 'D') {
        {
            Ref *r = o->t118.h.p;

            if (r) {
                H *hh = &o->h160;
                void *x;

                x = r->fC;
                if (!o->h160.p && x != 0) {
                    o->f16A = 0;
                    o->f168 = 0;
                    o->f166 = 0;
                    o->f164 = 0;
                    handle_set(hh, x);
                    FUN_00174ae0(o->t118.h.p);
                }
            }
        }
        {
        H *hs = &o->h15C;
        if (hs->p) {
            s32 yaw;
            Tgt *tg = &o->t118;

            SETPOS(GET(&o->h15C), POS(o));
            yaw = YAW(GET(&o->h15C));
            SETYAW(GET(&o->h15C), yaw + 0x12C);
            if (FUN_002a0f28(tg->anim) < FUN_002a1390(tg->anim)) {
                s32 i;

                for (i = 0; i < 4; i++) {
                    V3 *q;

                    FUN_001894d0(&l.d.p, GET(&o->h15C), i);
                    q = POS(o);
                    v3set(&l.d.d, l.d.p.x - q->x, l.d.p.y - q->y, 0.0f);
                        v3mul(&l.d.d, invsqrt(l.d.d.x * l.d.d.x + l.d.d.y * l.d.d.y + l.d.d.z * l.d.d.z));
                        l.d.u.n.r = l.d.d;
                    v3mul(&l.d.d, 20.0f);
                    particle_add(&D_006CB040, &l.d.p, &l.d.d, 0.0f);
                }
                l.d.p = *POS(o);
                l.d.d = *POS(o);
                l.d.d.z += 95.0f;
                for (i = 0; i < 5; i++) {
                    v3sub(&l.d.u.l.v, &l.d.d, &l.d.p);
                    v3scale(&l.d.u.l.w, &l.d.u.l.v, FUN_00188c88(o));
                    v3add(&l.d.u.l.q, &l.d.p, &l.d.u.l.w);
                    particle_add(&D_006CB040, &l.d.u.l.q, &D_004D5838, 0.0f);
                }
            }
        }
        }
        if (!o->f178) {
            f32 a = FUN_002ca018(o, 0);
            f32 b = FUN_002ca018(o, 1);

            Tgt *tg;

            if ((a < 300.0f && !(actor_get_flags(D_006C2DCC[0]) & 0x800000) && (tg = &o->t118, !FUN_002a0df0(tg->anim)))
                || (b < 300.0f && !(actor_get_flags(D_006C2E84[0]) & 0x800000) && (tg = &o->t118, !FUN_002a0df0(tg->anim))))
                FUN_002a0d88(tg->anim, 0);
            else if (a > 300.0f && b > 300.0f && (tg = &o->t118, FUN_002a0df0(tg->anim)))
                FUN_002a0d08(tg->anim, 0);
        }
        {
        H *hT = &o->h160;
        H *hm;

        FUN_002ab930(o);
        if (o->h160.p && (hm = &o->h158, hm->p)) {
            char *w = vget(vget(GET(hT), 0x120), 0x38);

            {
                char *o_ = w;
                VE *e_ = VENT(o_, 0x28);

                char *th = o_ + e_->d;
                void *arg = GET(hT);

                ((PFVPI)e_->f)(th, arg, 1);
            }
            {
            s32 lim = 0x3C;
            s32 cnt;
            cnt = o->f16A + 1;
            o->f16A = cnt;
            if ((cnt & 0xFFFF) >= lim) {
                f32 one;
                f32 tt, tu;
                s32 n;

                if (o->f16A == lim) {
                    char *a = GET(hT);
                    void *snd;
                    void *snd2;

                    FUN_00188fd0(a, actor_get_flags(GET(hT)) & ~((s64)0x200200));
                    snd = lump_get_entry(D_003E5868, D_003E5708, 1);
                    l.d.p = *POS(GET(hT));
                    FUN_001a4640(snd, &l.d.p, 1.0f);
                    snd2 = lump_get_entry(D_003E5868, D_003E56F0, 1);
                    l.d.p = *POS(o);
                    FUN_001a4640(snd2, &l.d.p, 1.0f);
                }
                one = 1.0f;
                {
                    f32 dy;
                    V3 *a, *b;
                    s32 ang, cur, step;

                    a = POS(GET(hT));
                    b = POS(o);
                    dy = a->y - b->y;
                    a = POS(GET(hT));
                    b = POS(o);
                    ang = FUN_00142d70(dy, a->x - b->x);
                    cur = YAW(GET(hm));
                    step = (s16)((s16)(ang - cur) * 0.25f);
                    SETYAW(GET(hm), cur + step);
                }
                o->f166++;
                o->f164++;
                o->f168++;
                tt = o->f166 / 60.0f;
                if (tt > one)
                    o->f166 = 0;
                tu = o->f168 / 9.0f;
                if (tu > one)
                    o->f168 = 0;
                FUN_001894d0(&l.d.p, GET(hm), 0);
                l.d.d = *POS(GET(hT));
                {
                    f32 k = vflt(GET(hT), 0x38);
                    k = k * vflt(GET(hT), 0x78) * tt + 0.2f;

                    l.d.u.g.e.x = l.d.d.x - l.d.p.x;
                    l.d.u.g.e.y = l.d.d.y - l.d.p.y;
                    l.d.d.z += k;
                    l.d.u.g.e.z = l.d.d.z - l.d.p.z;
                    {
                        /* up = (0, 0, 1): os zeros entram como inteiro, e o produto vetorial os relê */
                        s32 *u = (s32 *)&l.d.u.g.up;

                        l.d.u.g.up.z = one;
                        u[0] = 0;
                        u[1] = 0;
                    }
                }
                v3set(&l.d.u.g.s, 0.0f, 0.0f, 0.0f);
                v3crossp(&l.d.u.g.tmp, &l.d.u.g.e, &l.d.u.g.up);
                l.d.u.g.s = l.d.u.g.tmp;
                v3mul(&l.d.u.g.s, invsqrt(l.d.u.g.s.x * l.d.u.g.s.x + l.d.u.g.s.y * l.d.u.g.s.y + l.d.u.g.s.z * l.d.u.g.s.z));
                l.d.u.g.tmp = l.d.u.g.s;
                v3mul(&l.d.u.g.s, 25.0f);
                {
                    v3set(&l.d.u.g.neg, -l.d.u.g.s.x, -l.d.u.g.s.y, -l.d.u.g.s.z);
                    v3sub(&l.d.u.g.t, &l.d.u.g.neg, &l.d.u.g.s);
                    v3scale(&l.d.u.g.a, &l.d.u.g.t, tu);
                    v3add(&l.d.u.g.tmp, &l.d.u.g.s, &l.d.u.g.a);
                    v3addto(&l.d.u.g.e, &l.d.u.g.tmp);
                }
                n = FUN_00180d48(vget(vget(GET(hT), 0x138), 0x10));
                {
                    s32 count = 0;

                    while (count < 0x14 && n > 0) {
                        s32 idx, yaw, out;
                        void *model, *anim;

                        count++;
                        idx = (s32)FUN_00188c60(o) % n;
                        v3set(&l.d.u.g.tmp, 0.0f, 0.0f, 0.0f);
                        model = vget(vget(GET(hT), 0x138), 0x10);
                        anim = vget(vget(vget(GET(hT), 0x120), 0x40), 0x58);
                        l.d.u.g.a = *POS(GET(hT));
                        yaw = YAW(GET(hT));
                        FUN_00180f88(model, anim, &l.d.u.g.a, yaw, idx, &l.d.u.g.tmp, &out, 0, vflt(GET(hT), 0x78));
                        particle_add(&D_006CB040, &l.d.u.g.tmp, &D_004D5838, 0.0f);
                    }
                }
                v3add(&l.d.u.g.tmp, &l.d.p, &l.d.u.g.e);
                l.d.d = l.d.u.g.tmp;
                {
                    s32 i;

                    for (i = 0; i < 10; i++) {
                        v3scale(&l.d.u.g.a, &l.d.u.g.e, FUN_00188c88(o));
                        v3add(&l.d.u.g.tmp, &l.d.p, &l.d.u.g.a);
                        particle_add(&D_006CB040, &l.d.u.g.tmp, &D_004D5838, 0.0f);
                    }
                }
                if (!FUN_0018e238(o->f16C))
                    o->f16C = FUN_0018de00(3, 0x3E8, 0.2f, 2, 0x96, 0x32, 0xC8, 8);
                FUN_0018e058(o->f16C, &l.d.p, &l.d.d, 0.1f);
            } else {
                VCALL1(PFVI, vget(GET(hT), 0x138), 0x58, 0xFF000000);
            }
        }
        }
        }
    } else if (o->state == 'E') {
        s32 j;

        if (!o->snd) {
            o->snd = lump_get_entry(D_003E5878, D_003E5840, 1);
            if (o->snd) {
                l.e.p = *POS(o);
                FUN_001a36b8(o->f17C = FUN_001a4640(o->snd, &l.e.p, 1.0f));
            }
        }
        SETYAW(o, YAW(o) + 0x96);
        for (j = 0; j < 12; j++) {
            s32 i;

            v3set(&l.e.p, 0.0f, 0.0f, 0.0f);
            FUN_00259670(o, j, &l.e.p);
            l.e.c = *POS(o);
            l.e.c.z = l.e.p.z;
            v3sub(&l.e.d, &l.e.p, &l.e.c);
            v3mul(&l.e.d, invsqrt(l.e.d.x * l.e.d.x + l.e.d.y * l.e.d.y + l.e.d.z * l.e.d.z));
            l.e.r = l.e.d;
            v3scale(&l.e.s.w, &l.e.r, 175.0f);
            v3add(&l.e.d, &l.e.p, &l.e.s.w);
            particle_add(&D_006CB098, &l.e.d, &D_004D5838, 0.0f);
            v2set(&l.e.s.from, l.e.p.x, l.e.p.y);
            v2set(&l.e.to, l.e.d.x, l.e.d.y);
            v2set(&l.e.t9.v, 0.0f, 0.0f);
            v2set(&l.e.td, 0.0f, 0.0f);
            l.e.ray.o = l.e.t9.v;
            l.e.ray.d = l.e.td;
            l.e.ray.o = l.e.s.from;
            v2set(&l.e.ta, l.e.to.x - l.e.s.from.x, l.e.to.y - l.e.s.from.y);
            {
                f32 k = invsqrt(l.e.ta.x * l.e.ta.x + l.e.ta.y * l.e.ta.y);

                l.e.ta.x *= k;
                l.e.ta.y *= k;
            }
            l.e.t9.v = l.e.ta;
            l.e.ray.d = l.e.t9.v;
            for (i = 0; i < 2; i++) {
                f32 dist;
                V3 *a, *b;

                cir_zero(&l.e.t9.cir, &l.e.ta);
                a = POS(D_006C2D60[i].obj);
                b = POS(D_006C2D60[i].obj);
                v2set(&l.e.ta, a->x, b->y);
                l.e.t9.cir.c = l.e.ta;
                l.e.t9.cir.r = vflt(D_006C2D60[i].obj, 0x28);
                dist = 0.0f;
                FUN_00145630(&l.e.ray, &l.e.t9.cir, &dist);
                if (dist > 0.0f && dist < 175.0f && !o->hit[i]) {
                    char *pl = D_006C2D60[i].obj;
                    char *wp = *(char **)(pl - (-(*(s32 *)(pl + 0x784) * 4)) + 0x72C);
                    s32 two = 2;
                    char *o_ = wp;
                    VE *e_ = (VE *)(*(char **)(o_ + 0xC) + 0x28);

                    if (((PFII)e_->f)(o_ + e_->d, 2))
                        *(s32 *)(pl + 0x78C) = two;
                    FUN_00163408(15.0f, 15.0f, D_006C2D60[i].obj, 0, 0, 0, 0, 0, 0);
                    o->hit[i] = 1;
                } else if (dist <= 0.0f) {
                    o->hit[i] = 0;
                }
            }
        }
    }
}
