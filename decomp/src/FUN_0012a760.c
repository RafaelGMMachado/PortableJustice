#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define VC2(T, o, off, A, a, B, b) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A, B))e_->f)(o_ + e_->d, a, b); })

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
static inline void v3_mul(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }

extern s32 lib_fixunssfsi(f32);
/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 rsqrt_(f32 x)
{
    union { f32 f; u32 i; } u;

    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1597358720.0f);
    return u.f;
}
static inline void v3_norm(V3 *v)
{
    f32 k = rsqrt_(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= k;
    v->y *= k;
    v->z *= k;
}
extern u32 D_003F7278;
static inline u32 rnd(void) { D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F; return D_003F7278 >> 16; }
static inline f32 frnd(void) { return (f32)(s32)rnd() * (1.0f / 65536.0f); }
static inline f32 rnd1(void) { return frnd() * 2.0f - 1.0f; }
static inline V3 *rand_dir(V3 *v)
{
    V3 *w = v;

    v3_set(v, rnd1(), rnd1(), rnd1());
    v3_mul(w, rsqrt_(v->x * v->x + v->y * v->y + v->z * v->z));
    return w;
}
#define POS(o) VC(V3 *, o, 0x8)

typedef struct H { void *p; } H;
typedef struct Trail { s32 fx; V3 a; V3 b; s32 time; H h; } Trail;
typedef struct Mgr { char p0[0x5C]; s32 count; char p60[0x194]; Trail *slot[60]; } Mgr;
typedef struct Owner { char *vt; s16 ang; } Owner;
typedef struct Orb {
    s32 f0;
    H h;            /* 0x04, dono */
    char *vt;       /* 0x08 */
    f32 radius;     /* 0x0C */
    f32 side;       /* 0x10 */
    f32 front;      /* 0x14 */
    f32 up;         /* 0x18 */
} Orb;

extern s32 D_003F736C;
extern char D_004D4F48[];
extern V3 D_004D5838;

/* operator new do jogo; o gcc 2.95 so' marca o retorno como "sem alias" pelo nome da funcao */
#ifdef __mips__
extern void *__builtin_new(s32) __asm__("FUN_0017c778");
#else
extern void *FUN_0017c778(s32);
#define __builtin_new FUN_0017c778
#endif
extern void *handle_target(H *);
extern void handle_set(H *, void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s64 actor_get_flags(void *);
extern void FUN_00296e58(V3 *, f32);
extern s32 FUN_001c5090(V3 *, f32);
extern Mgr *FUN_00296300(void);
#ifdef __mips__
extern s32 FUN_0018eb40(V3 *, V3 *, f32, s32, s32, u32, f32);
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif
extern void particle_add(char *, V3 *, V3 *, f32);

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline void fwd(V3 *r, Owner *o) { v3_set(r, FUN_00142d50(o->ang), -FUN_00142c98(o->ang), 0.0f); }
static inline void right(V3 *r, Owner *o) { v3_set(r, FUN_00142c98(o->ang), FUN_00142d50(o->ang), 0.0f); }
static inline void trail_init(Trail *t)
{
    v3_zero(&t->a);
    v3_zero(&t->b);
    t->h.p = 0;
    handle_set(&t->h, 0);
}
static inline void trail_add(Mgr *mgr, V3 *pa, V3 *pb, void *owner, s32 time)
{
    s32 k;

    for (k = 0; k < 60; k++) {
        if (!mgr->slot[k]) {
            Trail *t = __builtin_new(0x24);
            V3 a, b;

            trail_init(t);
            t->a = *pa;
            t->b = *pb;
            t->time = time;
            handle_set(&t->h, owner);
            {
                void *rf = t->h.p;

                a = *pa;
                b = *pb;
                if (rf) {
                    v3_addto(&a, POS(handle_target(&t->h)));
                    v3_addto(&b, POS(handle_target(&t->h)));
                }
            }
#ifdef __mips__
            t->fx = FUN_0018eb40(&a, &b, 15.0f, 50, 8, 0xC87864FF, 0.5f);
#else
            t->fx = FUN_0018eb40(&a, &b, 50, 8, 0xC87864FF, 15.0f, 0.5f);
#endif
            mgr->slot[k] = t;
            mgr->count++;
            break;
        }
    }
}

s32 EffectMiniFusionBall_v2(Orb *self)
{
    V3 pos;
    s32 p0;
    V3 a;
    s32 p1;
    V3 b;
    s32 p2;
    V3 c;
    s32 p3;
    V3 d;
    s32 p4;
    f32 r;
    s32 i, n;

    pos = *POS(handle_target(&self->h));
    pos.z += self->up;
    fwd(&b, handle_target(&self->h));
    v3_scale(&a, &b, self->front);
    v3_addto(&pos, &a);
    right(&c, handle_target(&self->h));
    v3_scale(&a, &c, self->side);
    v3_addto(&pos, &a);
    if ((actor_get_flags(handle_target(&self->h)) & 0x800000)
        || VC(s32, VC(void *, handle_target(&self->h), 0x138), 0x40) == 1) {
        FUN_00296e58(&pos, 0.75f);
        if (self) {
            VE *e = (VE *)(self->vt + 0xA8);
            ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
        }
        return 0;
    }
    if (FUN_001c5090(&pos, -60.0f))
        return 1;
    r = self->radius + FUN_00142c98(D_003F736C * 750) * (self->radius * 0.15f);
    if ((s32)(rnd() % 100) < 20) {
        b = *rand_dir(&d);
        v3_mul(&b, r);
        v3_add(&a, &b, &pos);
        v3_neg(&b, &b);
        v3_addto(&b, &pos);
        trail_add(FUN_00296300(), &a, &b, 0, 30);
    }
    n = r * 1.25f;
    for (i = 0; i < n; i++) {
        V3 *p = &pos;

        c = *rand_dir(&d);
        v3_scale(&b, &c, r);
        v3_add(&a, p, &b);
        particle_add(D_004D4F48, &a, &D_004D5838, 0.0f);
    }
    return 1;
}
