#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern void particle_add(void *, V3 *, V3 *, f32);
extern char D_006CA548[];
extern char D_006CA5F8[];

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
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline f32 frange(f32 lo, f32 hi) { return lo + frand() * (hi - lo); }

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

/* Solta n pares de partículas espalhadas num quadrado de lado `size` em volta de `at`. */
void FUN_00297c30(V3 *at, s32 n, f32 size)
{
    V3 pos;
    V3 vel;
    s32 i;
    s32 j;
    f32 h = size * 0.5f;

    for (i = 0; i < n; i++) {
        pos = *at;
        pos.x += frange(-h, h);
        pos.y += frange(-h, h);
        for (j = 0; j < 2; j++) {
            randvec(&vel);
            v3_scale(&vel, 21.6f);
            vel.z += 1.633f;
            particle_add(D_006CA548, &pos, &vel, 0.0f);
            if (rnd() % 10 == 0) {
                v3_scale(&vel, 0.25f);
                particle_add(D_006CA5F8, &pos, &vel, 0.0f);
            }
        }
    }
}
