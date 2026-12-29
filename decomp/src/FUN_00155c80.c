/* FUN_00155c80: explosão de partículas em pos (-Os -G8). Clampa scale em 5; n = round(scale * 16) até 120
 * partículas (vetor de 120 Part na pilha, construtor FUN_00155c58); 44 faíscas em e3, n partículas simuladas
 * por 40 passos em e2, duas levas de (int)(2 * scale) + 2 em D_00573640 e e1; se !quiet, FUN_001a4640 com o
 * recurso FUN_00176f38(D_003F7470, D_003A54D8[0..2] conforme scale). Métodos do Vec3 do C++ como static inline.
 * A semente do LCG é campo de struct (Seed): com u32 escalar o escalonador põe a leitura de a.x antes da
 * semente no laço 1 e o laço 2 não relê o global. */
#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 pos; Vec3 vel; } Part;
typedef struct Emitter Emitter;

extern float sqrtf(float);
void *FUN_00155c58(Part *p);
void particle_add(Emitter *e, Vec3 *pos, Vec3 *vel, f32 age);
void *lump_get_entry(char *name, char *sub, s32 warn);
s32 FUN_001a4640(void *o, Vec3 *pos, f32 f);

typedef struct { u32 s; } Seed;
extern Seed D_003F7278;
extern Seed D_003F7280;
extern char D_003F7470[];
extern char *D_003A54D8[];
extern Emitter D_00573590;
extern Emitter D_005735E8;
extern Emitter D_00573640;
extern Emitter D_00573698;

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

static inline void VCopy(Vec3 *d, Vec3 *s)
{
    *d = *s;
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

static inline void RandVec2(Vec3 *v)
{
    do {
        v->x = 2.0f * Rand2f() - 1.0f;
        v->y = 2.0f * Rand2f() - 1.0f;
        v->z = 2.0f * Rand2f() - 1.0f;
    } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
}

static inline s32 *imin(s32 *a, s32 *b)
{
    return *b < *a ? b : a;
}

void FUN_00155c80(BYREF_PARAM(Vec3, pos), f32 scale, Emitter *e1, Emitter *e2, Emitter *e3, s32 quiet)
{ BYREF_LOCAL(Vec3, pos)
    Part arr[120];
    Vec3 a, b, c, d, e, f, g, h, i3;
    s32 n, max;

    if (!e1) e1 = &D_00573698;
    if (!e2) e2 = &D_005735E8;
    if (!e3) e3 = &D_00573590;
    if (scale > 5.0f) scale = 5.0f;

    {
        f32 x = scale * 0.5f * 32.0f;
        n = (s32)(x >= 0.0f ? x + 0.5f : x - 0.5f);
    }
    max = 120;
    n = *imin(&n, &max);

    {
        Part *p = arr;
        s32 c0 = 119;
        do {
            FUN_00155c58(p);
            c0--;
            p++;
        } while (c0 != -1);
    }

    {
        s32 i;
        for (i = 0; i < 44; i++) {
            f32 age;
            a.x = 0; a.y = 0; a.z = 0;
            b.x = 0; b.y = 0; b.z = 0;
            c.x = 0; c.y = 0; c.z = 0;
            RandVec1(&a);
            VScale(&a, &a, scale * 9.8f);
            b = a;
            Normalize(&b);
            VScale(&c, &b, scale * 2.06f);
            age = Rand1f() * 0.19f;
            VAdd(&a, &pos);
            particle_add(e3, &a, &c, age);
        }
    }

    {
        s32 i;
        for (i = 0; i < n; i++) {
            RandVec1(&arr[i].vel);
            VScale(&arr[i].vel, &arr[i].vel, scale * 1.89f);
            VCopy(&arr[i].pos, &pos);
        }
    }

    {
        s32 i, j;
        for (j = 0; j < 40; j++) {
            for (i = 0; i < n; i++) {
                VAdd(&arr[i].pos, &arr[i].vel);
                arr[i].vel.z -= 0.02f;
                a.x = 0; a.y = 0; a.z = 0;
                RandVec1(&a);
                VScale(&a, &a, scale * 1.24f);
                particle_add(e2, &arr[i].pos, &a, (f32)j / 40.0f);
            }
        }
    }

    a.x = 0; a.y = 0; a.z = 0;
    b.x = 0; b.y = 0; b.z = 0;
    {
        s32 i, m = (s32)(scale + scale) + 2;
        for (i = 0; i < m; i++) {
            f32 len;
            g.x = 0; g.y = 0; g.z = 0;
            RandVec2(&g);
            f = g;
            len = scale * 12.0f + Rand2f() * scale * 3.0f;
            VScale(&e, &f, len);
            VAdd3(&d, &pos, &e);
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
        s32 i, m = (s32)(scale + scale) + 2;
        for (i = 0; i < m; i++) {
            i3.x = 0; i3.y = 0; i3.z = 0;
            RandVec2(&i3);
            h = i3;
            VScale(&f, &h, 5.0f);
            VScale(&e, &f, scale);
            VAdd3(&d, &pos, &e);
            a = d;
            f.x = 0; f.y = 0; f.z = 0;
            RandVec2(&f);
            e = f;
            VScale(&d, &e, Rand2f() * 20.0f + 50.0f);
            b = d;
            if (b.z < 0.0f) b.z = -b.z;
            particle_add(e1, &a, &b, 0.0f);
        }
    }

    if (!quiet) {
        char *name = D_003A54D8[2];
        if (scale < 2.0f) name = D_003A54D8[0];
        else if (scale < 4.0f) name = D_003A54D8[1];
        FUN_001a4640(lump_get_entry(D_003F7470, name, 1), &pos, 1.0f);
    }
}
