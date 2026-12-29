/* FUN_0028a958: jato de faiscas na direcao `dir` a partir de `pos`: 20 camadas cada vez
 * mais distantes, com menos particulas e menos espalhamento, e uma explosao na origem
 * (nomes sao hipoteses). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern char D_006C93C0[];
extern char D_006C9368[];

extern u32 lib_fixunssfsi(f32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void *FUN_0017b380(s32 size);
extern s32 LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);

static inline u32 rnd(void) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void) {
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_scale(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }

static inline void randdir(V3 *out) {
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

static inline void randvec(V3 *out) {
    v3_set(out, 0.0f, 0.0f, 0.0f);
    do {
        randdir(out);
    } while (out->x * out->x + out->y * out->y + out->z * out->z > 1.0f);
}

static inline f32 inv_sqrt(f32 x)
{
    union { f32 f; u32 u; } c;

    c.f = x;
    c.u = lib_fixunssfsi(1597358720.0f + (f32)c.u * -0.5f);
    return c.f;
}

static inline V3 v3_normalize(V3 *v)
{
    v3_scale(v, v, inv_sqrt(v->x * v->x + v->y * v->y + v->z * v->z));
    return *v;
}

void MachineGunEffect_v2(void *self, V3 *pos, V3 *pdir)
{
    V3 dir = *pdir;
    V3 q, p, off, t, r, t2, r2;
    f32 spread;
    f32 dist;
    f32 width;
    s32 count;
    s32 i;

    q = v3_normalize(&dir);
    count = 20;
    spread = 6.0f;
    dist = 0.0f;
    width = 2.0f;
    for (i = 0; i < 20; i++) {
        s32 j;

        for (j = 0; j < count; j++) {
            randvec(&r);
            t = r;
            v3_scale(&off, &t, spread);
            v3_add(&p, pos, &off);
            randvec(&r2);
            t2 = r2;
            v3_scale(&r, &t2, width);
            v3_add(&q, &p, &r);
            v3_scale(&p, &dir, dist);
            v3_add(&q, &q, &p);
            particle_add(D_006C93C0, &q, &dir, 0.0f);
            if (i < 2) {
                particle_add(D_006C9368, &q, &dir, 0.0f);
            }
        }
        dist += 3.5f;
        spread -= 0.9f;
        count -= 3;
    }
    {
        void *fx = FUN_0017b380(200);

        q = *pos;
        LightEffect_construct(fx, &q, 0, 0, 150.0f, 100.0f, 40.0f, -16.0f, 150.0f, 100.0f, 40.0f, 0.0f,
                     72.0f, 12.0f, 1.0f, 0.5f);
    }
}
