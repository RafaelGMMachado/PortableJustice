#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern void particle_add(void *, V3 *, V3 *, f32);

typedef struct Item { s32 on; void *h; char mtx[0x30]; } Item;
/* emissor (o mesmo objeto da FUN_001f7a00) */
typedef struct Emitter {
    /* 0x00 */ s32 count;
    char pad04[0x18];
    /* 0x1C */ Item items[5];
} Emitter;

extern char D_006C4498[];
extern char D_006C44F0[];
extern s32 lib_fixunssfsi(f32);
extern void FUN_00143180(void *, V3 *, V3 *, f32);
extern s32 FUN_0018af88(void *);
extern void *FUN_0018ac88(void);
extern void FUN_0018ad50(void *);
extern void FUN_0018adc8(void *, void *);
extern void FUN_0018ad88(void *);
extern V3 *FUN_001f8be0(V3 *out, Emitter *self, s32 i);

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

static inline void v3_mul(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union { f32 f; u32 u; s32 s; } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

static inline void v3_norm(V3 *out, V3 *v0)
{
    V3 *v = v0;
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline void link(void *o, const V3 *from, const V3 *dir)
{
    V3 x = *from, y = *dir;

    FUN_00143180(o, &x, &y, 1.0f);
}

static inline const s32 *imin(const s32 *a, const s32 *b) { return *b < *a ? b : a; }

static inline void start(Item *it)
{
    if (!FUN_0018af88(it->h)) {
        it->h = FUN_0018ac88();
        it->on = 1;
    }
    FUN_0018ad50(it->h);
    FUN_0018adc8(it->h, it->mtx);
}

/* Clarão e fagulha em cada ponto do emissor (no máximo 5). */
void FUN_001f81e8(Emitter *self)
{
    V3 slow, fast, pos, up;
    s32 i;
    s32 n;

    s32 max = 5;
    n = *imin(&self->count, &max);
    v3_set(&slow, 0.0f, 0.0f, 20.0f);
    v3_set(&fast, 0.0f, 0.0f, 40.0f);
    for (i = 0; i < n; i++) {
        FUN_001f8be0(&pos, self, i);
        v3_set(&up, 0.0f, 1.0f, 0.0f);
        link(self->items[i].mtx, &pos, &up);
        start(&self->items[i]);
        {
            V3 r;

            randdir(&r);
            v3_norm(&up, &r);
            v3_mul(&pos, &up, 2.0f);
            particle_add(D_006C4498, &pos, &slow, 0.0f);
            particle_add(D_006C44F0, &pos, &fast, 0.0f);
        }
        FUN_0018ad88(self->items[i].h);
    }
}
