/* FUN_002de670: atualizacao de um inimigo: aproximacao do alvo e sorteio de ataque.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Obj {
    char *vt;               /* 0x000 */
    char p4[0x17C];
    s32 f180;
} Obj;

typedef struct Self {
    char *vt;               /* 0x000 */
    char p4[0x48C];
    s32 f490;
    char p494[8];
    s32 f49C;
    char p4A0[0x34];
    s32 f4D4;
    char p4D8[0x2C];
    Obj *f504;
    Obj *f508;
} Self;

extern char D_003E7A18[], D_003E7A28[], D_003E7A40[], D_003E7870[], D_003E7880[];
extern f32 D_003FBC2C;
extern f32 D_003FBC30;
__asm__(".extern D_003FBC2C, 16");
extern u32 D_003F7278;

extern s32 FUN_002caf98(void *, const char *);
extern void FUN_002cb4d0(void *);
extern void FUN_002ca790(void *, s32, s32);
extern s32 FUN_002cb230(void *, const char *);
extern void FUN_002cb100(void *, const char *);
extern void FUN_002cb640(void *, V3 *, f32);
extern void FUN_002cc2f0(void *);
extern s32 FUN_002ddf80(void *);
extern s32 FUN_002cb710(f32);
extern void FUN_002da700(void *);
extern s32 lib_fixunssfsi(f32);
extern f32 sqrtf(f32);

static inline V3 *position(void *o)
{
    VE *e = (VE *)(*(char **)o + 8);

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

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

static inline void v3_norm(V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void play(Self *self, const char *name)
{
    if (!FUN_002cb230(self, name)) {
        FUN_002cb4d0(self);
        FUN_002cb100(self, name);
    }
}

#define OU ||
static inline void troca(Self *self, const char *n) { FUN_002cb4d0(self); FUN_002cb100(self, n); FUN_002ca790(self, 3, 0); }
static inline void stop(Self *self, const char *name)
{
    if (FUN_002cb230(self, D_003E7A28) || FUN_002cb230(self, D_003E7A40)) {
        FUN_002cb4d0(self);
        FUN_002cb100(self, name);
        FUN_002ca790(self, 3, 0);
    }
}

static inline void v3_scl(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_norm2(V3 *v) { f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z); v3_scl(v, s); }
static inline void v3_norm3(V3 *v) { v3_scl(v, invsqrt(v->x * v->x + v->y * v->y + v->z * v->z)); }
static inline void v3_norm4(V3 *v) { f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z); v3_mul(v, v, s); }
static inline V3 *v3_norm5(V3 *v) { f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z); v3_scl(v, s); return v; }
static inline V3 v3_normv(V3 *v) { v3_norm5(v); return *v; }
static inline V3 v3_normw(const V3 *a) { V3 r = *a; v3_norm5(&r); return r; }
static inline const s32 *min_ref(const s32 *a, const s32 *b) { return *b < *a ? b : a; }
static inline const s32 *max_ref(const s32 *a, const s32 *b) { return *a < *b ? b : a; }
static inline s32 s32_min(s32 a, s32 b, s32 *pa, s32 *pb) { *pa = a; *pb = b; return *min_ref(pa, pb); }
static inline s32 s32_max(s32 a, s32 b, s32 *pa, s32 *pb) { *pa = a; *pb = b; return *max_ref(pa, pb); }
static inline s32 ratio(s32 v, s32 m, s32 d) { return v * m / d; }

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline void vai(Self *s, V3 *g) { FUN_002cb640(s, g, 1000.0f); }
static inline void mira(Self *s, V3 *from, V3 *dir, V3 *g, V3 *st) { v3_mul(st, dir, 60.0f); v3_add(g, from, st); }
s32 FUN_002de670(Self *self)
{
    V3 d, dir, goal, step;

    if (self->f490 >= 2 && FUN_002caf98(self, D_003E7A18)) {
        FUN_002cb4d0(self);
        FUN_002ca790(self, 3, 0);
    }
    if (self->f508 && !self->f49C) {
        V3 *to = position(self->f508);
        V3 *from = position(self);
        f32 d2;
        f32 near, far;

        v3_sub(&d, to, from);
        {
            f32 r = 60.0f;

            far = D_003FBC2C + r;
            near = D_003FBC2C - r;
        }
        d2 = d.x * d.x + d.y * d.y;
        if (self->f4D4 ? d2 < far * far : d2 < near * near) {
            self->f4D4 = 1;
            if (D_003FBC30 * D_003FBC30 < d2)
                play(self, D_003E7A28);
            else
                play(self, D_003E7A40);
            v3_set(&dir, -d.x, -d.y, 0.0f);
            if (dir.x * dir.x + dir.y * dir.y == 0.0f) {
                v3_set(&goal, 1.0f, 0.0f, 0.0f);
                dir = goal;
            }
            goal = v3_normv(&dir);
            from = position(self);
            v3_mul(&step, &dir, 60.0f); v3_add(&goal, from, &step);
            FUN_002cb640(self, &goal, 1000.0f);
            return 0;
        }
        self->f4D4 = 0;
        if (FUN_002cb230(self, D_003E7A28) OU FUN_002cb230(self, D_003E7A40)) { FUN_002cb4d0(self); FUN_002cb100(self, D_003E7870); FUN_002ca790(self, 3, 0); }
    } else {
        if (FUN_002cb230(self, D_003E7A28) OU FUN_002cb230(self, D_003E7A40)) { FUN_002cb4d0(self); FUN_002cb100(self, D_003E7880); FUN_002ca790(self, 3, 0); }
    }
    FUN_002cc2f0(self);
    if (FUN_002ddf80(self))
        return 1;
    if (!self->f504) return 0; { s32 busy = self->f504->f180;

        if (busy == 0 && FUN_002cb710(2.0f)) {
            V3 *a = position(self);
            V3 *b = position(self->f504);
            f32 len;

            v3_sub(&d, a, b);
            len = sqrtf(d.x * d.x + d.y * d.y);
            if (len == 0.0f)
                len = 1.0f;
            {
                s32 fifty = 50; s32 t = ratio(self->f490, 50, 600);
                s32 m = *min_ref(&fifty, &t); s32 zero = 0; s32 v = (s32)((1.0f - len / 360.0f) * 50.0f);
                if (m + *max_ref(&zero, &v) > (s32)(rnd() % 100)) {

                    FUN_002da700(self);
                    return 1;
                }
            }
        }
    }
    return 0;
}
