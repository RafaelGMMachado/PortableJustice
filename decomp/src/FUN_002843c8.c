/* FUN_002843c8: dispara uma vez a rajada de 50 particulas de um efeito. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Fx {
    void *owner;        /* 0x00 */
    char p4[0x10];
    s32 done;           /* 0x14 */
} Fx;

extern u32 D_003F7278;
extern char D_003E4548[];
extern char D_006C8760[];

extern s32 lib_fixunssfsi(f32);
extern void *FUN_00294700(void);
extern void FUN_00294ec8(void *, void *, V3 *, V3 *, s32, void *);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline f32 v3_len2(V3 *v) { return v->x * v->x + v->y * v->y + v->z * v->z; }

static inline V3 v3_normalize(V3 *v)
{
    f32 sum = v->x * v->x + v->y * v->y + v->z * v->z;
    u32 bits = *(u32 *)&sum;
    f32 var = (f32)bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    f32 sc = *(f32 *)&k;
    v->x = v->x * sc;
    v->y = v->y * sc;
    v->z = v->z * sc;
    return *v;
}

static inline void v3_mul(V3 *r, V3 *v, f32 s) { v3_set(r, v->x * s, v->y * s, v->z * s); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void v3_scale(V3 *v, f32 s)
{
    v->x = v->x * s;
    v->y = v->y * s;
    v->z = v->z * s;
}

static inline f32 frand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278 >> 16) * 0.0000152587890625f;
}

static inline void rnd_ball(V3 *r)
{
    v3_set(r, 0.0f, 0.0f, 0.0f);
    do {
        r->x = frand() * 2.0f - 1.0f;
        r->y = frand() * 2.0f - 1.0f;
        r->z = frand() * 2.0f - 1.0f;
    } while (v3_len2(r) > 1.0f);
}

void StickyLoogieEffect_v5(Fx *self, V3 *pos, V3 *dir)
{
    V3 d;
    V3 p;
    V3 v;
    V3 r;
    V3 a;
    V3 b;
    s32 i;

    if (self->done != 0)
        return;
    d = *dir;
    p = v3_normalize(&d);
    FUN_00294ec8(FUN_00294700(), self->owner, pos, &d, 0x18, D_003E4548);
    self->done = 1;
    for (i = 0x31; i >= 0; i--) {
        rnd_ball(&a);
        r = a;
        v3_mul(&v, &r, 5.0f);
        v3_add(&p, pos, &v);
        rnd_ball(&b);
        r = b;
        v = v3_normalize(&r);
        v3_scale(&v, 35.0f);
        particle_add(D_006C8760, &p, &v, 0.0f);
    }
}
