#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* Chefe (só os campos usados aqui). */
typedef struct Boss {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p6[0x4F6];
    void *shot[2];          /* 0x4FC: handles dos dois projéteis */
    s32 state;              /* 0x504 */
    s32 prevState;          /* 0x508 */
    char p50C[8];
    s32 t;                  /* 0x514 */
    char p518[0x3C];
    s32 f554;               /* 0x554 */
    char p558[0x7C];
    s32 f5D4;
    s32 f5D8;
    s32 f5DC;
    s32 f5E0;
    s32 f5E4;
    s32 nShots;             /* 0x5E8 */
} Boss;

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
    void *obj;              /* 0x18 */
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
typedef s32 (*PFIPI)(void *, void *, s32);
typedef void (*PFVPP)(void *, void *, void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })

#define VCALL2(T, o, off, x, y) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x, y); })

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define MODEL(o) VCALL(PFP, o, 0x138)

extern s32 D_003F736C;
extern char D_003E7310[], D_003E7328[];
extern char D_006CB8E8[], D_006CB940[];

extern void FUN_002cae10(Boss *, char *);
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
extern FxMgr *FUN_00296300(void);
extern void *FUN_0017c778(s32);
extern void handle_set(void *, void *);
extern void *handle_target(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
#ifdef __mips__
extern s32 FUN_0018eb40(V3, V3, f32, s32, s32, u32, f32);
#else
extern s32 FUN_0018eb40(BYREF(V3), BYREF(V3), s32, s32, u32, f32, f32);
#endif
extern void particle_add(void *, V3 *, V3 *, f32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, u64);
extern f32 FUN_00188c88(void *);
extern void FUN_00188d68(V3 *, void *);
extern void *FUN_001846f0(char *, BYREF(V3), s16, s32);
extern s32 lib_fixunssfsi(f32);
extern void FUN_002d1ca8();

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

static inline void v3_sub(V3 *v, V3 *o)
{
    v->x -= o->x;
    v->y -= o->y;
    v->z -= o->z;
}

static inline void v3_mul(V3 *o, V3 *a, f32 s)
{
    v3_set(o, a->x * s, a->y * s, a->z * s);
}

/* Normaliza com 1/sqrt(x) aproximado, pelos bits do float. */
static inline void v3_norm(V3 *out, V3 *v)
{
    f32 sum = v->x * v->x + v->y * v->y + v->z * v->z;
    u32 bits = *(u32 *)&sum;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);
    f32 s = *(f32 *)&k;

    v3_scale(v, s);
    *out = *v;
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
    asm(""); /* só registradores: estes dois asm vazios alongam a vida de `m` no global-alloc (s4, não s2) */
    asm("");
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

/* Cria um efeito ligado a `target`, com atraso `del`. */
static inline void addFx(FxMgr *m, void (*fn)(), V3 *src, f32 size, s32 del, void *target, V3 *tmp)
{
    s32 i;

    for (i = 0; i < 100; i++) {
        if (!m->fx[i]) {
            Fx *t = FUN_0017c778(sizeof(Fx));

            v3_zero(&t->pos);
            *tmp = *src;
            t->fn = fn;
            t->delay = (f32)del;
            asm("" : "+m"(t->delay)); /* só ordem: põe o store de delay antes do de size */
            t->size = size;
            t->pos = *tmp;
            t->obj = 0;
            m->fx[i] = t;
            if (fn)
                t->obj = target;
            m->nFx++;
            break;
        }
    }
}

/* Região da pilha que os ramos dividem (no C++ os blocos reaproveitam os slots). Cada vetor ocupa 16 bytes. */
typedef struct V3S { V3 v; s32 pad; } V3S;
typedef union Frame {
    struct { V3S a, b, d, r, s, w, ta, tb; } two;
    struct { V3S a, ta, tb; } one;
    struct { V3S d, g, p, pad3, tmp; } fly;
} Frame;

/* Posição do osso `bone` da animação atual. */
#define BONE(pos, bone, out) ({ \
    void *m_ = VCALL(PFP, MODEL(self), 0x10); \
    void *k_; \
    s32 yaw_; \
    pos = *POS(self); \
    yaw_ = VCALL(PFI, self, 0x18); \
    k_ = VCALL(PFP, VCALL(PFP, VCALL(PFP, self, 0x120), 0x40), 0x58); \
    FUN_0017e2c0(m_, BYREF_ARG(pos), yaw_, k_, bone, out, 0, VCALL(PFF, self, 0x78)); })

/* Cria o projétil `n` na mão do chefe. */
#define SHOOT(n, pos) { \
    void **h = &self->shot[n]; \
    FUN_0025a200(h, FUN_001846f0(D_003E7328, BYREF_ARG(pos), VCALL(PFI, self, 0x18) + 0x4000, 0)); \
    VCALL1(PFVF, VCALL(PFP, FUN_0025a298(h), 0x148), 0x40, 25.0f); \
    VCALL1(PFVF, VCALL(PFP, FUN_0025a298(h), 0x148), 0x50, VCALL(PFF, VCALL(PFP, FUN_0025a298(h), 0x148), 0x48)); \
    VCALL1(PFVF, FUN_0025a298(h), 0x30, 10.0f); \
    FUN_00188fd0(FUN_0025a298(h), FUN_00188fc8(FUN_0025a298(h)) | 0x800); \
    VCALL2(PFIPI, VCALL(PFP, VCALL(PFP, FUN_0025a298(h), 0x120), 0x38), 0x30, FUN_0025a298(h), 0x40); \
    self->nShots++; }

