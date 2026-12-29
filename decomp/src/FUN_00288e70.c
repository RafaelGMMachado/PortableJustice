/* FUN_00288e70: emite 50 pares de partículas (D_006C8EF0 e D_006C8F48) em posições aleatórias em volta de
 * `at` (deslocamento de até 3), com velocidade aleatória de até 40. Irmã: FUN_00288898.
 * O que fez casar: o primeiro vetor aleatório zera a saída a cada volta (randvec) e é copiado antes de ser
 * escalado no lugar; a soma volta para o mesmo slot (t); o segundo é sorteado direto em `vel` (randdir,
 * sem zerar). Locais no nível da função: pos sp+0, vel sp+0x10, off sp+0x20, t sp+0x30. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern char D_006C8EF0[];
extern char D_006C8F48[];
extern void particle_add(void *, V3 *, V3 *, f32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* sorteia um vetor na esfera unitária */
static inline void randdir(V3 *out)
{
    do {
        out->x = 2.0f * frand() - 1.0f;
        out->y = 2.0f * frand() - 1.0f;
        out->z = 2.0f * frand() - 1.0f;
    } while (out->x * out->x + out->y * out->y + out->z * out->z > 1.0f);
}

static inline void randvec(V3 *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    randdir(out);
}

static inline void v3mul(V3 *v, f32 k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void v3sum(V3 *out, V3 *a, V3 *b)
{
    v3set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

void RobotBlastRedProjectileEffect_v5(void *self, V3 *at)
{
    V3 pos;
    V3 vel;
    V3 off;
    V3 t;
    s32 i;

    v3set(&pos, 0.0f, 0.0f, 0.0f);
    v3set(&vel, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < 50; i++) {
        randvec(&t);
        off = t;
        v3mul(&off, 3.0f);
        v3sum(&t, at, &off);
        pos = t;
        randdir(&vel);
        v3mul(&vel, 40.0f);
        particle_add(D_006C8EF0, &pos, &vel, 0.0f);
        particle_add(D_006C8F48, &pos, &vel, 0.0f);
    }
}
