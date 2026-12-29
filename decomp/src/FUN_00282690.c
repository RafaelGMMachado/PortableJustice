/* FUN_00282690: efeito de partículas em pos (-Os -G8). Molde da família FUN_002804f8 / FUN_002970f0.
 * Três levas: 20 faíscas em D_006C8188 (semente D_003F7278), (int)(scale * 3) + 2 em D_00573640 e
 * (int)(scale * 5) + 2 em D_006C81E0 (semente D_003F7280), com scale = 1.25. Métodos do Vec3 do C++ como
 * static inline (mesma forma da FUN_00155c80).
 * O que fez casar:
 *  - scale é variável, atribuída depois de zerar a, b e c (o $f22 é carregado depois dos sw zero);
 *  - no laço 1, VAdd(&a, pos) vem antes do sorteio de age (senão o store da semente sai cedo);
 *  - semente do LCG como campo de struct (Seed).
 * 0 diferenças na bancada (599/599); falta o build. */
#include "../include/function_names.h"
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    f32 x;              /* 0x00 */
    f32 y;              /* 0x04 */
    f32 z;              /* 0x08 */
} Vec3;

typedef struct Emitter Emitter;

extern float sqrtf(float);
void particle_add(Emitter *e, Vec3 *pos, Vec3 *vel, f32 age);

typedef struct { u32 s; } Seed;
extern Seed D_003F7278;
extern Seed D_003F7280;
extern Emitter D_00573640;
extern Emitter D_006C8188;
extern Emitter D_006C81E0;

static inline s32 Rand1(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}

static inline f32 Rand1f(void)
{
    return Rand1() * (1.0f / 65536.0f);
}

static inline s32 Rand2(void)
{
    D_003F7280.s = D_003F7280.s * 0x19660D + 0x3C6EF35F;
    return D_003F7280.s >> 16;
}

static inline f32 Rand2f(void)
{
    return Rand2() * (1.0f / 65536.0f);
}

static inline void RandVec1(Vec3 *v)
{
    do {
        v->x = 2.0f * Rand1f() - 1.0f;
        v->y = 2.0f * Rand1f() - 1.0f;
        v->z = 2.0f * Rand1f() - 1.0f;
    } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
}

static inline void RandVec2(Vec3 *v)
{
    do {
        v->x = 2.0f * Rand2f() - 1.0f;
        v->y = 2.0f * Rand2f() - 1.0f;
        v->z = 2.0f * Rand2f() - 1.0f;
    } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
}

static inline void VScale(Vec3 *out, Vec3 *in, f32 k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static inline void VSet(Vec3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void VAdd3(Vec3 *out, Vec3 *a, Vec3 *b)
{
    VSet(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void Normalize(Vec3 *v)
{
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static inline void VAdd(Vec3 *dst, Vec3 *src)
{
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

void WatchTowerMissile_v5(void *self, Vec3 *pos)
{
    Vec3 a, b, c, d, e, f, g, h, i3;
    f32 scale;

    a.x = 0; a.y = 0; a.z = 0;
    b.x = 0; b.y = 0; b.z = 0;
    c.x = 0; c.y = 0; c.z = 0;
    scale = 1.25f;
    {
        s32 i;
        for (i = 0; i < 20; i++) {
            f32 age;
            RandVec1(&a);
            VScale(&a, &a, scale * 9.8f);
            b = a;
            Normalize(&b);
            VScale(&c, &b, scale * 2.06f);
            VAdd(&a, pos);
            age = Rand1f() * 0.19f;
            particle_add(&D_006C8188, &a, &c, age);
        }
    }

    {
        s32 i;
        s32 m = (s32)(scale * 3.0f) + 2;
        for (i = 0; i < m; i++) {
            f32 len;
            g.x = 0; g.y = 0; g.z = 0;
            RandVec2(&g);
            f = g;
            len = scale * 12.0f + Rand2f() * scale * 3.0f;
            VScale(&e, &f, len);
            VAdd3(&d, pos, &e);
            a = d;
            f.x = 0; f.y = 0; f.z = 0;
            a.z += Rand2f() * 24.0f + 36.0f;
            RandVec2(&f);
            e = f;
            VScale(&d, &e, scale * 3.0f);
            b = d;
            if (b.z < 0.0f) b.z = -b.z;
            particle_add(&D_00573640, &a, &b, 0.0f);
        }
    }

    {
        s32 i;
        s32 m = (s32)(scale * 5.0f) + 2;
        for (i = 0; i < m; i++) {
            i3.x = 0; i3.y = 0; i3.z = 0;
            RandVec2(&i3);
            h = i3;
            VScale(&f, &h, 5.0f);
            VScale(&e, &f, scale);
            VAdd3(&d, pos, &e);
            a = d;
            f.x = 0; f.y = 0; f.z = 0;
            RandVec2(&f);
            e = f;
            VScale(&d, &e, Rand2f() * 20.0f + 30.0f);
            b = d;
            if (b.z < 0.0f) b.z = -b.z;
            particle_add(&D_006C81E0, &a, &b, 0.0f);
        }
    }
}
