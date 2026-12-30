/* FUN_00200b60: atualização por quadro do raio contínuo (arma de feixe): liga os sons, acha o alvo na linha,
 * cresce ou encolhe o raio, aplica o dano e solta as partículas. Nomes são hipóteses. */
#include "../include/function_names.h"
asm(".extern D_003F8AE4, 4");
asm(".extern D_003F8AEC, 4");
asm(".extern D_003F8AF0, 4");
asm(".extern D_003F8AF4, 4");
asm(".extern D_003F8AF8, 4");
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Ray2 { V2 o; V2 d; } Ray2;
typedef struct Circle { V2 c; f32 r; } Circle;
typedef struct Box2 { V2 c; V2 half; V2 ax; V2 ay; f32 h; } Box2;

typedef struct Res { char p0[0x14]; f32 f14; } Res;

typedef struct Owner {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p6[0xA2];
    char pool[4];           /* 0x0A8 */
    s8 fAC;                 /* 0x0AC */
    char pAD;
    u16 fAE;                /* 0x0AE */
    char pB0[0x1B0];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x318];
    char f6F8[4];           /* 0x6F8 */
} Owner;

typedef struct Target {
    char *vt;
    char p4[0x14];
    V2 half;                /* 0x18 */
} Target;

typedef struct Sys { s32 on; s32 id; } Sys;

typedef struct Beam {
    char p0[8];
    s32 level;              /* 0x008 */
    char pC[4];
    Owner *o;               /* 0x010 */
    char p14[0x14];
    s32 f28;                /* 0x028 */
    char p2C[4];
    s32 t0;                 /* 0x030 */
    void *tgt;              /* 0x034 */
    Sys sys;                /* 0x038 */
    f32 xf[12];             /* 0x040 */
    s32 snd;                /* 0x070 */
    s32 started;            /* 0x074 */
    s32 nHit;               /* 0x078 */
    s32 nFree;              /* 0x07C */
    s32 nGrow;              /* 0x080 */
    V3 a;                   /* 0x084 */
    V3 b;                   /* 0x090 */
    f32 z;                  /* 0x09C */
    f32 len;                /* 0x0A0 */
    f32 z1;                 /* 0x0A4 */
    f32 z0;                 /* 0x0A8 */
    char pAC[4];
    f32 maxLen;             /* 0x0B0 */
    char node[10];          /* 0x0B4 */
    s16 cBE, cC0, cC2;      /* 0x0BE */
    char pC4[0x20];
    V3 tip;                 /* 0x0E4 */
    V3 dir;                 /* 0x0F0 */
    V3 ray;                 /* 0x0FC */
    s32 didHit;             /* 0x108 */
    s32 count;              /* 0x10C */
} Beam;

typedef void *(*PFP)(void *);
typedef void *(*PFPP)(void *, void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
/* Chamadas virtuais (vtable do g++ 2.95: s16 d, s16 i, funcao) */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((PFF)e->f)((char *)o + e->d); }
static inline f32 o_tall(void *o) { VE *e = VENT(o, 0x38); return ((PFF)e->f)((char *)o + e->d); }
static inline void *o_150(void *o) { VE *e = VENT(o, 0x150); return ((PFP)e->f)((char *)o + e->d); }
static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }
static inline void *m_10(void *o) { VE *e = VENT(o, 0x10); return ((PFP)e->f)((char *)o + e->d); }
#define POS(o) o_pos(o)
#define YAW(o) o_yaw(o)
#define RAD(o) o_rad(o)
#define TALL(o) o_tall(o)
#define B36 (((s64)0x8000) << 21)

extern s32 D_003F736C;
extern u32 D_003F7278;
typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003FAA5C;
extern char *D_003F8AE4, *D_003F8AEC, *D_003F8AF0, *D_003F8AF4, *D_003F8AF8;
extern char D_006C4C28[], D_006C4CD8[], D_006C4D30[], D_006C4D88[], D_006C4DE0[];
extern char D_003DB588[], D_003DB5A0[];

