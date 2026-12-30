#include "../include/function_names.h"
asm(".extern D_003FBBC8, 4\n.extern D_003FBBCC, 4\n.extern D_003FBBD0, 4\n.extern D_003FBBD4, 4");
asm(".extern D_003FBBD8, 4\n.extern D_003FBBDC, 4\n.extern D_003FBBE0, 4\n.extern D_003FBBE4, 4");
asm(".extern D_003FBBE8, 4\n.extern D_003FBBEC, 4\n.extern D_003FBBF0, 4\n.extern D_003FBBF4, 4");
asm(".extern D_003FBBF8, 4\n.extern D_003FBBFC, 4\n.extern D_003FBC00, 4\n.extern D_003FBC04, 4");
asm(".extern D_003FBC08, 4\n.extern D_003FBC0C, 4");
asm(".extern D_003F9AF8, 4\n.extern D_003F9AD8, 4\n.extern D_003F9AC0, 4\n.extern D_003F9B00, 4");
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* Chefe (só os campos usados aqui). */
typedef struct Boss {
    char *vt;               /* 0x000 */
    char p4[0x500];
    s32 state;              /* 0x504 */
    s32 prevState;          /* 0x508 */
    char p50C[8];
    s32 t;                  /* 0x514 */
    char p518[0x2C];
    f32 radius;             /* 0x544 */
    f32 drop;               /* 0x548 */
    f32 height;             /* 0x54C */
    char *anim;             /* 0x550 */
    s32 f554;               /* 0x554 */
    s32 f558;               /* 0x558 */
    s32 f55C;
    u64 flags;              /* 0x560 */
    char p568[0xC];
    V3 ring[8];             /* 0x574 */
    s32 f5D4;
    s32 f5D8;
    s32 f5DC;
    s32 f5E0;
    s32 f5E4;
    char p5E8[0x260];
    s32 sound;              /* 0x848 */
} Boss;

typedef struct Part { char p0[0xC]; char *vt; } Part;

typedef struct Hero {
    char *vt;
    char p4[0x76C];
    Part *f770;             /* 0x770 */
    char p774[0x10];
    s32 f784;               /* 0x784 */
    char p788[4];
    s32 f78C;               /* 0x78C */
} Hero;

typedef struct Slot {       /* 0xB8 */
    char p0[0x6C];
    Hero *f6C;
    Hero *f70;
    char p74[0x44];
} Slot;

/* Raio entre dois pontos. */
typedef struct Bolt {       /* 0x24 */
    s32 id;
    V3 a;
    V3 b;
    s32 life;
    void *h;
} Bolt;

/* Efeito com atraso. */
typedef struct Fx {         /* 0x1C */
    void (*fn)();
    s32 delay;
    f32 size;
    V3 pos;
    s32 f18;
} Fx;

