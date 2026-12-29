/* Emite `steps` passos de até 120 partículas em volta de `pos`: velocidade inicial aleatória na esfera
 * unitária * speed + vel; a cada passo integra, aplica a gravidade em z e emite. */
#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 pos; Vec3 vel; } Spark;
typedef struct Emitter Emitter;

/* Semente do LCG: campo de struct (objeto no C++), relida depois de cada escrita por ponteiro. */
extern struct { u32 s; } D_003F7278;

Spark *FUN_00155760(Spark *o);
void particle_add(Emitter *e, Vec3 *pos, Vec3 *vel, f32 age);

static inline s32 Rand1(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}

static inline f32 Rand1f(void) { return Rand1() * (1.0f / 65536.0f); }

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

/* Como inline (e nao `p[m].pos = pos` direto) o endereco sai de sp + m*24, como no original. */
static inline void VCopy(Vec3 *out, Vec3 *in) { *out = *in; }

static inline void VAdd(Vec3 *v, Vec3 *b)
{
    v->x += b->x;
    v->y += b->y;
    v->z += b->z;
}

static inline void VSet(Vec3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline const s32 *imin(const s32 *a, const s32 *b) { return *b < *a ? b : a; }

void FUN_00155788(BYREF_PARAM(Vec3, pos), Emitter *e, BYREF_PARAM(Vec3, vel), f32 speed)
{ BYREF_LOCAL(Vec3, pos) BYREF_LOCAL(Vec3, vel)
    Spark p[120];
    Vec3 v;
    s32 n;
    s32 max;
    s32 i;
    s32 j;

    if (speed > 5.0f)
        speed = 5.0f;
    {
        f32 x = speed * 0.5f * 32.0f;

        n = (s32)(x >= 0.0f ? x + 0.5f : x - 0.5f);
    }
    max = 120;
    n = *imin(&n, &max);
    {
        Spark *q = p;
        s32 k = 119;
        do {
            FUN_00155760(q++);
            k--;
        } while (k != -1);
    }
    {
        s32 m;
        for (m = 0; m < n; m++) {
            RandVec1(&p[m].vel);
            VScale(&p[m].vel, &p[m].vel, speed * 1.89f);
            VAdd(&p[m].vel, &vel);
            VCopy(&p[m].pos, &pos);
        }
    }
    for (j = 0; j < 30; j++) {
        for (i = 0; i < n; i++) {
            VAdd(&p[i].pos, &p[i].vel);
            p[i].vel.z -= 0.02f;
            VSet(&v, 0.0f, 0.0f, 0.0f);
            RandVec1(&v);
            VScale(&v, &v, speed * 1.24f);
            particle_add(e, &p[i].pos, &v, (f32)j / 30.0f);
        }
    }
}