#ifdef __mips__
extern void FUN_001f4d80(void *, f32, s32, f32, s32, f32, s64, s32);
#else
extern void FUN_001f4d80(void *, s32, s32, TargetMask, s32, f32, f32, f32);
#endif
extern Res *lump_get_entry(char *, char *, s32);
extern void FUN_00106a88(f32, void *, Res *, s32);
extern void FUN_00137280(void *, s32, s32, f32);
extern s32 FUN_001a43f8(Res *, void *, f32);
extern void FUN_001a36b8(s32);
#ifdef __mips__
extern void FUN_0017e2c0(void *, V3, s32, void *, s32, V3 *, V3 *, f32);
#else
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
#endif
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_00173298(void *);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00182890(V3, V3, Target **, s32);
#else
extern void FUN_00182890(BYREF(V3), BYREF(V3), Target **, s32);
#endif
extern s32 lib_fixunssfsi(f32);
extern void FUN_002028f8(Beam *, void *);
extern s64 actor_get_flags(void *);
extern s32 FUN_001457f8(Ray2 *, Box2 *, f32 *, s32, s32);
extern s32 FUN_00145630(Ray2 *, Circle *, f32 *);
extern s32 FUN_00144548(Circle *, Box2 *, f32);
extern s32 FUN_00144a68(Circle *, Circle *, s32);
extern void *handle_target(void *);
#ifdef __mips__
extern s32 FUN_00188228(f32, V3 *, V3 *, s32, s32, s32);
#else
extern s32 FUN_00188228(V3 *, V3 *, s32, s32, s32, f32);
#endif
extern float sqrtf(float);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_00143180(f32 *, V3 *, V3 *, f32);
extern s32 FUN_0018af88(s32);
extern s32 FUN_0018ac88(void);
extern void FUN_0018ad50(s32);
extern void FUN_0018adc8(s32, f32 *);
extern void FUN_0018ad88(s32);
extern u8 FUN_001d2628(void *);
#ifdef __mips__
extern void face_sprite_add(V3, f32, f32, s32, s32, s32, s32, s32, s16, s32);
#else
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);
#endif
extern void FUN_0018b530(char *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void spell_heat_vision_burn(Beam *);
extern s32 FUN_0019f710(Beam *, s32);
extern void *EffectFootShuffle_type(void);
extern void FUN_00137490(void *);
extern s32 FUN_001f4ba0(void *, char *, char *, s32, s32, s32, f32);

static inline void v2_set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }
static inline void v2_ref(V2 *v, f32 *x, f32 *y) { f32 a = *x; f32 b = *y; v->x = a; v->y = b; }
static inline void *h_get(void **h) { return handle_target(h); }
static inline s32 h_ok(void **h) { return *h != 0; }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_copy(V3 *d, V3 *s) { *d = *s; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_add(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void v3_sub(V3 *v, V3 *o) { v->x -= o->x; v->y -= o->y; v->z -= o->z; }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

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

static inline void v3_norm2(V3 *out, V3 *v, V3 *q)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(q, s);
    *out = *q;
}

static inline void v2_norm(V2 *out, V2 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y);

    v->x *= s;
    v->y *= s;
    *out = *v;
}

#define CLAMP01(x) if (1.0f < x) x = 1.0f; else if (x < 0.0f) x = 0.0f

static inline s32 irand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void) { return irand() * (1.0f / 65536.0f); }

static inline void randVec(V3 *v)
{
    v->x = 2.0f * frand() - 1.0f;
    v->y = 2.0f * frand() - 1.0f;
    v->z = 2.0f * frand() - 1.0f;
}

static inline void box_init(Box2 *b, V2 *c, V2 *h, f32 r, s32 ang, V2 *t)
{
    f32 sn, cs;

    b->c = *c;
    b->half = *h;
    b->h = r;
    sn = FUN_00142c98(ang);
    cs = FUN_00142d50(ang);
    v2_set(t, -cs, sn);
    b->ax = *t;
    v2_set(t, sn, cs);
    b->ay = *t;
}

static inline void c_init(Circle *q, V2 *c, f32 r) { q->c = *c; q->r = r; }

/* Eixos da caixa orientada a partir do ângulo. */
static inline void box_axes(Box2 *b, V2 *t, V2 *t2, s32 ang)
{
    f32 sn = FUN_00142c98(ang);
    f32 cs = FUN_00142d50(ang);

    v2_set(t, -cs, sn);
    b->ax = *t;
    v2_set(t, sn, cs);
    b->ay = *t;
}

static inline void FUN_00163408_(void *t, f32 k, void *o, u32 flags, s32 a, f32 *b, s32 *c, V3 *d)
{
    FUN_00163408(k, k, t, o, flags, a, b, c, d);
}

