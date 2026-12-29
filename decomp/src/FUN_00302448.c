#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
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

typedef struct Mat34 { f32 m[4][3]; } Mat34;
typedef struct Fx { s32 own; s32 id; } Fx;
typedef struct Beam {
    char p0[0x14];
    Fx fx;
    Mat34 m;
    V3 pos;
    V3 dir;
} Beam;

extern char D_006CCF90[], D_006CCFE8[];
extern V3 D_004D5838;
extern void FUN_00143180(Mat34 *, BYREF(V3), BYREF(V3), f32);
extern s32 FUN_0018af88(s32);
extern s32 FUN_0018ac88(void);
extern void FUN_0018ad50(s32);
extern void FUN_0018ad88(s32);
extern void FUN_0018adc8(s32, Mat34 *);
extern void particle_add(char *, V3 *, V3 *, f32);

static inline void fx_make(Fx *f)
{
    if (!FUN_0018af88(f->id)) {
        f->id = FUN_0018ac88();
        f->own = 1;
    }
}

static inline void emit(char *e, V3 *p, V3 *v, f32 a) { particle_add(e, p, v, a); }
void FUN_00302448(Beam *self, s32 unused, V3 *dir, f32 len)
{
    V3 a;
    s32 p1;
    V3 b;
    s32 p2;
    V3 c;
    s32 p3;
    V3 d;
    s32 p4;
    V3 e;
    s32 p5;
    V3 g;
    s32 p6;
    s32 i, k;
    f32 t;
    Mat34 *m = &self->m;
    Fx *fx = &self->fx;

    v3_set(&a, 0.0f, 1.0f, 0.0f);
    b = self->pos;
    c = a;
    FUN_00143180(m, BYREF_ARG(b), BYREF_ARG(c), 1.0f);
    fx_make(fx);
    FUN_0018ad50(fx->id);
    FUN_0018adc8(fx->id, m);
    for (i = 39; i >= 0; i--) {
        f32 r = frnd() * 35.0f + 5.0f;

        d = *rand_dir(&e);
        v3_add(&b, &d, dir);
        v3_scale(&a, &b, r);
        particle_add(D_006CCF90, &D_004D5838, &a, 0.0f);
    }
    for (t = 0.0f; t < len * 1000.0f; t += 5.0f) {
        c = *rand_dir(&d);
        v3_scale(&b, &c, 10.0f);
        g = *dir;
        v3_scale(&d, &g, 10.0f);
        v3_add(&a, &b, &d);
        c = *dir;
        v3_scale(&b, &c, t);
        emit(D_006CCFE8, &b, &a, 0.0f);
    }
    FUN_0018ad88(fx->id);
    v3_add(&a, &self->pos, &self->dir);
    for (k = 39; k >= 0; k--) {
        f32 r = frnd() * 35.0f + 5.0f;

        d = *rand_dir(&e);
        v3_sub(&c, &d, dir);
        v3_scale(&b, &c, r);
        emit(D_006CCF90, &a, &b, 0.0f);
    }
}
