/* FUN_002bd920: atualizacao por quadro do controle de um personagem (giro, mira, movimento, acao e altura do voo).
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
struct Obj { char *vt; };
/* referencia contada a um objeto */
struct Rc { char p0[0xC]; s32 fC; };
struct H { struct Rc *p; };
struct Act { char p0[0x10]; u8 id; };
struct Ref {
    struct Obj *obj;        /* 0x00 */
    char p4[4];
    V3 v8;                  /* 0x08 */
    u16 h14;                /* 0x14 */
};
struct Self {
    char *vt;               /* 0x000 */
    char c4[0x11C];         /* 0x004 */
    char c120[0x38];        /* 0x120 */
    char c158[0x98];        /* 0x158 */
    char c1F0[0x24];        /* 0x1F0 */
    char c214[0x60];        /* 0x214 */
    char c274[0x60];        /* 0x274 */
    s8 b2D4;                /* 0x2D4 */
    char p2D5[3];
    s32 f2D8;               /* 0x2D8 */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV3)(V3 *, void *);
typedef s16 (*PFS)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFVI)(void *, void *, s32);
typedef void (*PFVV)(void *, void *, void *);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
static inline s16 vshort(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFS)e->f)((char *)o + e->d); }
/* metodo que devolve V3 por valor: o destino vai escondido em a0 */
#define VVEC(r, o, off) { V3 *r_ = (r); char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((PFV3)e_->f)(r_, o_ + e_->d); }
#define POS(o) ((V3 *)vget(o, 0x8))
#define YAW(o) vint(o, 0x18)

extern s32 FUN_0010a648(void *);
extern void FUN_00136610(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s16 FUN_00142d70(f32, f32);
extern s64 actor_get_flags(void *);
extern f32 FUN_001b5610(s32, V3 *, f32);
extern s32 FUN_00254c40(void *, void *);
extern s32 FUN_00258c90(void *, V3 *);
extern void *handle_target(struct H *);
extern void StandardSteering_v2(void *);
extern s32 StandardSteering_v3(void *);
extern void StandardSteering_v4(void *, struct Ref *, void *, s32);
extern void StandardSteering_v5(V3 *, void *);
extern void StandardAnimation_v2(void *, struct Ref *, f32);
extern void StandardAnimation_v8(V3 *, void *, s32);
extern s16 StandardAnimation_v9(void *);
extern void StandardActivityMetrics_v2(void *, struct Ref *);
extern void StandardActivityMetrics_v4(void *, f32);
extern f32 StandardActivityMetrics_v5(void *);
extern f32 StandardActivityMetrics_v9(void *);
extern V3 *StandardActivityMetrics_v11(void *);
extern f32 StandardActivityMetrics_v17(void *);
extern void StandardAction_v2(void *, struct Ref *);
extern void StandardAction_v5(void *, void *, s32);
extern void StandardAction_v6(void *, void *, s32);
extern void StandardAction_v7(void *, void *, s32);
extern s32 StandardAction_v8(void *);
extern struct Act *StandardAction_v10(void *);
extern s32 StandardAction_v11(void *);
extern void StandardBehaviorThread_v2(void *, struct Ref *, s32);
extern void *StandardBehaviorThread_v6(void *);
extern f32 sqrtf(f32);

extern s32 D_003F7368;
extern s32 D_003F736C;
extern s32 D_003FAA60;
extern void *D_003FABF8;
extern f32 D_003FAC58;
extern struct { f32 v; char p4[12]; } D_00575160;

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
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
static inline f32 dist2sq(V3 *a, V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;

    return x * x + y * y;
}
static inline f32 fmax_(f32 a, f32 b)
{
#ifdef __mips__
    f32 r;

    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a > b ? a : b;
#endif
}
static inline f32 fmin_(f32 a, f32 b)
{
#ifdef __mips__
    f32 r;

    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a < b ? a : b;
#endif
}
static inline s32 bits(s32 v, s32 m) { return v & m; }
static inline s32 iabs(s32 v) { return v < 0 ? -v : v; }
static inline s32 valid(struct H *h)
{
    s32 r = 0;

    if (h->p)
        r = h->p->fC != 0;
    return r;
}
static inline s32 differ(struct H *a, struct H *b)
{
    s32 r = 0;

    if ((a->p && !b->p) || (!a->p && b->p) || (a->p && b->p && a->p->fC != b->p->fC))
        r = 1;
    return r;
}
/* angulo do personagem ate um ponto, relativo ao giro atual */
static inline s32 angto(struct Obj *o, V3 *p)
{
    f32 y = p->y - POS(o)->y;
    f32 x = p->x - POS(o)->x;

    return FUN_00142d70(y, x) - YAW(o);
}
#define ACT(o, n) { \
    char *t_ = vget(vget(o, 0x120), 0x38); \
    struct VE *e_ = VENT(t_, 0x28); \
    ((PFVI)e_->f)(t_ + e_->d, o, n); \
}
static inline struct H *target(void *t) { return vget(t, 0x30); }
static inline struct H *locked(void *o) { return vget(vget(o, 0x128), 0x18); }

