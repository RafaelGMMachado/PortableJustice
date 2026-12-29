#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 delta; s16 index; void *fn; } VE;

typedef struct {
    char *vt;
    s16 angulo;
    char pad6[0x4B2];
    s32 passo;
} Self;

extern char D_006CE5E0[];
extern char D_006CE638[];

extern void FUN_0015ead0(s32 a, f32 t);
extern f32 FUN_00142c98(s32 angle);
extern f32 FUN_00142d50(s32 angle);
extern s32 lib_fixunssfsi(f32 v);
extern void particle_add(char *who, V3 *pos, V3 *vel, f32 age);
extern void FUN_00313a08(Self *self);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_mul(V3 *r, const V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline s32 dentro(s32 a, s32 i, s32 f)
{
    if (a < i) {
        return 0;
    }
    return !(a > f);
}

static inline s32 igual(s32 a, s32 b)
{
    return a == b;
}

static inline s32 maior(s32 a, s32 b)
{
    return a > b;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline V3 *self_pos(Self *self)
{
    VE *e = (VE *)(self->vt + 8);

    return ((V3 *(*)(void *))e->fn)((char *)self + e->delta);
}

/* Entre os passos 0x38 e 0x41, solta um anel de particulas em volta do objeto,
 * empurradas pela direcao em que ele aponta; no passo 0x64 encerra. */
void FUN_00315190(Self *self)
{
    V3 d;
    V3 p;
    V3 vel;
    V3 n;
    V3 v;
    s32 a;
    s32 primeiro = 0x38;

    if (self->passo >= primeiro && !maior(self->passo, 0x41)) {
        if (self->passo == primeiro) {
            FUN_0015ead0(0, 15.0f);
        }
        for (a = 0; a < 0xFFFE; a += 0x3E8) {
            v3_set(&d, FUN_00142c98(a), FUN_00142d50(a), 0.0f);
            {
                V3 *pos = self_pos(self);

                v3_mul(&vel, &d, 48.0f);
                v3_add(&p, pos, &vel);
                vel = p;
            }
            v3_set(&v, FUN_00142c98(self->angulo), FUN_00142d50(self->angulo), 0.0f);
            v3_norm(&n, &v);
            vel.z = 12.0f;
            v3_add(&p, &p, &n);
            v3_sub(&n, &vel, self_pos(self));
            vel = n;
            particle_add(D_006CE5E0, &p, &vel, 0.0f);
            particle_add(D_006CE638, &p, &vel, 0.0f);
        }
    }
    if (self->passo == 0x64) {
        FUN_00313a08(self);
    }
}