typedef struct FxMgr {
    char p0[0x58];
    s32 nFx;                /* 0x58 */
    s32 nBolt;              /* 0x5C */
    char p60[4];
    Fx *fx[100];            /* 0x64 */
    Bolt *bolt[60];         /* 0x1F4 */
} FxMgr;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef s32 (*PFI1)(void *, s32);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *);
typedef void (*PFVI)(void *, s32);
typedef void (*PFVP)(void *, void *);
typedef void (*PFVF)(void *, f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define MODEL(o) VCALL(PFP, o, 0x138)

/* Instantes da sequência: estáticos da função no C++ (constantes com guarda de inicialização). */
/* Os marcos da troca de forma sao preenchidos na primeira chamada (INIT), atraves de um cast. O `const` e so para o
   casamento: no PC ele fazia o compilador apagar as nove gravacoes, e o Brainiac nunca passava para a segunda forma. */
#ifdef __mips__
extern const s32 D_003FBBC8, D_003FBBD0, D_003FBBD8, D_003FBBE0, D_003FBBE8, D_003FBBF0, D_003FBBF8, D_003FBC00, D_003FBC08;
#else
extern s32 D_003FBBC8, D_003FBBD0, D_003FBBD8, D_003FBBE0, D_003FBBE8, D_003FBBF0, D_003FBBF8, D_003FBC00, D_003FBC08;
#endif
extern s32 D_003FBBCC, D_003FBBD4, D_003FBBDC, D_003FBBE4, D_003FBBEC, D_003FBBF4, D_003FBBFC, D_003FBC04, D_003FBC0C;
extern u32 D_003F7278;
extern s32 D_003F736C;
extern s32 D_003FABF8;
extern f32 D_003F9AF8;
extern char *D_003F9AD8;
extern char *D_003F9AC0;
extern char *D_003F9B00;
extern char *D_003F9B04;
extern char D_003F9AF0[];
extern void *D_003FBB98;
extern char D_003E7130[], D_003E7148[], D_003E7190[], D_003E71B0[], D_003E71D0[], D_003E7348[], D_003E7360[], D_003E7370[];
extern char D_003E73A8[], D_003E73B8[], D_003E73C8[];
extern char D_006CBA48[], D_006CBAA0[], D_006CBB50[];
extern V3 D_004D5838;
extern Slot D_006C2D60[];

extern u32 FUN_00188c60(void *);
extern FxMgr *FUN_00296300(void);
extern void *FUN_0017c778(s32);
extern void handle_set(void *, void *);
extern void *handle_target(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_002caaf0(Boss *, s32);
extern void FUN_002cae10(Boss *, char *);
#ifdef __mips__
extern void FUN_00180f88(void *, void *, V3, s32, s32, V3 *, f32 *, void *, f32);
#else
extern void FUN_00180f88(void *, void *, BYREF(V3), s16, s32, V3 *, f32 *, void *, f32);
#endif
#ifdef __mips__
extern s32 FUN_0018eb40(V3, V3, f32, s32, s32, u32, f32);
#else
extern s32 FUN_0018eb40(BYREF(V3), BYREF(V3), s32, s32, u32, f32, f32);
#endif
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_001a5a38(char *, char *, V3 *, f32);
extern void FUN_001a5a88(char *, char *, void *, f32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, u64);
#ifdef __mips__
extern void FUN_0010dbe0(s32, V3, s32, f32, f32);
#else
extern void FUN_0010dbe0(s32, BYREF(V3), s32, f32, f32);
#endif
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_001a36b8(s32);
extern void FUN_001a4038(s32);
extern void FUN_0015ead0(s32, f32);
extern void FUN_00188d68(V3 *, void *);
extern void FUN_00258300(void *);
#ifdef __mips__
extern void *FUN_001846f0(char *, V3, s32, s32);
#else
extern void *FUN_001846f0(char *, BYREF(V3), s32, s32);
#endif
extern s32 FUN_001ccca8(s32);
extern void FUN_00297f10();
extern void FUN_002d4348();

#define INIT(guard, var, val) if (!guard) { *(s32 *)&var = val; guard = 1; }

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline s32 rndRange(s32 lo, s32 hi)
{
    return lo + (s32)rnd() % (hi - lo);
}

static inline f32 rndf(void)
{
    return (f32)(s32)rnd() * (1.0f / 65536.0f);
}

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *v, V3 *o)
{
    v->x += o->x;
    v->y += o->y;
    v->z += o->z;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_sub(V3 *o, V3 *a, V3 *b)
{
    v3_set(o, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_mul(V3 *o, V3 *a, f32 s)
{
    v3_set(o, a->x * s, a->y * s, a->z * s);
}

static inline void v3_sum(V3 *o, V3 *a, V3 *b)
{
    v3_set(o, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline Bolt *newBolt(V3 *a, V3 *b, s32 life, s32 kind, f32 size, V3 *ta, V3 *tb, V3 *tb2)
{
    Bolt *t = FUN_0017c778(sizeof(Bolt));
    void *h;

    v3_zero(&t->a);
    v3_zero(&t->b);
    t->h = 0;
    handle_set(&t->h, 0);
    t->a = *a;
    t->b = *b;
    asm("" : "+m"(t->b)); /* só ordem: deixa o store de life por último, no delay slot do jal */
    t->life = life;
    handle_set(&t->h, 0);
    h = t->h;
    *ta = *a;
    *tb = *b;
    if (h) {
        v3_add(ta, POS(handle_target(&t->h)));
        v3_add(tb, POS(handle_target(&t->h)));
    }
#ifdef __mips__
    t->id = FUN_0018eb40(*ta, *tb2, size, kind, 8, 0xC87864FF, 0.5f);
#else
    t->id = FUN_0018eb40(BYREF_ARG(*ta), BYREF_ARG(*tb2), kind, 8, 0xC87864FF, size, 0.5f);
#endif
    return t;
}

static inline void addBolt(FxMgr *m, V3 *a, V3 *b, s32 life, s32 kind, f32 size, V3 *ta, V3 *tb, V3 *tb2)
{
    s32 i;

    for (i = 0; i < 60; i++) {
        if (!m->bolt[i]) {
            m->bolt[i] = newBolt(a, b, life, kind, size, ta, tb, tb2);
            m->nBolt++;
            break;
        }
    }
}

/* Cria um efeito em `pos` (lido depois do new, como a cópia do parâmetro por valor no C++); `p` é essa cópia. */
#define ADDFX_(m, fnc, src, sz, del, tmp, before, after, order) ({ \
    FxMgr *m_ = m; \
    void (*fn_)() = fnc; \
    f32 sz_ = sz; \
    s32 i_; \
    for (i_ = 0; i_ < 100; i_++) { \
        if (!m_->fx[i_]) { \
            Fx *t_ = FUN_0017c778(sizeof(Fx)); \
            before; \
            v3_zero(&t_->pos); \
            after; \
            t_->fn = fn_; \
            t_->delay = (f32)(del); \
            order; \
            t_->size = sz_; \
            t_->pos = tmp; \
            t_->f18 = 0; \
            m_->fx[i_] = t_; \
            if (fn_) \
                t_->f18 = 0; \
            m_->nFx++; \
            break; \
        } \
    } })
#define ADDFX(m, fnc, src, sz, del, tmp) ADDFX_(m, fnc, src, sz, del, tmp, tmp = src, (void)0, (void)0)
/* Com atraso variável, a cópia sai depois do construtor de `pos`; o asm vazio só põe o store de delay antes
 * do de size. */
#define ADDFX_DELAY(m, fnc, src, sz, del, tmp) ADDFX_(m, fnc, src, sz, del, tmp, (void)0, tmp = src, asm("" : "+m"(t_->delay)))

/* Região da pilha que os ramos dividem (no C++ os blocos reaproveitam os slots). Cada vetor ocupa 16 bytes. */
typedef struct V3S { V3 v; s32 pad; } V3S;
typedef union Frame {
    struct { V3S a, b, pos, ta, tb; } bolt;
    struct { V3S a, pad1, c, d, pad4, pad5, e; } fx1;
    struct { V3S a, b, d, e; } burst;
    struct { V3S a; V3 arr[4]; V3S dir, p, pad6, s; } ring;
    struct { V3S pad[4], b, pos, pad6, pad7, pad8, e; } arc;
    struct { V3S pad[4], a, b, c; } arcBolt;
    struct { V3S a, dir, p; } cone;
    struct { V3S a, p, e, d; } beam;
    struct { V3S a, d, pad2, e; } blast;
    struct { V3S a, pad1, e; } end;
} Frame;

/* Posição do osso `frame` da animação atual. */
#define BONE(pos, frame, out) ({ \
    void *m_ = VCALL(PFP, MODEL(self), 0x10); \
    void *k_ = VCALL(PFP, VCALL(PFP, VCALL(PFP, self, 0x120), 0x40), 0x58); \
    s32 yaw_; \
    pos = *POS(self); \
    yaw_ = VCALL(PFI, self, 0x18); \
    FUN_00180f88(m_, k_, BYREF_ARG(pos), yaw_, frame, out, 0, 0, VCALL(PFF, self, 0x78)); })

void FUN_002d45a0(Boss *self)
{
    Frame u;

    INIT(D_003FBBCC, D_003FBBC8, 120)
    INIT(D_003FBBD4, D_003FBBD0, 180)
    INIT(D_003FBBDC, D_003FBBD8, 300)
    INIT(D_003FBBE4, D_003FBBE0, 480)
    INIT(D_003FBBEC, D_003FBBE8, 540)
    INIT(D_003FBBF4, D_003FBBF0, 840)
    INIT(D_003FBBFC, D_003FBBF8, 960)
    INIT(D_003FBC04, D_003FBC00, 1020)
    INIT(D_003FBC0C, D_003FBC08, 1050)

    if (self->t == 1) {
        FUN_002caaf0(self, -1);
        FUN_002cae10(self, D_003E7348);
    }

    if (self->t > D_003FBBE0 && FUN_00188c60(self) % 100 < 5) {
        s32 k;
        s32 mod = 60;

        for (k = 0; k < 2; k++) {
            s32 f1 = (s32)FUN_00188c60(self) % mod;
            s32 f2 = (s32)FUN_00188c60(self) % mod;

            v3_zero(&u.bolt.a.v);
            v3_zero(&u.bolt.b.v);
            {
                BONE(u.bolt.pos.v, f1, &u.bolt.a.v);
                BONE(u.bolt.pos.v, f2, &u.bolt.b.v);
            }
            {
                s32 life = FUN_00188c60(self) % 30 + 20;
                addBolt(FUN_00296300(), &u.bolt.a.v, &u.bolt.b.v, life, 0x96, 20.0f, &u.bolt.ta.v, &u.bolt.tb.v, &u.bolt.tb.v);
            }
            if (FUN_00188c60(self) % 100 < 20) {
                FxMgr *m;

                u.fx1.c.v = u.bolt.a.v;
                m = FUN_00296300();
                u.fx1.d.v = u.fx1.c.v;
                ADDFX(m, FUN_00297f10, u.fx1.d.v, 25.0f, 0, u.fx1.e.v);
            }
        }
    }

    if (self->t > D_003FBBC8 && self->t < D_003FBBD8 && FUN_00188c60(self) % 100 < 8) {
        s32 i;
        f32 rad;

        u.burst.a.v = *POS(self);
        u.burst.a.v.z += self->height;
        if ((s32)(rnd() % 100) < 50)
            FUN_001a5a38(D_003F9AF0, D_003E7360, &u.burst.a.v, 1.0f);
        rad = 25.0f;
        for (i = 0; i < 50; i++) {
            s32 ang = rndRange(-0xFFFE, 0xFFFE);

            u.burst.b.v = u.burst.a.v;
            u.burst.b.v.x += FUN_00142c98(ang) * rad;
            u.burst.b.v.y += FUN_00142d50(ang) * rad;
            u.burst.b.v.z += FUN_00142d50(ang) * rad;
            v3_set(&u.burst.d.v, u.burst.b.v.x - u.burst.a.v.x, u.burst.b.v.y - u.burst.a.v.y, u.burst.b.v.z - u.burst.a.v.z);
            particle_add(D_006CBA48, &u.burst.b.v, &u.burst.d.v, 0.0f);
            u.burst.b.v = u.burst.a.v;
            u.burst.b.v.x -= FUN_00142c98(ang) * rad;
            u.burst.b.v.y -= FUN_00142d50(ang) * rad;
            u.burst.b.v.z += FUN_00142d50(ang) * rad;
            {
                v3_set(&u.burst.e.v, u.burst.b.v.x - u.burst.a.v.x, u.burst.b.v.y - u.burst.a.v.y, u.burst.b.v.z - u.burst.a.v.z);
                u.burst.d.v = u.burst.e.v;
            }
            particle_add(D_006CBA48, &u.burst.b.v, &u.burst.d.v, 0.0f);
        }
    }

    if (self->t == D_003FBBD0) {
        s32 i;

        for (i = 0; i < 2; i++) {
            if (D_006C2D60[i].f6C && !(actor_get_flags(D_006C2D60[i].f6C) & 0x800000)) {
                Hero *o = D_006C2D60[i].f6C;

                if (o->f784 == 0x11) {
                    Part *q = o->f770;
                    VE *e = (VE *)(q->vt + 0x28);

                    if (((PFI1)e->f)((char *)q + e->d, 0))
                        o->f78C = 0;
                }
            }
        }
        u.burst.a.v = *POS(self);
        u.burst.a.v.z += 10.0f;
#ifdef __mips__
        FUN_0010dbe0(D_003FABF8, u.burst.a.v, 0x50, 16.0f, 340.0f);
#else
        FUN_0010dbe0(D_003FABF8, BYREF_ARG(u.burst.a.v), 0x50, 16.0f, 340.0f);
#endif
    }

    if (self->t > D_003FBBD0 && self->t < D_003FBC08) {
        s32 i;
        s32 base;
        V3 *arr;
        f32 ratio;
        f32 step;
        f32 r;

        u.ring.a.v = *POS(self);
        arr = u.ring.arr;
        {
            V3 *q = arr;
            s32 k;

            for (k = 3; k != -1; k--) {
                v3_zero(q);
                q++;
            }
        }
        ratio = (f32)self->t / (f32)D_003FBBE0;
        if (ratio > 1.0f)
            ratio = 1.0f;
        step = ratio * 1.5f + 1.0f;
        r = ratio * 50.0f + 0.0f;
        u.ring.a.v.z += self->height;
        D_003F9AF8 += step;
        if (D_003F9AF8 > 65534.0f)
            D_003F9AF8 = 0.0f;
        base = D_003F9AF8;
        for (i = 0; i < 4; i++) {
            s32 ang = base * 500 + i * 0x3FFF;
            f32 sn = FUN_00142c98(ang);

            v3_set(&u.ring.dir.v, sn, FUN_00142d50(ang), 0.0f);
            *(u.ring.arr + i) = ({
                v3_mul(&u.ring.s.v, &u.ring.dir.v, r);
                v3_sum(&u.ring.p.v, &u.ring.a.v, &u.ring.s.v);
                u.ring.p.v;
            });
            particle_add(D_006CBA48, &arr[i], &D_004D5838, 0.0f);
        }
        if (FUN_00188c60(self) % 100 < 20) {
            s32 j;
            s32 i1 = FUN_00188c60(self) & 3;
            s32 i2 = FUN_00188c60(self) & 3;

            addBolt(FUN_00296300(), &u.ring.arr[i1], &u.ring.arr[i2], 5, 0x64, 15.0f, &u.arcBolt.a.v, &u.arcBolt.b.v, &u.arcBolt.b.v);
            for (j = 0; j < 3; j++) {
                particle_add(D_006CBA48, &arr[i1], &D_004D5838, 0.0f);
                particle_add(D_006CBA48, &arr[i2], &D_004D5838, 0.0f);
            }
        }
        if (self->t > D_003FBBE0 && FUN_00188c60(self) % 100 < 20) {
            s32 n;
            u16 last;

            if (D_003F736C & 1)
                VCALL1(PFVI, MODEL(self), 0x58, 0x646464);
            else
                VCALL1(PFVI, MODEL(self), 0x58, 0);
            last = FUN_00188c60(self) % 3;
            for (n = 0; n < last + 1; n++) {
                s32 idx = FUN_00188c60(self) & 3;
                u16 f;

                v3_zero(&u.arc.b.v);
                f = FUN_00188c60(self) % 60;
                {
                    BONE(u.arc.pos.v, f, &u.arc.b.v);
                }
                addBolt(FUN_00296300(), &u.ring.arr[idx], &u.arc.b.v, 5, 0x96, 15.0f, &u.arcBolt.b.v, &u.arcBolt.c.v, &u.arcBolt.c.v);
                if (FUN_00188c60(self) % 100 < 20) {
                    FxMgr *m = FUN_00296300();

                    u.arc.pos.v = u.arc.b.v;
                    ADDFX(m, FUN_00297f10, u.arc.pos.v, 25.0f, 0, u.arc.e.v);
                    FUN_001a5a38(D_003E7190, D_003E7370, &u.arc.b.v, 1.0f);
                }
            }
        }
    }

    if (self->t >= D_003FBBE8) {
        f32 r;
        f32 step;
        s32 j;

        if (self->t == D_003FBBE8) {
            self->sound = FUN_001a43f8(lump_get_entry(D_003F9AD8, D_003F9AC0, 1), self, 1.0f);
            FUN_001a36b8(self->sound);
        }
        self->radius -= 0.25f;
        if (self->radius < 0.0f)
            self->radius = 0.0f;
        u.cone.a.v = *POS(self);
        u.cone.a.v.z += self->height;
        r = self->radius;
        step = 0.19074069f;
        for (j = 0; j < 0x3FFF8; j += 1000) {
            f32 sn = FUN_00142c98(D_003F736C * 1500 + j);

            v3_set(&u.cone.dir.v, sn, FUN_00142d50(D_003F736C * 1500 + j), 0.0f);
            v3_scale(&u.cone.dir.v, r);
            if (r < 50.0f)
                r += step;
            v3_set(&u.cone.p.v, u.cone.a.v.x + u.cone.dir.v.x, u.cone.a.v.y + u.cone.dir.v.y, u.cone.a.v.z + u.cone.dir.v.z);
            u.cone.p.v.z -= self->drop * (1.0f - (f32)j / 262136.0f);
            particle_add(D_006CBAA0, &u.cone.p.v, &D_004D5838, 0.0f);
        }
    }

    if (self->t >= D_003FBBF0) {
        if (self->t == D_003FBBF0)
            FUN_001a5a88(D_003E7190, D_003E7130, self, 1.0f);
        if (self->drop < self->height) {
            self->drop += 1.0f;
        } else if (self->height > 5.0f) {
            self->height -= 1.75f;
            self->drop -= 1.75f;
        }
    }

    if (self->t >= D_003FBBF8 && self->t < D_003FBC00) {
        s32 i;

        if (self->t == D_003FBBF8)
            FUN_001a5a88(D_003E7190, D_003E7148, self, 1.0f);
        FUN_0015ead0(1, 4.0f);
        if (self->t == D_003FBBF8) {
            for (i = 0; i < 8; i++) {
                s32 ang = i * 0x1FFF;

                *(self->ring + i) = ({
                    f32 sn = FUN_00142c98(ang);

                    v3_set(&u.beam.a.v, sn, FUN_00142d50(ang), 0.0f);
                    u.beam.a.v;
                });
                v3_scale(self->ring + i, 500.0f);
                v3_add(self->ring + i, POS(self));
                self->ring[i].z = 10.0f;
            }
        } else {
            f32 k = ((f32)self->t - (f32)D_003FBBF8) / (f32)(D_003FBC00 - D_003FBBF8);

            for (i = 0; i < 8; i++) {
                V3 *d;

                u.beam.a.v = *POS(self);
                u.beam.a.v.z += 10.0f;
                v3_sub(&u.beam.d.v, &u.beam.a.v, &self->ring[i]);
                v3_mul(&u.beam.e.v, &u.beam.d.v, k);
                v3_sum(&u.beam.p.v, &self->ring[i], &u.beam.e.v);
                d = &u.beam.d.v;
                FUN_00188d68(d, self);
                v3_set(&u.beam.e.v, u.beam.d.v.x * 3.0f, u.beam.d.v.y * 3.0f, u.beam.d.v.z * 3.0f);
                v3_add(&u.beam.p.v, &u.beam.e.v);
                particle_add(D_006CBB50, &u.beam.p.v, &D_004D5838, 0.0f);
                if (FUN_00188c60(self) % 100 < 20)
                    addBolt(FUN_00296300(), &u.beam.p.v, &u.beam.p.v, 5, 0x64, 40.0f, &u.beam.e.v, &u.beam.d.v, d);
            }
        }
    }

    if (self->t == D_003FBC00) {
        s32 i;

        FUN_001a4038(self->sound);
        self->sound = -1;
        VCALL1(PFVI, MODEL(self), 0x58, 0xFFFFFF);
        for (i = 0; i < 12; i++) {
            s32 delay;
            FxMgr *m;

            u.blast.a.v = *POS(self);
            u.blast.a.v.x += rndf() * 80.0f + -40.0f;
            u.blast.a.v.y += rndf() * 80.0f + -40.0f;
            u.blast.a.v.z += rndf() * 165.0f + -15.0f;
            delay = (FUN_00188c60(self) & 7) * i;
            m = FUN_00296300();
            u.blast.d.v = u.blast.a.v;
            ADDFX_DELAY(m, FUN_002d4348, u.blast.d.v, 10.0f, delay, u.blast.e.v);
        }
    }

    if (self->t >= D_003FBC00 && self->t < D_003FBC08) {
        FUN_0015ead0(1, 10.0f);
        if ((s32)(rnd() % 100) < 10 || self->t == D_003FBC00)
        {
            char *a = D_003F9B00;
            s32 n = rnd() % 100;
            char *name = D_003F9B04;
            s32 less;

            less = n < 50;
            if (less)
                name = a;
            FUN_001a43f8(lump_get_entry(D_003F9AF0, name, 1), self, 1.0f);
        }
    }

    if (self->t == D_003FBC08) {
        void *o;
        f32 sp;
        s32 i;

        self->f554 = 1;
        self->anim = D_003E71B0;
        FUN_00258300(self);
        sp = VCALL(PFF, VCALL(PFP, self, 0x148), 0x48) * 0.6f;
        VCALL1(PFVF, VCALL(PFP, self, 0x148), 0x50, sp);
        VCALL1(PFVP, MODEL(self), 0x18, lump_get_entry(D_003E71B0, D_003E73A8, 1));
        VCALL1(PFVP, MODEL(self), 0x28, lump_get_entry(D_003E71B0, D_003E73B8, 1));
        FUN_002cae10(self, D_003E71D0);
        VCALL1(PFVI, MODEL(self), 0x58, 0x80808080);
        VCALL1(PFVF, self, 0x80, 1.4f);
        FUN_00188fd0(self, self->flags & 0xFFFFFF7FFFFFFFFF);
        {
            FxMgr *m = FUN_00296300();

            u.end.a.v = *POS(self);
            ADDFX(m, FUN_002d4348, u.end.a.v, 10.0f, 0, u.end.e.v);
        }
        self->f5D4 = 12;
        self->f5D8 = 0x17;
        self->f5DC = 0x62;
        self->f5E0 = 0x69;
        self->f5E4 = 0x37;
#ifdef __mips__
        o = FUN_001846f0(D_003E73C8, ({ u.end.a.v = *POS(self); u.end.a.v; }), VCALL(PFI, self, 0x18), 0);
#else
        o = FUN_001846f0(D_003E73C8, BYREF_ARG(({ u.end.a.v = *POS(self); u.end.a.v; })), VCALL(PFI, self, 0x18), 0);
#endif
        VCALL1(PFVF, o, 0x80, 1.4f);
        FUN_00188fd0(o, 0x1200);
        handle_set(&D_003FBB98, self);
        self->f558 = 0;
        for (i = 0; i < 2; i++) {
            if (FUN_001ccca8(i)) {
                VCALL(PFV, D_006C2D60[i].f70, 0x38);
                VCALL1(PFVP, D_006C2D60[i].f70, 0x60, self);
            }
        }
        FUN_00188fd0(self, actor_get_flags(self) | 0xC000000000);
        self->prevState = self->state;
        self->state = 11;
        self->t = 0;
    }
}
