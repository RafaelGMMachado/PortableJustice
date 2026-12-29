/* FUN_0039d8a0: golpe teleguiado: no primeiro quadro escolhe um ponto perto do alvo; depois leva o efeito do meio
 * das mãos do dono até lá em 21 quadros e, ao chegar ou encostar, explode e fere o alvo. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* Parte do ator com vtable própria. */
typedef struct Part { char p0[0xC]; char *vt; } Part;

typedef struct Actor {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0x3D6];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x34C];
    Part *part[22];         /* 0x72C */
    s32 cur;                /* 0x784 */
    s32 p788;
    s32 next;               /* 0x78C */
} Actor;

typedef struct Handle { s32 id; } Handle;

typedef struct Shot {
    s32 p0[2];
    char *vt;               /* 0x08 */
    Handle owner;           /* 0x0C */
    Handle target;          /* 0x10 */
    s32 p14;
    s32 on;                 /* 0x18 */
    s32 t;                  /* 0x1C */
    V3 to;                  /* 0x20 */
    V3 at;                  /* 0x2C */
    V3 from;                /* 0x38 */
} Shot;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFII)(void *, s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define MODEL(o) VCALL(PFP, VCALL(PFP, o, 0x138), 0x10)
#define ANIM(o) VCALL(PFP, VCALL(PFP, VCALL(PFP, o, 0x120), 0x40), 0x58)

typedef struct { u32 s; } Seed;
extern Seed D_003F7278;

extern f32 sqrtf(f32);
extern Actor *handle_target(Handle *);
extern s64 actor_get_flags(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
extern void FUN_00297a88(V3 *, f32);
extern void FUN_00297f10(V3 *, f32);
#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
#endif

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_add(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sum(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_dif(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline s32 irnd(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}
static inline f32 frnd(void) { return irnd() * (1.0f / 65536.0f); }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union { f32 f; u32 u; s32 s; } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline V3 *randDir(V3 *v)
{
    v->x = 2.0f * frnd() - 1.0f; v->y = 2.0f * frnd() - 1.0f; v->z = 2.0f * frnd() - 1.0f;
    {
        V3 *w = v;

        v3_scale(w, invsqrt(w->x * w->x + w->y * w->y + w->z * w->z));
        return w;
    }
}

/* direção para onde o ator olha */
#define FACING(out, o) { \
    f32 x_ = FUN_00142c98((o)->yaw); \
    f32 y_ = FUN_00142d50((o)->yaw); \
    v3_set(out, x_, y_, 0.0f); }

/* posição do osso `bone` do dono */
#define BONE(bone, out) { \
    void *m_ = MODEL(FUN_0025a298(&self->owner)); \
    void *k_; \
    s32 yaw_; \
    c = *POS(FUN_0025a298(&self->owner)); \
    yaw_ = VCALL(PFI, FUN_0025a298(&self->owner), 0x18); \
    k_ = ANIM(FUN_0025a298(&self->owner)); \
    FUN_0017e2c0(m_, BYREF_ARG(c), yaw_, k_, bone, out, 0, 1.0f); }

s32 EffectLaserVision_v2(Shot *self)
{
    V3 a, b, c, d, e, g, h;
    f32 k, dist, reach;

    if (self->t == 0) {
        if ((actor_get_flags(handle_target(&self->target)) & 0x100000) && !handle_target(&self->target)->f3DC) {
            self->on = 0;
            goto end;
        }
        {
            V3 *p = POS(handle_target(&self->target));
            Actor *o = handle_target(&self->target);

            FACING(&e, o)
            v3_mul(&d, &e, VCALL(PFF, handle_target(&self->target), 0x28));
            v3_mul(&c, &d, frnd());
            v3_mul(&b, &c, 10.0f);
            v3_sum(&a, p, &b);
        }
        d = *randDir(&g);
        v3_mul(&c, &d, VCALL(PFF, handle_target(&self->target), 0x28));
        v3_mul(&b, &c, 4.0f);
        v3_add(&a, &b);
        {
            Actor *o = handle_target(&self->owner);

            FACING(&d, o)
        }
        v3_mul(&c, &d, VCALL(PFF, handle_target(&self->target), 0x28));
        v3_dif(&b, &a, &c);
        self->to = b;
        self->to.z += VCALL(PFF, handle_target(&self->target), 0x38) * 0.5f;
    }
    k = self->t / 21.0f;
    if (k > 1.0f)
        k = 1.0f;
    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 0.0f, 0.0f);
    BONE(1, &a)
    BONE(2, &b)
    v3_dif(&h, &b, &a);
    v3_mul(&d, &h, 0.5f);
    v3_sum(&c, &a, &d);
    self->from = c;
    v3_dif(&e, &self->to, &self->from);
    v3_mul(&d, &e, k);
    v3_sum(&c, &self->from, &d);
    self->at = c;
    c = *POS(handle_target(&self->target));
    c.z += VCALL(PFF, handle_target(&self->target), 0x38) * 0.5f;
    v3_dif(&d, &self->at, &c);
    dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    reach = VCALL(PFF, handle_target(&self->target), 0x28) * 3.0f;
    if (dist < reach || k >= 1.0f) {
        FUN_00297a88(&self->at, 3.0f);
        FUN_00297f10(&self->at, 20.0f);
        if (dist < reach) {
            {
                Actor *o = handle_target(&self->target);
                Part *p = o->part[o->cur];
                VE *v = (VE *)(p->vt + 0x28);

                if (((PFII)v->f)((char *)p + v->d, 10))
                    o->next = 10;
            }
            {
                Actor *o = handle_target(&self->target);

#ifdef __mips__
                FUN_00163408(o, handle_target(&self->owner), 250.0f, 250.0f, 0, 0, 0, 0, 0);
#else
                FUN_00163408(250.0f, 250.0f, o, handle_target(&self->owner), 0, 0, 0, 0, 0);
#endif
            }
        }
        self->on = 0;
end:
        self->t = 0;
        if (self) {
            VE *v = (VE *)(self->vt + 0xA8);
            ((PFII)v->f)((char *)self + v->d, 3);
        }
        return 0;
    }
    self->t++;
    return 1;
}
