/* FUN_002152a8 (SpellLassoYank): posiciona os rastros da corda no ator (mao, ponta e alvo) conforme o estado.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Mat { V3 x, y, z, p; } Mat;
typedef struct Part { V3 pos; V3 vel; } Part;
/* corda (curva de particulas) */
typedef struct Rope {
    s32 n;                  /* 0x00 */
    char p04[4];
    f32 len;                /* 0x08 */
    char p0C[8];
    struct Part *parts;     /* 0x14 */
    V3 end;                 /* 0x18 */
    char p24[0x38];
    f32 tail;               /* 0x5C */
    char p60[0x20];
} Rope;
typedef struct Ref { char p00[0xC]; struct Actor *obj; } Ref;
typedef struct Handle { Ref *p; } Handle;
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x10C];       /* 0x0A8 */
    Ref *lock;              /* 0x1B4 */
    char p1B8[0xA8];
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0xC0];
    struct Rope *f4A0;      /* 0x4A0 */
    char p4A4[0x30];
    s32 f4D4;               /* 0x4D4 */
    char p4D8[0x220];
    char f6F8[4];           /* 0x6F8 */
} Actor;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct SpellLassoYank {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 t;                  /* 0x34 */
    s32 tMax;               /* 0x38 */
    V3 tip;                 /* 0x3C */
    char p48[4];
    Rope *held;             /* 0x4C */
    Rope a;                 /* 0x050 */
    Rope b;                 /* 0x0D0 */
    Rope c;                 /* 0x150 */
    Handle target;          /* 0x1D0 */
} SpellLassoYank;
typedef SpellLassoYank Self;
typedef struct CheatLevel { s32 n; } CheatLevel;
extern s32 lib_fixunssfsi(f32);
extern CheatLevel D_003F7F60;
extern void FUN_00197358(Rope *, Mat *, f32);
extern void FUN_00199b30(Rope *, s32, s32, f32);
extern Actor *handle_target(Handle *);
#ifdef __mips__
extern void FUN_0017e048(void *, V3, s32, void *, s32, Mat *, f32);
#else
extern void FUN_0017e048(void *, BYREF(V3), s32, void *, f32, s32, Mat *);
#endif
extern void *lib_memset(void *, s32, u32);
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
static inline V3 *o_pos(Actor *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
static inline void *m_10(Actor *o) { VE *e = VENT(o, 0x10); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 o_yaw(Actor *o) { VE *e = VENT(o, 0x18); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline f32 o_height(Actor *o) { VE *e = VENT(o, 0x38); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline f32 o_scale(Actor *o) { VE *e = VENT(o, 0x78); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline Actor *o_138(Actor *o) { VE *e = VENT(o, 0x138); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_cross(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}
/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

extern s32 D_003F786C;
extern s32 D_003FB1C4;

static inline void mat_pos(V3 *out, Mat *m) { v3_set(out, m->p.x, m->p.y, m->p.z); }
static inline void mat_zero(Mat *m) { lib_memset(m, 0, sizeof(Mat)); }
#define step(e, m) FUN_00197358(e, m, 1.0f / 60.0f)
/* compara por referencia: o 3 fica num registrador e o estado e relido depois */
static inline s32 differs(s32 *a, s32 k) { s32 *p = &k; return *a != *p; }
static inline void draw(Rope *e) { FUN_00199b30(e, D_003FB1C4, 1, -1.0f); }

typedef union V3S { V3 v; s32 pad[4]; } V3S;

void SpellLassoYank_v5(Self *self)
{
    Mat hand;
    Mat tip;
    Mat root;
    V3 tipPos;
    V3 rootPos;
    V3 p;
    union { V3S v[2]; Part part; } u; /* a particula copiada divide o espaco com dois vetores */
    V3 te;
    V3 tf;
    V3 fwd;
    V3 t110;
    V3 t120;
    Mat m;
    s32 showTip, showBeam, showEnd, showHand;

    showBeam = 0;
    showEnd = 0;
    mat_zero(&hand);
    mat_zero(&tip);
    mat_zero(&root);
    {
        void *k = m_10(o_138(self->o));

        tipPos = *o_pos(self->o);
#ifdef __mips__
        FUN_0017e048(k, tipPos, o_yaw(self->o), self->o->pool, 17, &hand, 1.0f);
#else
        FUN_0017e048(k, BYREF_ARG(tipPos), o_yaw(self->o), self->o->pool, 1.0f, 17, &hand);
#endif
    }
    {
        void *k = m_10(o_138(self->o));

        tipPos = *o_pos(self->o);
#ifdef __mips__
        FUN_0017e048(k, tipPos, o_yaw(self->o), self->o->pool, 1, &tip, 1.0f);
#else
        FUN_0017e048(k, BYREF_ARG(tipPos), o_yaw(self->o), self->o->pool, 1.0f, 1, &tip);
#endif
    }
    {
        void *k = m_10(o_138(self->o));

        tipPos = *o_pos(self->o);
#ifdef __mips__
        FUN_0017e048(k, tipPos, o_yaw(self->o), self->o->pool, 0, &root, 1.0f);
#else
        FUN_0017e048(k, BYREF_ARG(tipPos), o_yaw(self->o), self->o->pool, 1.0f, 0, &root);
#endif
    }
    mat_pos(&tipPos, &tip);
    mat_pos(&rootPos, &root);
    showHand = 0;
    if (self->state == 0) {
        showBeam = 0;
        if (self->t >= (s32)(self->tMax / 3.0f))
            showBeam = 1;
        showTip = 0;
        if (self->t >= (s32)(self->tMax / 5.5f))
            showTip = 1;
        showHand = 1;
    } else {
        s32 on = 0;

        showTip = self->state == 1;
        if (differs(&self->state, 3) || (self->state == 3 && self->target.p))
            on = 1;
        if (on) {
            showBeam = 1;
            showHand = 1;
            showEnd = 1;
        }
    }
    if (showHand) {
        if (!D_003F786C) {
            if (self->state == 0 && self->t < (s32)(self->tMax / 5.5f))
                step(self->held, &hand);
            else
                step(self->held, &root);
        }
        draw(self->held);
    }
    if (showBeam) {
        if (self->state >= 1 && self->state <= 3) {
            Handle *h = &self->target;

            if (self->target.p) {
                f32 tall = o_height(handle_target(h));
                V3 *q;

                tall = tall * 0.5f * o_scale(handle_target(h));
                q = o_pos(handle_target(h));
                v3_set(&u.v[0].v, 0.0f, 0.0f, tall);
                v3_add3(&p, q, &u.v[0].v);
                v3_sub3(&u.v[1].v, &rootPos, &p);
                v3_norm(&u.v[0].v, &u.v[1].v);
                tf = u.v[0].v;
                v3_mul(&te, &tf, self->c.tail);
                v3_add3(&u.v[1].v, &p, &te);
                self->a.end = u.v[1].v;
            }
        }
        if (!D_003F786C) {
            if (self->state == 2)
                step(&self->a, &root);
            else
                step(&self->a, &tip);
        }
        draw(&self->a);
    }
    if (showTip) {
        Rope *e = &self->b;

        e->end = rootPos;
        if (!D_003F786C)
            step(e, &tip);
        draw(e);
    }
    if (showEnd) {
        s32 i = self->a.n - 1;

        u.part = self->a.parts[i];
        p = u.part.pos;
        v3_set(&u.v[0].v, 0.0f, 0.0f, 0.0f);
        v3_set(&u.v[1].v, 0.0f, 0.0f, 0.0f);
        v3_set(&fwd, 0.0f, 0.0f, 0.0f);
        v3_sub3(&t120, &tipPos, &p);
        v3_norm(&t110, &t120);
        fwd = t110;
        v3_set(&t110, 0.0f, 0.0f, -1.0f);
        u.v[0].v = t110;
        v3_cross(&t110, &fwd, &u.v[0].v);
        u.v[1].v = t110;
        v3_norm(&t110, &u.v[1].v);
        v3_cross(&t110, &u.v[1].v, &fwd);
        u.v[0].v = t110;
        v3_norm(&t110, &u.v[0].v);
        mat_zero(&m);
        v3_set(&m.y, -u.v[0].v.x, -u.v[0].v.y, -u.v[0].v.z);
        v3_set(&m.z, -u.v[1].v.x, -u.v[1].v.y, -u.v[1].v.z);
        v3_set(&m.x, fwd.x, fwd.y, fwd.z);
        v3_set(&m.p, p.x, p.y, p.z);
        if (!D_003F786C)
            step(&self->c, &m);
        draw(&self->c);
    }
}
