/* FUN_0027f2c0: monta uma matriz a partir de posicao e direcao e solta faiscas
 * em dois emissores, com desvios aleatorios. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct { f32 m[12]; } Mat34;
struct Rng { u32 seed; };

extern struct Rng D_003F7278;
extern s32 D_003F736C;
extern char D_006C7EC8[];
extern char D_006C7F20[];
extern s32 lib_fixunssfsi(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_001427d0(V3 *out, Mat34 *m, V3 *v);
extern void FUN_00143180(Mat34 *out, V3 *pos, V3 *dir, f32 scale);
extern void particle_add(char *who, V3 *pos, V3 *vel, f32 age);
extern void *lib_memset(void *p, s32 c, s32 n);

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

static inline void v3_mul(V3 *o, V3 *a, f32 k)
{
    v3_set(o, a->x * k, a->y * k, a->z * k);
}

static inline void v3_add(V3 *o, const V3 *a, V3 *b)
{
    v3_set(o, a->x + b->x, a->y + b->y, a->z + b->z);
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

static inline f32 randf(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.seed >> 16) * 0.0000152587890625f;
}

void ParademonProjectileEffect_v3(void *self, V3 *pos, V3 *dir)
{
    Mat34 m;
    s32 i;

    lib_memset(&m, 0, sizeof(m));
    {
        V3 vel = *pos;
        V3 up = *dir;
        V3 p;
        V3 a;
        V3 b;
        V3 r1;
        V3 c;
        V3 r2;

        FUN_00143180(&m, &vel, &up, 1.0f);
        {
            f32 x = FUN_00142c98(D_003F736C * 1000);
            f32 z = FUN_00142d50(D_003F736C * 1000);

            v3_set(&vel, x, 0.0f, z);
        }
        FUN_001427d0(&vel, &m, &vel);
        v3_scale(&vel, 15.0f);
        for (i = 1; i >= 0; i--) {
            {
                V3 *p1 = &r1;
                f32 s;
                f32 x = randf() * 2.0f - 1.0f;
                f32 y = randf() * 2.0f - 1.0f;
                f32 z = randf() * 2.0f - 1.0f;

                v3_set(&r1, x, y, z);
                s = invsqrt(r1.x * r1.x + r1.y * r1.y + r1.z * r1.z);
                v3_scale(p1, s);
                b = *p1;
            }
            v3_mul(&a, &b, 1.5f);
            v3_add(&p, pos, &a);
            particle_add(D_006C7EC8, &p, &vel, 0.0f);
            {
                V3 *p2 = &r2;
                f32 s;
                f32 x = randf() * 2.0f - 1.0f;
                f32 y = randf() * 2.0f - 1.0f;
                f32 z = randf() * 2.0f - 1.0f;

                v3_set(&r2, x, y, z);
                s = invsqrt(r2.x * r2.x + r2.y * r2.y + r2.z * r2.z);
                v3_scale(p2, s);
                c = *p2;
            }
            v3_mul(&b, &c, 2.5f);
            v3_add(&a, pos, &b);
            p = a;
            particle_add(D_006C7F20, &p, &vel, 0.0f);
        }
    }
}
