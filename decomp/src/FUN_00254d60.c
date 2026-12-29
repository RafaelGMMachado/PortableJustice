/* FUN_00254d60: ponto de aproximação de `self` em volta de `tgt`: à distância de alcance, na direção em que `self` já
 * está; se um obstáculo corta a linha, contorna-o pela tangente mais próxima. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline void *vget(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))
#define RADIUS(o) vflt(o, 0x28)
#define WEAPON(o) vget(vget(o, 0x120), 0x68)
#define MUZZLE(o) ((V3 *)vget(WEAPON(o), 0x58))

extern void *D_003F7368;

extern s32 lib_fixunssfsi(f32);
extern s16 FUN_00142d70(f32, f32); /* atan2 em ângulo de 16 bits */
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_001bc918(void *, V3 *, V3 *, f32, void *, void **, s32, s32, s32, s32, s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sum(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_dif(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline void v3_norm(V3 *out, V3 *a)
{
    V3 *v = a;
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

/* cada vetor ocupa 16 bytes; os trechos da função dividem as vagas */
typedef struct V3S { V3 v; s32 pad; } V3S;
typedef struct Frame { V3S s[9]; void *hit; } Frame;
#define S(off) (fr.s[((off) - 0x10) >> 4].v)

static inline f32 len2d(V3 *a) { V3 *v = a; return v->x * v->x + v->y * v->y; }

V3 FUN_00254d60(void *self, void *tgt)
{
    Frame fr;
    f32 reach, d2, t, c, s, r;
    s32 ang;
    V3 *a, *b, *d;

    reach = vflt(WEAPON(self), 0x78);
    {
        V3 *p = POS(self);
        V3 *q = POS(tgt);
        f32 x = p->x - q->x;
        f32 y = p->y - q->y;
        f32 z = p->z - q->z;

        S(0x10).x = x;
        S(0x10).y = y;
        S(0x10).z = z;
    }
    d = &S(0x10);
    d2 = len2d(&S(0x10));
    v3_norm(&S(0x20), d);
    v3_scale(&S(0x10), reach);
    ang = FUN_00142d70(S(0x10).y, S(0x10).x);
    S(0x20) = *POS(tgt);
    S(0x30) = *POS(tgt);
    S(0x30).z += 24.0f;
    fr.hit = 0;
    t = FUN_001bc918(D_003F7368, &S(0x30), &S(0x10), 1.1f, self, &fr.hit, 3, 1, 1, 0, 0);
    if (t < 0.0f || t >= 1.0f || fr.hit == self) {
        v3_sum(&S(0x40), &S(0x30), &S(0x10));
        S(0x20) = S(0x40);
    } else if (fr.hit) {
        if (t * (reach * reach) < d2) {
            s32 toHit, toSelf;
            s16 side;

            S(0x40) = *POS(fr.hit);
            toHit = FUN_00142d70(POS(fr.hit)->y - POS(tgt)->y, POS(fr.hit)->x - POS(tgt)->x);
            side = ang + 0x4000;
            toSelf = FUN_00142d70(MUZZLE(self)->y - POS(tgt)->y, MUZZLE(self)->x - POS(tgt)->x);
            if (toHit - toSelf > 0)
                side = toSelf - 0x4000;
            c = FUN_00142c98(side);
            s = FUN_00142d50(side);
            v3_set(&S(0x60), c, s, 0.0f);
            r = RADIUS(fr.hit) + RADIUS(self);
            v3_mul(&S(0x50), &S(0x60), r);
            v3_sum(&S(0x40), &S(0x40), &S(0x50));
            v3_dif(&S(0x50), &S(0x40), POS(tgt));
            S(0x10) = S(0x50);
            v3_norm(&S(0x50), &S(0x10));
            v3_scale(&S(0x10), reach);
            ang = FUN_00142d70(S(0x10).y, S(0x10).x);
            b = POS(tgt);
            c = FUN_00142c98(ang);
            s = FUN_00142d50(ang);
            v3_set(&S(0x80), c, s, 0.0f);
            v3_mul(&S(0x70), &S(0x80), RADIUS(tgt) + 1.0f);
            v3_sum(&S(0x50), b, &S(0x70));
            S(0x30) = S(0x50);
            S(0x30).z += 24.0f;
            t = FUN_001bc918(D_003F7368, &S(0x30), &S(0x10), 1.1f, self, &fr.hit, 3, 1, 1, 0, 0);
            if (t < 0.0f || t >= 1.0f || fr.hit == self) {
                v3_sum(&S(0x50), &S(0x30), &S(0x10));
                S(0x20) = S(0x50);
            } else {
                S(0x20) = *POS(self);
            }
        } else {
            v3_mul(&S(0x60), &S(0x10), t);
            v3_sum(&S(0x50), &S(0x30), &S(0x60));
            c = FUN_00142c98(ang);
            s = FUN_00142d50(ang);
            v3_set(&S(0x90), c, s, 0.0f);
            v3_dif(&S(0x40), &S(0x50), &S(0x90));
            S(0x20) = S(0x40);
        }
    } else {
        b = POS(tgt);
        c = FUN_00142c98(ang);
        s = FUN_00142d50(ang);
        v3_set(&S(0x60), c, s, 0.0f);
        r = RADIUS(self) + RADIUS(tgt);
        v3_mul(&S(0x50), &S(0x60), r);
        v3_sum(&S(0x40), b, &S(0x50));
        S(0x20) = S(0x40);
    }
    return S(0x20);
}
