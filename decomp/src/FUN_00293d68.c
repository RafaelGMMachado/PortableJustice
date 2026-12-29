/* FUN_00293d68: disparo de uma arma: monta a matriz do cano, liga o emissor, solta 20 pares de fagulhas para a frente e
 * vira o dono para a direção do tiro. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;
typedef struct Mat { f32 m[12]; } Mat;
struct VE { s16 d; s16 i; void *f; };
struct Emit { s32 on; s32 id; };
struct Self { void *owner; char p4[0x10]; struct Emit emit; Mat m; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFR)(V3 *, void *);
typedef s32 (*PFII)(void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
#define VCALL(T, o, off, ...) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); \
    char *t_ = o_ + e_->d; ((T)e_->f)(t_, __VA_ARGS__); })
#define SKEL(o) vget(vget(o, 0x138), 0x10)

extern u32 D_003F7278;
extern char D_006CA0D0[], D_006CA128[], D_006CA180[];

extern void FUN_00140fb0(Mat *);
extern void FUN_00141618(Mat *, Mat *, Mat *);
extern void FUN_00142388(Mat *, f32, f32, f32);
extern void FUN_00142640(V3 *, Mat *, V3 *);
extern s16 FUN_00142d70(f32, f32);
extern void FUN_00143180(Mat *, V3 *, V3 *, f32);
extern void FUN_0017e1f0(void *, void *, u32, V3 *, V3 *);
extern s32 FUN_0018ac88(void);
extern void FUN_0018ad50(s32);
extern void FUN_0018ad88(s32);
extern void FUN_0018adc8(s32, Mat *);
extern s32 FUN_0018af88(s32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 lib_fixunssfsi(f32);
extern void *lib_memset(void *, s32, s32);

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
static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}
static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}
static inline void v3neg(V3 *r, V3 *a) { v3set(r, -a->x, -a->y, -a->z); }
static inline void v3mul(V3 *a, f32 k) { a->x *= k; a->y *= k; a->z *= k; }
static inline void v2set(V2 *r, f32 x, f32 y) { r->x = x; r->y = y; }
static inline void v2scale(V2 *r, V2 *a, f32 k) { v2set(r, a->x * k, a->y * k); }
static inline void look(Mat *m, V3 *a, V3 *b, V3 *p, V3 *t, f32 k) { *a = *p; *b = *t; FUN_00143180(m, a, b, k); }
static inline s32 alive(struct Emit *e) { return FUN_0018af88(e->id); }
static inline void eend(struct Emit *e) { FUN_0018ad88(e->id); }
static inline void vs(V3 *r, V3 *a, V3 *p, f32 k) { *a = *p; v3scale(r, a, k); }
static inline struct Emit *v3s(V3 *a, f32 k, struct Emit *e) { v3scale(a, a, k); return e; }
static inline void mzero(Mat *m) { lib_memset(m, 0, sizeof(Mat)); }
static inline f32 rndf(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278 >> 16) * 0.000015258789f;
}

void GuardianHomingEffect_v3(struct Self *self, V3 *pos, V3 *dir)
{
    struct Loc {
        V3 p; f32 p0; Mat m1; V3 n; f32 p1; V3 t; f32 p2; Mat m2; V3 a; f32 p3; V3 b; f32 p4; V3 c; f32 p5; V3 d; f32 p6;
    } l;
    struct Emit *em;
    Mat *pm;
    s32 i;

    v3set(&l.p, 0.0f, 0.0f, 0.0f);
    {
        void *sk = SKEL(self->owner);

        FUN_0017e1f0(sk, vget(vget(vget(self->owner, 0x120), 0x40), 0x58), 1, &l.p, 0);
    }
    v3scale(&l.p, &l.p, 0.5f);
    l.p.z -= 5.5f;
    mzero(&l.m1);
    v3neg(&l.n, dir);
    v3scale(&l.n, &l.n, rsqrt_approx(l.n.x * l.n.x + l.n.y * l.n.y + l.n.z * l.n.z));
    l.t = l.n;
    l.t = *pos;
    FUN_00143180(&l.m1, &l.t, &l.n, 1.0f);
    mzero(&l.m2);
    FUN_00140fb0(&l.m2);
    FUN_00142388(&l.m2, 1.0f, 1.0f, 1.0f);
    FUN_00141618(&l.m1, &l.m2, &l.m1);
    FUN_00142640(&l.p, &l.m1, &l.p);
    v3set(&l.t, 0.0f, 1.0f, 0.0f);
    look(&self->m, &l.a, &l.b, &l.p, &l.t, 1.0f);
    em = v3s(&l.n, 5.0f, &self->emit);
    if (!alive(em)) {
        em->id = FUN_0018ac88();
        self->emit.on = 1;
    }
    FUN_0018ad50(em->id);
    FUN_0018adc8(em->id, &self->m);

    for (i = 19; i >= 0; i--) {
        {
            V3 *p = &l.b;

            l.b.x = 2.0f * rndf() - 1.0f;
            l.b.y = 2.0f * rndf() - 1.0f;
            l.b.z = 2.0f * rndf() - 1.0f;
            v3scale(p, p, rsqrt_approx(l.b.x * l.b.x + l.b.y * l.b.y + l.b.z * l.b.z));
            vs(&l.t, &l.a, p, 4.0f);
            v3neg(&l.b, &l.t);
            v3add(&l.a, &l.n, &l.b);
            v3scale(&l.a, &l.a, 2.0f);
            particle_add(D_006CA0D0, &l.t, &l.a, 0.0f);
        }
        {
            V3 *p = &l.d;

            l.d.x = 2.0f * rndf() - 1.0f;
            l.d.y = 2.0f * rndf() - 1.0f;
            l.d.z = 2.0f * rndf() - 1.0f;
            v3scale(p, p, rsqrt_approx(l.d.x * l.d.x + l.d.y * l.d.y + l.d.z * l.d.z));
            l.c = *p;
            v3scale(&l.b, &l.c, 2.5f);
            l.t = l.b;
            v3neg(&l.c, &l.t);
            v3add(&l.b, &l.n, &l.c);
            l.a = l.b;
            v3mul(&l.a, 2.0f);
            particle_add(D_006CA128, &l.t, &l.a, 0.0f);
        }
    }
    eend(em);
    v3set(&l.t, 0.0f, 0.0f, 0.0f);
    particle_add(D_006CA180, &l.p, &l.t, 0.0f);
    #define Q (*(V2 *)&l.a)
    v2set(&Q, dir->x, dir->y);
    v2scale(&Q, &Q, rsqrt_approx(Q.x * Q.x + Q.y * Q.y));
    *(V2 *)&l.b = Q;
    {
        s16 a = FUN_00142d70(dir->y, dir->x);

        VCALL(PFII, self->owner, 0x20, a);
    }
}
