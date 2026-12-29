/* FUN_0027d478: guia o projétil: com alvo, curva em direção ao meio dele; sem alvo, procura o mais próximo numa
 * caixa de 500 unidades e só curva se ele estiver quase à frente. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Params { f32 speed; f32 spread; f32 f08; f32 turn; } Params;
typedef struct Weapon { s32 f0; Params *params; } Weapon;
typedef struct Mover { s32 w[6]; } Mover;

typedef struct Proj {
    char *vt;               /* 0x00 */
    char p04[0x54];
    Weapon *weapon;         /* 0x58 */
    void *owner;            /* 0x5C */
    Mover mover;            /* 0x60 */
} Proj;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFIP)(void *, void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALLF(T, o, off, arg) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); o_ += e_->d; ((T)e_->f)(o_, arg); })
#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define HEIGHT(o) VCALL(PFF, o, 0x38)

extern s64 D_003F7D88;

extern f32 sqrtf(f32);
extern s32 lib_fixunssfsi(f32);
extern void FUN_00182890(BYREF(V3), BYREF(V3), void **, s32);
extern void StandardExternalForce_v5(V3 *, Mover *);
extern void StandardExternalForce_v6(Mover *, Proj *, V3 *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline void v3_splat(V3 *v, f32 k) { v->x = k; v->y = k; v->z = k; }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_add(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void v3_sub(V3 *v, V3 *o) { v->x -= o->x; v->y -= o->y; v->z -= o->z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sum(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_dif(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union { f32 f; u32 u; s32 s; } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}
static inline void v3_norm(V3 *out, V3 *v)
{
    v3_scale(v, invsqrt(v->x * v->x + v->y * v->y + v->z * v->z));
    *out = *v;
}

/* centro do objeto */
#define CENTER(out, tmp, o) { \
    V3 *p_ = POS(o); \
    v3_set(tmp, 0.0f, 0.0f, HEIGHT(o) * 0.5f); \
    v3_sum(out, p_, tmp); }

void FUN_0027d478(Proj *self, void *target)
{
    V3 a, b, c, d, e, f;
    void *arr[48];
    V3 g, h;

    if (target) {
        CENTER(&b, &c, target)
        v3_dif(&a, &b, POS(self));
        v3_norm(&b, &a);
        v3_scale(&a, self->weapon->params->turn);
        StandardExternalForce_v5(&d, &self->mover);
        v3_sum(&b, &d, &a);
        v3_norm(&d, &b);
        v3_scale(&b, self->weapon->params->speed);
        StandardExternalForce_v6(&self->mover, self, &b);
    } else {
        f32 size = 500.0f;
        f32 best = 99999.0f;
        void *hit = 0;
        s32 i = 0;
        s64 save;

        v3_zero(&a);
        v3_zero(&b);
        b = *POS(self);
        a = b;
        v3_splat(&e, 1.0f);
        v3_mul(&c, &e, size);
        v3_sub(&a, &c);
        v3_splat(&f, 1.0f);
        v3_mul(&c, &f, size);
        v3_add(&b, &c);
        save = D_003F7D88;
        D_003F7D88 = ((s64)0x8000 << 22) | 0x4200;
        FUN_00182890(BYREF_ARG(a), BYREF_ARG(b), arr, 48);
        D_003F7D88 = save;
        while (arr[i]) {
            void *o = arr[i];

            if (o && VCALLF(PFIP, o, 0x158, self)) {
                f32 dist;

                v3_dif(&c, POS(o), POS(self));
                dist = sqrtf(c.x * c.x + c.y * c.y);
                if (dist < best) {
                    best = dist;
                    hit = o;
                }
            }
            i++;
        }
        if (!hit)
            return;
        CENTER(&d, &g, hit)
        v3_dif(&c, &d, POS(self));
        v3_norm(&g, &c);
        StandardExternalForce_v5(&g, &self->mover);
        v3_norm(&d, &g);
        if (__builtin_fabsf(v3_dot(&c, &g)) < 0.8f)
            return;
        v3_scale(&c, self->weapon->params->turn);
        StandardExternalForce_v5(&h, &self->mover);
        v3_sum(&d, &h, &c);
        v3_norm(&h, &d);
        v3_scale(&d, self->weapon->params->speed);
        StandardExternalForce_v6(&self->mover, self, &d);
    }
}