static inline void mode(void *w, struct Ref *ref, s32 c, s32 on) { s32 r = 0; if (c) r = on; StandardBehaviorThread_v2(w, ref, r); }
union Locals {
    struct { V3 v; f32 pad; } s[5];
};
#define S(off) (l.s[(off) >> 4].v)

void StandardBehavior_v2(struct Self *self, struct Ref *ref)
{
    union Locals l;
    struct Obj *o = ref->obj;
    s32 on = 1;
    s32 aim;
    struct Obj *t;
    char *mv;
    s32 seen;

    if (FUN_0010a648(D_003FABF8) == 4 || FUN_0010a648(D_003FABF8) == 5)
        on = 0;
    mv = self->c4;
    StandardActivityMetrics_v2(self->c1F0, ref);
    StandardAnimation_v2(mv, ref, vflt(vget(o, 0x150), 0x68));
    ref->h14 += StandardAnimation_v9(mv);
    StandardAction_v2(self->c120, ref);
    self->b2D4 = 1;
    if (!(actor_get_flags(o) & 0x800000)) {
        { char *w1 = self->c214; StandardBehaviorThread_v2(w1, ref, StandardAction_v11(self->c120) && on); }
        self->b2D4 = 2;
        { char *w2 = self->c274; StandardBehaviorThread_v2(w2, ref, StandardAction_v11(self->c120) && !vint(StandardBehaviorThread_v6(self->c214), 0x20) && on); }
        if (vint(StandardBehaviorThread_v6(self->c214), 0x20))
            self->b2D4 = 1;
    }
    seen = 0;
    t = vget(vget(self, 0x48), 0x30);
    aim = !bits(vint(vget(self, 0x48), 0x40), 0x10);
    if (!StandardAction_v11(self->c120))
        aim = 0;
    if (!on)
        aim = 0;
    if (vint(t, 0x20)) {
        seen = FUN_00254c40(o, t);
        if (aim)
            aim = seen ^ 1;
        if (aim) {
            f32 r2, d;

            S(0x00) = *StandardActivityMetrics_v11(self->c1F0);
            r2 = StandardActivityMetrics_v9(self->c1F0);
            r2 *= r2;
            d = dist2sq(POS(o), &S(0x00));
            if (d < dist2sq((V3 *)vget(t, 0x48), &S(0x00)) && d > r2 && self->f2D8 + 300 < D_003F736C)
                aim = 0;
        }
        if (!(actor_get_flags(o) & 0x800000)) {
            StandardSteering_v4(self->c158, ref, t, StandardAction_v11(self->c120) && vint(t, 0x20) && aim);
        }
    } else {
        StandardSteering_v2(self->c158);
    }
    if (aim)
        aim = StandardSteering_v3(self->c158);
    {
        f32 x = FUN_00142c98(YAW(o));
        f32 y = FUN_00142d50(YAW(o));

        v3set(&S(0x00), x, y, 0.0f);
    }
    if (vint(vget(self, 0x38), 0x60) && vint(t, 0x20) && vflt(vget(o, 0x148), 0x58) > 0.0f) {
        if ((vint(vget(self, 0x48), 0x40) & 4) || !aim) {
            if (valid(target(t))) {
                S(0x00) = *POS(handle_target(target(t)));
                if (StandardActivityMetrics_v17(self->c1F0) != 0.0f) {
                    f32 k;

                    VVEC(&S(0x20), vget(handle_target(target(t)), 0x148), 0x78)
                    VVEC(&S(0x30), vget(handle_target(target(t)), 0x148), 0x78)
                    v3set(&S(0x10), S(0x20).x, S(0x30).y, 0.0f);
                    {
                        V3 *p = POS(o);
                        V3 *q = POS(handle_target(target(t)));
                        f32 x = p->x - q->x;
                        f32 y = p->y - q->y;

                        k = sqrtf(x * x + y * y);
                    }
                    k = k / StandardActivityMetrics_v17(self->c1F0);
                    v3scale(&S(0x20), &S(0x10), k);
                    v3addto(&S(0x00), &S(0x20));
                }
            } else {
                S(0x00) = *(V3 *)vget(t, 0x40);
            }
        } else if (StandardSteering_v3(self->c158)) {
            StandardSteering_v5(&S(0x10), self->c158);
            S(0x00) = S(0x10);
        }
        if (((vint(self, 0x30) ^ 1) & 1) && (vint(t, 0x88) & 2) && seen && vint(o, 0x48) < 2) {
            ref->h14 += angto(o, &S(0x00));
        } else {
            s32 a = FUN_00258c90(o, &S(0x00));

            ref->h14 += (s32)((f32)a * vflt(vget(o, 0x150), 0x68));
        }
    }
    if (StandardAction_v10(self->c120)->id == 2) {
        f32 k = 1.0f;
        f32 a = (f32)(s16)iabs(angto(o, &S(0x00)));

        if (a > 16383.5f)
            k = 0.0f;
        else if (a > 9830.10059f)
            k -= a * 3.05185094e-05f;
        StandardAnimation_v8(&S(0x40), mv, YAW(o));
        v3scale(&S(0x10), &S(0x40), k);
        v3addto(&ref->v8, &S(0x10));
    } else if (!(actor_get_flags(o) & 0x800000)) {
        StandardAnimation_v8(&S(0x10), mv, YAW(o));
        v3addto(&ref->v8, &S(0x10));
    }
    if (StandardAction_v11(self->c120)) {
        if (!aim) {
            ACT(o, 1);
        } else if (vint(vget(self, 0x48), 0x40) & 2) {
            ACT(o, 2);
        } else {
            s16 a;
            s32 b;

            StandardSteering_v5(&S(0x10), self->c158);
            {
                f32 y = S(0x10).y - POS(o)->y;
                f32 x = S(0x10).x - POS(o)->x;

                a = FUN_00142d70(y, x);
            }
            a -= YAW(o);
            b = iabs(a);
            if (b < 0x2000) {
                ACT(o, 5);
            } else if (b > 0x6000) {
                ACT(o, 6);
            } else if (a > 0) {
                ACT(o, 3);
            } else {
                ACT(o, 4);
            }
        }
    } else {
        if ((vint(vget(self, 0x48), 0x40) & 4) && vint(t, 0x20)) {
            S(0x10) = ref->v8;
            v3mul(&S(0x10), 1.0f / 60.0f);
            if (seen) {
                s8 id = (s8)StandardAction_v10(self->c120)->id;

                if (id == 5 || id == 6 || id == 3 || id == 4)
                    ACT(o, 1);
            }
        }
        if (!((struct Act *)vget(vget(vget(o, 0x120), 0x38), 0x50))->id)
            ACT(o, 1);
    }
    if (vint(t, 0x20) && (vint(t, 0x88) & 0x8000)) {
        char *w = vget(self, 0x68);
        struct VE *e = VENT(w, 0x60);

        w += e->d;
        ((PFV)e->f)(w, vget(t, 0x48));
    }
    if (vint(t, 0x20) && vint(t, 0x68) == 1)
        StandardActivityMetrics_v4(self->c1F0, StandardActivityMetrics_v5(self->c1F0));
    if (vint(t, 0x20) && (vint(t, 0x78) & 4)) {
        struct H *a = locked(o);

        if (differ(a, target(t))) {
            char *w = vget(o, 0x128);
            struct VE *e = VENT(w, 0x10);

            w += e->d;
            ((PFVV)e->f)(w, o, handle_target(target(t)));
        }
    } else if (valid(locked(o)) && !vint(vget(handle_target(locked(o)), 0x130), 0x50)
               && !vint(vget(handle_target(locked(o)), 0x130), 0x48)) {
        char *w = vget(o, 0x128);
        struct VE *e = VENT(w, 0x10);

        ((PFVV)e->f)(w + e->d, o, 0);
    }
    if (vint(vget(o, 0x128), 0x38) && !(StandardAction_v8(self->c120) & 0x100))
        StandardAction_v6(self->c120, o, 0x100);
    else if (!vint(vget(o, 0x128), 0x38) && (StandardAction_v8(self->c120) & 0x100))
        StandardAction_v7(self->c120, o, 0x100);
    if (StandardAction_v8(self->c120) & 2) {
        struct Obj *m = vget(vget(self, 0x48), 0x30);
        f32 z = POS(o)->z;
        f32 g;

        S(0x10) = *POS(o);
        g = FUN_001b5610(D_003F7368, &S(0x10), vflt(o, 0x28));
        if (StandardAction_v10(self->c120)->id != 8) {
            g += (StandardAction_v8(self->c120) & 0x400) ? 42.0f : D_003FAC58;
            if (valid(target(m)) && POS(handle_target(target(m)))->z > g) {
                f32 h = vflt(handle_target(target(m)), 0x38) - vflt(o, 0x38);

                h = fmax_(0.0f, h);
                g = POS(handle_target(target(m)))->z + h;
            } else if (D_003FAA60 & 0x400) {
                g = fmax_(g, D_00575160.v);
            }
        }
        if (z > g + 1.0f) {
            v3set(&S(0x10), 0.0f, 0.0f, fmax_(g - z, -90.0f));
            v3addto(&ref->v8, &S(0x10));
        } else if (z < g - 1.0f) {
            v3set(&S(0x10), 0.0f, 0.0f, fmin_(g - z, 90.0f));
            v3addto(&ref->v8, &S(0x10));
        }
    }
    if ((D_003FAA60 & 0x400) && !(StandardAction_v8(self->c120) & 2) && StandardAction_v10(self->c120)->id != 0x13) {
        StandardAction_v5(self->c120, o, 7);
        FUN_00136610(o);
    }
    self->b2D4 = 1;
}
