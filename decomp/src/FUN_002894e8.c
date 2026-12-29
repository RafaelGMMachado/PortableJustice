/* FUN_002894e8: impacto em `at` virado para `dir`: jatos na direcao, um anel de faiscas em volta
 * do eixo, um clarao e uma onda (nomes sao hipoteses). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;

extern u32 D_003F7278;
extern V3 D_004D5838;
extern char D_006C9100[];
extern char D_006C91B0[];
extern s32 D_003FAA5C;

extern u32 lib_fixunssfsi(f32);
extern void lib_memset(void *dst, s32 value, s32 size); /* memset */
extern void FUN_00155788(V3 *pos, char *emitter, V3 *vel, f32 speed);
extern void FUN_00143180(Mat34 *out, V3 *pos, V3 *dir, f32 scale);
extern f32 FUN_00142c98(s32 angle);
extern f32 FUN_00142d50(s32 angle);
extern void FUN_001427d0(V3 *out, Mat34 *m, V3 *in);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void face_sprite_add(V3 *pos, f32 size, f32 depth, s32 r, s32 g, s32 b, s32 a, s32 tex, s32 angle, s32 mode);
extern void *FUN_0017b380(s32 size);
extern s32 LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_mul(V3 *r, const V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

static inline void randvec(V3 *out)
{
    v3_set(out, 0.0f, 0.0f, 0.0f);
    do {
        randdir(out);
    } while (out->x * out->x + out->y * out->y + out->z * out->z > 1.0f);
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 inv_sqrt(f32 x)
{
    union { f32 f; u32 u; } c;

    c.f = x;
    c.u = lib_fixunssfsi(1597358720.0f + (f32)c.u * -0.5f);
    return c.f;
}

static inline V3 v3_normalize(V3 *v)
{
    v3_mul(v, v, inv_sqrt(v->x * v->x + v->y * v->y + v->z * v->z));
    return *v;
}

static inline void mat_clear(Mat34 *m) { lib_memset(m, 0, sizeof(*m)); }
void SpaceCannonParticleEffect_v2(void *self, V3 *at, V3 *dir)
{
    V3 v = *dir;
    V3 q;
    V3 a;
    V3 *p = &v;

    q = v3_normalize(p);
    q = *at;
    v3_mul(&a, &v, 5.0f);
    FUN_00155788(&q, D_006C9100, &a, 2.25f);
    q = *at;
    FUN_00155788(&q, D_006C9100, &D_004D5838, 1.0f);
    {
    Mat34 m;
    V3 d;
    V3 r;
    V3 s;
    V3 t;
    V3 u;
    s32 angle;

    mat_clear(&m);
    q = *at;
    FUN_00143180(&m, &q, p, 1.0f);
    v3_set(&q, 0.0f, 0.0f, 0.0f);
    for (angle = 0; angle < 0xFFFE; angle += 0xFA0) {
        v3_set(&d, FUN_00142c98(angle), 0.0f, FUN_00142d50(angle));
        FUN_001427d0(&d, &m, &d);
        randvec(&u);
        t = u;
        v3_mul(&s, &t, 4.0f);
        v3_add(&r, at, &s);
        q = r;
        v3_mul(&s, &v, 80.0f);
        v3_mul(&t, &d, 8.0f);
        v3_add(&r, &s, &t);
        d = r;
        particle_add(D_006C91B0, &q, &d, 0.0f);
    }
    d = *at;
    face_sprite_add(&d, 1000.0f, 55000.0f, 146, 75, 75, 200, D_003FAA5C, 0, 2);
    {
        void *fx = FUN_0017b380(200);

        d = *at;
        LightEffect_construct(fx, &d, 0, 0, 75.0f, 75.0f, 200.0f, -16.0f, 75.0f, 75.0f, 200.0f, 0.0f,
                     150.0f, 20.0f, 1.0f, 0.5f);
    }
    }
}
