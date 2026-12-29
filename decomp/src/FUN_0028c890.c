/* FUN_0028c890: solta uma particula em posicao sorteada em volta de `at`, levada pela velocidade do emissor
 * (hipotese). Irmas: FUN_00288e70, FUN_00297f10. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    char pad0[0x14];
    s32 amount;                 /* 0x14 */
    char pad18[0xC];
    V3 vel;                     /* 0x24 */
} Self;

extern u32 D_003F7278;
extern char D_006C9628[];
extern char D_006C9680[];
extern char D_006C96D8[];
extern void particle_add(void *, V3 *, V3 *, f32);
extern f32 sqrtf(f32);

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

static inline void v3scale(V3 *out, V3 *a, f32 k)
{
    v3set(out, a->x * k, a->y * k, a->z * k);
}

static inline void v3sum(V3 *out, V3 *a, V3 *b)
{
    v3set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline f32 absf(f32 x)
{
#ifdef __mips__
    f32 r;
    asm("abs.s %0,%0" : "=f"(r) : "0"(x));
    return r;
#else
    return __builtin_fabsf(x);
#endif
}

static inline void v3sub(V3 *out, V3 *a, V3 *b)
{
    v3set(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

void FUN_0028c890(Self *self, V3 *at)
{
    V3 dir;
    V3 pos;
    V3 off;
    V3 step;
    V3 off2;
    V3 t;
    f32 radius;
    f32 scale;
    u16 kind;

    randvec(&step);
    off = step;
    v3scale(&pos, &off, 8.0f);
    v3sum(&dir, &self->vel, &pos);
    v3sub(&pos, &dir, &self->vel);
    radius = absf(sqrtf(pos.x * pos.x + pos.y * pos.y));
    scale = (f32)self->amount / 20.0f;
    randvec(&t);
    off2 = t;
    v3scale(&off, &off2, radius);
    v3sum(&pos, at, &off);
    v3scale(&step, &self->vel, scale);
    v3scale(&off, &step, frand() * 5.0f);
    v3sum(&pos, &pos, &off);
    kind = rnd() % 3;
    if (kind == 0)
        particle_add(D_006C9628, &pos, &dir, 0.0f);
    else if (kind == 1)
        particle_add(D_006C9680, &pos, &dir, 0.0f);
    else
        particle_add(D_006C96D8, &pos, &dir, 0.0f);
}
