#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern char D_006C8810[];
extern char D_006C8868[];
extern char D_006C8918[];
extern V3 D_004D5838;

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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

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

/* Rajada de particulas em volta de um ponto (nomes sao hipoteses). */
void RoboMissleEffect_v3(void *self, V3 *pos)
{
    V3 p, t, b, r1, r2;
    s32 i;

    for (i = 0; i < 6; i++) {
        rnd_ball(&b, &r1);
        v3_mul(&t, &b, 2.5f);
        v3_add(&p, pos, &t);
        rnd_ball(&b, &r2);
        v3_mul(&t, &b, 10.0f);
        particle_add(D_006C8810, &p, &t, 0.0f);
        particle_add(D_006C8868, pos, &D_004D5838, 0.0f);
    }
    for (i = 0; i < 0x14; i++) {
        rnd_ball(&b, &r1);
        v3_mul(&t, &b, 2.5f);
        v3_add(&p, pos, &t);
        rnd_ball(&b, &r1);
        v3_mul(&t, &b, 10.0f);
        particle_add(D_006C8918, &p, &t, 0.0f);
    }
}
