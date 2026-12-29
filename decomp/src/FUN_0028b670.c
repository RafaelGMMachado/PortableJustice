/* FUN_0028b670: rajada de particulas entre o objeto e o ponto pos, na direcao dir.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    void *owner;            /* 0x00 */
    char p4[0x10];
    s32 f14;
    V3 pos;                 /* 0x18 */
} Self;

extern u32 D_003F7278;
extern char D_006C94C8[];
extern char D_006C9520[];
extern s32 lib_fixunssfsi(f32);
extern f32 sqrtf(f32);
extern void FUN_00188d68(V3 *, void *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_0018c398(V3 *, V3 *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline f32 v3_len2(const V3 *v) { return v->x * v->x + v->y * v->y + v->z * v->z; }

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

static inline V3 *v3_norm(V3 *v)
{
    f32 s = invsqrt(v3_len2(v));

    v->x *= s;
    v->y *= s;
    v->z *= s;
    return v;
}

static inline void rnd_ball(V3 *out, V3 *r)
{
    r->x = 0.0f;
    r->y = 0.0f;
    r->z = 0.0f;
    do {
        r->x = 2.0f * frand() - 1.0f;
        r->y = 2.0f * frand() - 1.0f;
        r->z = 2.0f * frand() - 1.0f;
    } while (r->x * r->x + r->y * r->y + r->z * r->z > 1.0f);
    *out = *r;
}

static inline f32 FMin(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

void PsychicPulseEffect_v3(Self *self, V3 *pos, V3 *dir)
{
    V3 v, vel, t, b, p, a, c, e, g;
    f32 len;
    f32 k;
    s32 i, j, m;
    s32 step;

    { V3 *q = &self->pos; f32 qx, qy, qz, px, py, pz;
qx = q->x;
qy = q->y;
qz = q->z;
px = pos->x;
py = pos->y;
pz = pos->z;
v.x = qx - px;
v.y = qy - py;
v.z = qz - pz;
    }
    len = sqrtf(v3_len2(&v));
    v = *dir;
    k = FMin(12.0f, len);
    vel = *v3_norm(&v);
    v3_mul(&vel, dir, 0.016666668f);

    for (i = 0; i < 10; i++) {
        FUN_00188d68(&b, self->owner);
        v3_mul(&t, &b, 12.0f);
        v3_mul(&a, &v, k);
        v3_sub(&p, pos, &a);
        v3_add(&b, &p, &t);
        c = *pos;
        FUN_0018c398(&b, &c, 1.0f, 0x40, 0, 0xFF, 0xFF, 0x40, 0, 0xFF, 0xFF);
    }
    for (j = 0; j < 10; j++) {
        v3_set(&t, 0.0f, 0.0f, 0.0f);
        v3_set(&b, 0.0f, 0.0f, 0.0f);
        FUN_00188d68(&g, self->owner);
        v3_mul(&e, &g, 5.0f);
        v3_add(&p, pos, &e);
        t = p;
        FUN_00188d68(&c, self->owner);
        v3_mul(&a, &c, 5.0f);
        v3_add(&p, &vel, &a);
        b = p;
        particle_add(D_006C94C8, &t, &b, 0.0f);
    }
    step = (0xF - self->f14 * 2) * 0x3E8;
    for (j = 0; j < 0xFFFE; j += step) {
        v3_set(&b, FUN_00142c98(j), FUN_00142d50(j), 0.0f);
        v3_set(&t, b.x * 25.0f, b.y * 25.0f, b.z);
        rnd_ball(&a, &c);
        v3_mul(&p, &a, 4.0f);
        v3_add(&b, pos, &p);
        particle_add(D_006C9520, &b, &t, 0.05f);
    }
}