/* Mantém o projétil `n` no osso e solta um raio a cada 5 quadros. */
#define HOLD(n, bone) { \
    v3_zero(&u.one.a.v); \
    BONE(u.one.ta.v, bone, &u.one.a.v); \
    u.one.a.v.z -= 6.0f; \
    VCALL1(PFVP, FUN_0025a298(&self->shot[n]), 0x10, &u.one.a.v); \
    if (D_003F736C % 5 == 0) \
        addBolt(FUN_00296300(), &u.one.a.v, &u.one.a.v, 5, 0x4B, 15.0f, &u.one.ta.v, &u.one.tb.v, &u.one.tb.v); }

/* Lança o projétil `n` para a frente, com um rastro de 60 efeitos. */
#define THROW(n) { \
    void **h; \
    f32 sn = FUN_00142c98(self->yaw); \
    f32 k; \
    s32 i; \
    v3_set(&u.fly.d.v, sn, FUN_00142d50(self->yaw), 0.0f); \
    v3_norm(&u.fly.g.v, &u.fly.d.v); \
    u.fly.d.v.z += 0.6f; \
    k = FUN_00188c88(self) * 50.0f + 250.0f; \
    v3_scale(&u.fly.d.v, k); \
    h = &self->shot[n]; \
    VCALL2(PFVPP, VCALL(PFP, FUN_0025a298(h), 0x118), 0x30, FUN_0025a298(h), &u.fly.d.v); \
    v3_set(&u.fly.g.v, 0.0f, 0.0f, 5.0f); \
    for (i = 0; i < 60; i++) { \
        FxMgr *m = FUN_00296300(); \
        u.fly.p.v = u.fly.g.v; \
        addFx(m, FUN_002d1ca8, &u.fly.p.v, 1.0f, i, FUN_0025a298(h), &u.fly.tmp.v); \
    } }

void FUN_002d1d18(Boss *self, s32 t, s32 end)
{
    Frame u;

    if (t == 1)
        FUN_002cae10(self, D_003E7310);

    if (t == self->f5D4) {
        s32 ang;
        f32 cs;
        s32 i;

        v3_zero(&u.two.a.v);
        v3_zero(&u.two.b.v);
        BONE(u.two.d.v, 1, &u.two.a.v);
        BONE(u.two.d.v, 0, &u.two.b.v);
        ang = VCALL(PFI, self, 0x18);
        cs = FUN_00142d50(ang);
        v3_set(&u.two.d.v, cs, -FUN_00142c98(ang), 0.0f);
        v3_norm(&u.two.r.v, &u.two.d.v);
        v3_scale(&u.two.d.v, 4.0f);
        v3_sub(&u.two.a.v, &u.two.d.v);
        v3_add(&u.two.b.v, &u.two.d.v);
        for (i = 0; i < 50; i++) {
            FUN_00188d68(&u.two.s.v, self);
            v3_mul(&u.two.r.v, &u.two.s.v, 13.0f);
            FUN_00188d68(&u.two.w.v, self);
            v3_mul(&u.two.s.v, &u.two.w.v, 13.0f);
            if (!self->f554) {
                particle_add(D_006CB8E8, &u.two.a.v, &u.two.r.v, 0.0f);
                particle_add(D_006CB940, &u.two.a.v, &u.two.s.v, 0.0f);
            }
            particle_add(D_006CB8E8, &u.two.b.v, &u.two.r.v, 0.0f);
            particle_add(D_006CB940, &u.two.b.v, &u.two.s.v, 0.0f);
        }
    } else if (t == self->f5D8) {
        v3_zero(&u.two.a.v);
        v3_zero(&u.two.b.v);
        BONE(u.two.d.v, 1, &u.two.a.v);
        BONE(u.two.d.v, 0, &u.two.b.v);
        u.two.a.v.z -= 6.0f;
        u.two.b.v.z -= 6.0f;
        if (!self->f554)
            SHOOT(0, u.two.a.v)
        SHOOT(1, u.two.b.v)
    } else if (t == self->f5E4 && !self->f554) {
        f32 sn;

        v3_zero(&u.two.a.v);
        v3_zero(&u.two.b.v);
        BONE(u.two.d.v, 1, &u.two.a.v);
        BONE(u.two.d.v, 0, &u.two.b.v);
        sn = FUN_00142c98(self->yaw);
        v3_set(&u.two.d.v, sn, FUN_00142d50(self->yaw), 0.0f);
        v3_norm(&u.two.r.v, &u.two.d.v);
        v3_scale(&u.two.d.v, 10.0f);
        v3_add(&u.two.a.v, &u.two.d.v);
        v3_add(&u.two.b.v, &u.two.d.v);
        addBolt(FUN_00296300(), &u.two.a.v, &u.two.b.v, 10, 0x96, 20.0f, &u.two.ta.v, &u.two.tb.v, &u.two.tb.v);
        addBolt(FUN_00296300(), &u.two.a.v, &u.two.b.v, 25, 0x96, 15.0f, &u.two.r.v, &u.two.s.v, &u.two.s.v);
    }

    if (t > self->f5D8 && t < self->f5DC && !self->f554)
        HOLD(0, 1)
    if (t > self->f5D8 && t < self->f5E0)
        HOLD(1, 0)

    if (t == self->f5DC) {
        if (!self->f554)
            THROW(0)
    } else if (t == self->f5E0) {
        THROW(1)
        if (end) {
            self->prevState = self->state;
            self->state = 1;
            self->t = 0;
        }
    }
}
