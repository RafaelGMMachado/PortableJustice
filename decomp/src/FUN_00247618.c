/* FUN_00247618: emissor de partículas (-Os -G8). Molde de FUN_0020e6b0 e FUN_00231e30.
 * Para cada i < max(10, scale^3 * 8.373334 * 0.0001): sorteia posição e velocidade na esfera unitária
 * (LCG D_003F7278), emite uma partícula em D_006C6C70 e seis em D_00573698 (três com v, três com -v).
 * O que faz casar:
 *  - pos e dir são V3 por valor (cópia ldl/ldr/sdl/sdr no prólogo);
 *  - métodos do V3 como static inline com ponteiro de saída e um único temporário t reaproveitado;
 *  - a terceira amostra vai para r e é copiada para a (retorno por valor do C++ escrito à mão).
 */
#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    f32 x; /* 0x00 */
    f32 y; /* 0x04 */
    f32 z; /* 0x08 */
} V3;

typedef struct Emitter Emitter;

extern u32 D_003F7278;
extern Emitter D_00573698;
extern Emitter D_006C6C70;

void particle_add(Emitter *e, V3 *pos, V3 *vel, f32 age);

static inline f32 frand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278 >> 16) * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_rand(V3 *v)
{
    do {
        v->x = 2.0f * frand() - 1.0f;
        v->y = 2.0f * frand() - 1.0f;
        v->z = 2.0f * frand() - 1.0f;
    } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
}

static inline void v3_scale(V3 *v, f32 k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void v3_add(V3 *v, V3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static inline void v3_mul(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_neg(V3 *r, V3 *a)
{
    v3_set(r, -a->x, -a->y, -a->z);
}

void FUN_00247618(f32 scale, BYREF_PARAM(V3, pos), BYREF_PARAM(V3, dir))
{ BYREF_LOCAL(V3, pos) BYREF_LOCAL(V3, dir)
    V3 p;
    V3 v;
    V3 t;
    V3 a;
    V3 r;
    f32 n;
    f32 i;

    n = scale * scale * scale * 8.373334f * 0.0001f;
    v3_set(&p, 0.0f, 0.0f, 0.0f);
    v3_set(&v, 0.0f, 0.0f, 0.0f);
    if (n < 10.0f) {
        n = 10.0f;
    }
    for (i = 0.0f; i < n; i += 1.0f) {
        v3_rand(&p);
        v3_scale(&p, scale);
        v3_add(&p, &pos);
        v3_rand(&v);
        v3_scale(&v, 2.0f);
        particle_add(&D_006C6C70, &p, &v, 0.0f);
        v3_set(&r, 0.0f, 0.0f, 0.0f);
        v3_rand(&r);
        a = r;
        v3_mul(&t, &a, 10.0f);
        v3_add(&p, &t);
        v3_neg(&t, &dir);
        v3_add(&v, &t);
        v.z *= 5.0f;
        v3_scale(&v, 4.0f);
        particle_add(&D_00573698, &p, &v, 0.0f);
        particle_add(&D_00573698, &p, &v, 0.0f);
        particle_add(&D_00573698, &p, &v, 0.0f);
        v3_neg(&t, &v);
        v = t;
        particle_add(&D_00573698, &p, &v, 0.0f);
        particle_add(&D_00573698, &p, &v, 0.0f);
        particle_add(&D_00573698, &p, &v, 0.0f);
    }
}