static inline void xf_set(f32 *xf, V3 *a, V3 *b, V3 *t, V3 *t2)
{
    *t = *a;
    *t2 = *b;
    FUN_00143180(xf, t, t2, 1.0f);
}

/* Nível da arma: o global de teste vale só de 1 a 5. */
static inline s32 level(Beam *self)
{
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

typedef union V3S { V3 v; V2 t; Circle c; s32 pad[4]; } V3S;
typedef union Frame {
    V3S v[12];
    struct { char p[0x30]; Box2 box; char p2[0x2C]; Box2 box2; } b;
} Frame;
#define T(off) u.v[((off) - 0x190) / 16].v
#define T2(off) u.v[((off) - 0x190) / 16].t
#define TC(off) u.v[((off) - 0x190) / 16].c

#ifdef __mips__
void SpellHeatVision_v4(Beam *self, V3 pos)
#else
void SpellHeatVision_v4(Beam *self, BYREF_PARAM(V3, pos))
#endif
#ifdef __mips__
{
#else
{ BYREF_LOCAL(V3, pos)
#endif
    V3 a;
    V3 b;
    union { V3 v; V2 t; } c;
    Target *list[64];
    V2 p1;
    Ray2 ray;
    Frame u;
    void **h;
    V3 *d;
    s64 mask;
    f32 dist;
    f32 best, hitD, t, len, grow;
    V3 *p = &pos;

    if (!self->started) {
        if (!(self->o->fAE & 0x80))
#ifdef __mips__
            FUN_001f4d80(self->o, 0.0f, 0, 400.0f, 1, 0.0f, B36, 0);
#else
            FUN_001f4d80(self->o, 0, 1, B36, 0, 0.0f, 400.0f, 0.0f);
#endif
        if (!self->started) {
            if (self->o->fAE & 0x80) {
                Res *r;

                self->t0 = D_003F736C;
                if (self->o->f3DC)
                    r = lump_get_entry(self->o->names[0], D_003F8AEC, 1);
                else
                    r = lump_get_entry(self->o->names[0], D_003F8AE4, 1);
                r->f14 = 0.5f;
                FUN_00106a88(0.02f, self->o->pool, r, 0x803);
                if (!self->o->f3DC) {
                    r = lump_get_entry(self->o->names[0], D_003F8AF0, 1);
                    FUN_00106a88(0.02f, self->o->pool, r, 0x3801);
                    FUN_00137280(self->o, self->o->fAC - 2, 0, 0.05f);
                }
                self->snd = FUN_001a43f8(lump_get_entry(self->o->names[0], D_003F8AF8, 1), self->o, 1.0f);
                FUN_001a36b8(self->snd);
                FUN_001a43f8(lump_get_entry(self->o->names[0], D_003F8AF4, 1), self->o, 5.0f);
                self->started = 1;
            }
        }
    }
    if (!self->started)
        return;

    {
        void *m = m_10(o_138(self->o));

        a = *POS(self->o);
#ifdef __mips__
        FUN_0017e2c0(m, a, YAW(self->o), self->o->pool, 9, &self->a, 0, 1.0f);
#else
        FUN_0017e2c0(m, BYREF_ARG(a), YAW(self->o), self->o->pool, 9, &self->a, 0, 1.0f);
#endif
    }
    YAW(self->o);
    {
        Owner *o = self->o;
        f32 sn = FUN_00142c98(o->yaw);

        v3_set(&a, sn, FUN_00142d50(o->yaw), 0.0f);
    }
    self->dir = a;
    *p = self->a;
    v3_add3(&a, &self->a, &self->dir);
    self->tip = a;
    self->tip.z -= TALL(self->o) * 0.15f;
    FUN_00173298(self->node);
    v3_sub3(&a, &self->b, &self->a);
    self->dir = a;
    mask = ((s64)0xB002 << 22) | 0x200;
    FUN_00181bb8(&mask);
    {
        V3 *p = POS(self->o);

        v3_set(&b, 500.0f, 500.0f, 500.0f);
        v3_sub3(&a, p, &b);
        p = POS(self->o);
        v3_set(&c.v, 500.0f, 500.0f, 500.0f);
        v3_add3(&b, p, &c.v);
    }
#ifdef __mips__
    FUN_00182890(a, b, list, 64);
#else
    FUN_00182890(BYREF_ARG(a), BYREF_ARG(b), list, 64);
#endif

    v2_ref(&c.t, &POS(self->o)->x, &POS(self->o)->y);
    v2_set(&p1, self->b.x, self->b.y);
    v2_set(&T2(0x190), 0.0f, 0.0f);
    v2_set(&T2(0x1A0), 0.0f, 0.0f);
    ray.o = T2(0x190);
    ray.d = T2(0x1A0);
    ray.o = c.t;
    v2_set(&T2(0x1B0), p1.x - c.t.x, p1.y - c.t.y);
    v2_norm(&T2(0x190), &T2(0x1B0));
    ray.d = T2(0x190);
    ray.d.x = (f32)(s32)(ray.d.x * 100.0f + 0.5f) / 100.0f;
    ray.d.y = (f32)(s32)(ray.d.y * 100.0f + 0.5f) / 100.0f;

    {
    s32 i;

    best = 500.0f;
    hitD = -1.0f;
    i = 0;
    FUN_002028f8(self, 0);
    for (; list[i]; i++) {
        Target *o = list[i];
        f32 d;

        dist = 0.0f;
        v2_set(&T2(0x190), 0.0f, 0.0f);
        v2_set(&T2(0x1F0), 0.0f, 0.0f);
        box_init(&u.b.box, &T2(0x190), &T2(0x1F0), 0.0f, 0, &T2(0x200));
        if (actor_get_flags(o) & 0x2000) {
            f32 h;
            s32 ang;

            v2_ref(&T2(0x1F0), &POS(o)->x, &POS(o)->y);
            h = RAD(o);
            ang = YAW(o);
            box_init(&u.b.box2, &T2(0x1F0), &o->half, h, ang, &T2(0x190));
            u.b.box = u.b.box2;
            FUN_001457f8(&ray, &u.b.box, &dist, 0, 0);
        } else {
            Circle *q;

            v2_set(&T2(0x1F0), 0.0f, 0.0f);
            c_init(&TC(0x190), &T2(0x1F0), 0.0f);
            v2_ref(&T2(0x1F0), &POS(o)->x, &POS(o)->y);
            q = &TC(0x190);
            q->c = T2(0x1F0);
            TC(0x190).r = RAD(o);
            FUN_00145630(&ray, q, &dist);
        }
        d = dist;
        if (d > 0.0f && d < best) {
            s32 hit;
            f32 x, y;

            if (actor_get_flags(o) & 0x2000) {
                f32 r;

                {
                    f32 *px = &POS(self->o)->x;
                    f32 *py = &POS(self->o)->y;

                    x = *px;
                    y = *py;
                    v2_set(&T2(0x190), x, y);
                }
                r = RAD(self->o);
                c_init(&TC(0x1F0), &T2(0x190), r);
                hit = FUN_00144548(&TC(0x1F0), &u.b.box, 6.0f);
            } else {
                f32 r;

                {
                    f32 *px = &POS(self->o)->x;
                    f32 *py = &POS(self->o)->y;

                    x = *px;
                    y = *py;
                    v2_set(&T2(0x190), x, y);
                }
                v2_ref(&T2(0x1F0), &POS(o)->x, &POS(o)->y);
                r = RAD(self->o) - 6.0f;
                c_init(&TC(0x200), &T2(0x190), r);
                r = RAD(o) - 6.0f;
                c_init(&TC(0x210), &T2(0x1F0), r);
                hit = FUN_00144a68(&TC(0x200), &TC(0x210), 0);
            }
            if (!hit) {
                best = d;
                hitD = dist;
                FUN_002028f8(self, o);
            }
        }
    }
    }
    FUN_00181bd0();

    len = 1.0f;
    h = &self->tgt;
    t = 1.0f;
    if (h_ok(h)) {
        f32 k = self->nHit / 9.0f;
        f32 d, tall, dz, drop, z, e;

        self->nFree = 0;
        if (1.0f < k)
            k = 1.0f;
        self->nHit++;
        d = best - 12.0f;
        if (actor_get_flags(h_get(&self->tgt)) & 0x2000)
            d = hitD;
        t = d / 500.0f;
        CLAMP01(t);
        tall = TALL(h_get(&self->tgt));
        if (tall < 36.0f)
            tall = 0.0f;
        dz = POS(self->o)->z - POS(h_get(&self->tgt))->z;
        drop = (500.0f - d) * (1.0f - t) * 0.5f;
        z = POS(h_get(&self->tgt))->z + tall - drop - dz;
        e = self->z0 + (z - self->z0) * k;
        self->z1 = self->z = e;
        if (self->len < t || z + 1.0f < e) {
            len = t;
            FUN_002028f8(self, 0);
            t = 1.0f;
        } else {
            s32 n = t * 0.35f * 60.0f;

            if (n < self->nGrow)
                self->nGrow = n;
        }
    } else {
        f32 k, z;

        self->nHit = 0;
        self->nFree++;
        k = self->nFree / 120.0f;
        if (1.0f < k)
            k = 1.0f;
        z = self->z1 + (self->a.z - self->z1) * k;
        self->z0 = self->z = z;
    }
    self->nGrow++;
    grow = (f32)self->nGrow / (f32)(s32)(t * 0.35f * 60.0f);
    CLAMP01(grow);
    self->cBE = grow * 200.0f;
    self->cC0 = grow * 20.0f;
    self->cC2 = grow * 10.0f;
    self->len = grow + 0.0f;
    if (len < self->len)
        self->len = len;

    self->b = *POS(self->o);
    {
        Owner *o = self->o;
        f32 sn = FUN_00142c98(o->yaw);

        v3_set(&T(0x1A0), sn, FUN_00142d50(o->yaw), 0.0f);
    }
    v3_mul(&T(0x190), &T(0x1A0), 500.0f);
    v3_add(&self->b, &T(0x190));
    self->b.z = self->z;
    v3_sub3(&T(0x1B0), &self->b, &self->a);
    v3_mul(&T(0x1A0), &T(0x1B0), t);
    v3_mul(&T(0x190), &T(0x1A0), self->len);
    self->ray = T(0x190);
    T(0x190) = self->a;
    T(0x1A0) = self->ray;
#ifdef __mips__
    if (FUN_00188228(12.0f, &T(0x190), &T(0x1A0), 1, 0, 0)) {
#else
    if (FUN_00188228(&T(0x190), &T(0x1A0), 1, 0, 0, 12.0f)) {
#endif
        v3_sub3(&T(0x1B0), &T(0x190), &self->a);
        t = sqrtf(T(0x1B0).x * T(0x1B0).x + T(0x1B0).y * T(0x1B0).y) / (self->len * 500.0f);
        if (t < 0.0f)
            t = 0.0f;
        else if (1.0f < t)
            t = 1.0f;
        v3_sub3(&T(0x1C0), &self->b, &self->a);
        v3_mul(&T(0x1B0), &T(0x1C0), t);
        self->ray = T(0x1B0);
    }
    {
        f32 gap = best - t * 500.0f;

        if (h_ok(&self->tgt) && 24.0f < gap)
            FUN_002028f8(self, 0);
    }

    if (!self->didHit && h_ok(&self->tgt) && self->len > self->maxLen
        && (actor_get_flags(h_get(&self->tgt)) & B36)) {
        V3 *p = POS(h_get(&self->tgt));

        d = &T(0x1A0);
        v3_sub3(&T(0x1A0), p, POS(self->o));
        v3_norm(&T(0x1B0), &T(0x1A0));
        v3_scale(&T(0x1A0), level(self) * 110.0f);
        self->didHit = 1;
        if (level(self) < 4)
            FUN_00163408_(h_get(&self->tgt), 50.0f, self->o, 0x8000020, 0, 0, 0, d);
        else
            FUN_00163408_(h_get(&self->tgt), 100.0f, self->o, 0x10000020, 0, 0, 0, d);
    }
    if (self->len > self->maxLen)
        self->maxLen = self->len;

    xf_set(self->xf, p, &self->ray, &T(0x1A0), &T(0x1B0));
    {
        Sys *s = &self->sys;
        s32 dur;

        if (!FUN_0018af88(s->id)) {
            s->id = FUN_0018ac88();
            self->sys.on = 1;
        }
        FUN_0018ad50(s->id);
        dur = 75;
        FUN_0018adc8(s->id, self->xf);
        if (FUN_001d2628(self->o->f6F8)) {
            if (D_003F736C < self->t0 + 75)
                dur = 45;
        }
        if (D_003F736C < self->t0 + dur) {
            Owner *o = self->o;
            s32 alpha = (f32)(D_003F736C - self->t0) / (f32)dur * -100.0f + 100.0f;
            f32 sn;
            s32 i;

            if (alpha < 0)
                alpha = 0;
            sn = FUN_00142c98(o->yaw);
            v3_set(&T(0x1C0), sn, FUN_00142d50(o->yaw), 0.0f);
            v3_mul(&T(0x1B0), &T(0x1C0), 3.0f);
            v3_add3(&T(0x1A0), &pos, &T(0x1B0));
#ifdef __mips__
            face_sprite_add(T(0x1A0), 10.0f, 18000.0f, 200, 75, 75, alpha, D_003FAA5C, 0, 0);
#else
            face_sprite_add(BYREF_ARG(T(0x1A0)), 10.0f, 18000.0f, 200, 75, 75, alpha, D_003FAA5C, 0, 0);
#endif
            FUN_0018b530(D_006C4C28, 200, 50, 50, alpha, 200, 50, 50, 15.0f, 12.0f, 0.0f, -64, 1, 1, 8, 0);
            FUN_0018b530(D_006C4CD8, 200, 50, 50, alpha, 200, 50, 50, 28.0f, 10.0f, 0.0f, -64, 0, 1, 8, 0);
            for (i = 2; i >= 0; i--) {
                v3_set(&T(0x1B0), 0.0f, 3.0f, 0.0f);
                v3_set(&T(0x1C0), 30.0f, 0.0f, 0.0f);
                v3_set(&T(0x1D0), -30.0f, 0.0f, 0.0f);
                particle_add(D_006C4C28, &T(0x1B0), &T(0x1C0), 0.0f);
                particle_add(D_006C4C28, &T(0x1B0), &T(0x1D0), 0.0f);
                particle_add(D_006C4CD8, &T(0x1B0), &T(0x1C0), 0.0f);
                particle_add(D_006C4CD8, &T(0x1B0), &T(0x1D0), 0.0f);
            }
        }
        FUN_0018ad88(s->id);
    }

    if (self->nGrow > 0 && grow >= 1.0f) {
        s32 i;

        v3_set(&T(0x1A0), 0.0f, 0.0f, 20.0f);
        T(0x1B0) = self->dir;
        v3_norm(&T(0x1C0), &T(0x1B0));
        for (i = 0; (f32)i < 3.0f; i++) {
            f32 k = 4.0f;
            V3 *q;

            if ((s32)((u32)irand() % 100) < 10)
                k = 6.0f;
            v3_add3(&T(0x1D0), &pos, &self->ray);
            randVec(&T(0x240));
            q = &T(0x240);
            v3_norm2(&T(0x1F0), &T(0x240), q);
            v3_mul(&T(0x1E0), &T(0x1F0), k);
            v3_add3(&T(0x1C0), &T(0x1D0), &T(0x1E0));
            particle_add(D_006C4D30, &T(0x1C0), &T(0x1A0), 0.0f);
            v3_mul(&T(0x1D0), &T(0x1B0), 5.0f);
            v3_sub(&T(0x1C0), &T(0x1D0));
            particle_add(D_006C4DE0, &T(0x1C0), &T(0x1A0), 0.0f);
            randVec(&T(0x200));
            q = &T(0x200);
            v3_norm2(&T(0x1F0), &T(0x200), q);
            v3_mul(&T(0x1E0), &T(0x1F0), 5.0f);
            v3_add3(&T(0x1D0), &T(0x1C0), &T(0x1E0));
            T(0x1C0) = T(0x1D0);
            particle_add(D_006C4D88, &T(0x1C0), &T(0x1A0), 0.0f);
        }
    }
    spell_heat_vision_burn(self);
    self->count++;
    if (self->count == 60) {
        self->f28 = D_003F736C;
    } else if (self->count >= 60 && FUN_0019f710(self, 60)) {
        char *m = o_150(self->o);
        VE *e = VENT(m, 0x20);
        void *r = ((PFPP)e->f)(m + e->d, EffectFootShuffle_type());

        if (r)
            FUN_00137490(r);
        FUN_001f4ba0(self->o, D_003DB588, D_003DB5A0, 0, 0x800, 0, 0.1f);
    }
}
