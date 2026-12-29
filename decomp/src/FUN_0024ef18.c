/* FUN_0024ef18 (irmã de FUN_00200198): desenha o raio carregado: duas luzes nas laterais da origem, feixes coloridos sorteados e
 * luzes ao longo do caminho até a primeira parede. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Beam {
    char p0[4];
    u32 seed;           /* 0x04 */
    char p8[8];
    void *o;            /* 0x10 */
    char p14[0x6C];
    s32 on;             /* 0x80 */
    V3 org;             /* 0x84 */
    char p90[0x6C];
    V3 ray;             /* 0xFC */
} Beam;

typedef s32 (*PFI)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }

extern s32 D_003FAC0C;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern float sqrtf(float);
extern s32 lib_fixunssfsi(f32);
extern s32 FUN_001c5090(V3 *, f32);
#ifdef __mips__
extern void face_sprite_add(V3, f32, f32, s32, s32, s32, s32, s32, s16, s32);
#else
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);
#endif
#ifdef __mips__
extern void FUN_0018c398(V3, V3, u8, u8, u8, u8, u8, u8, u8, u8, f32);
#else
extern void FUN_0018c398(BYREF(V3), BYREF(V3), f32, u8, u8, u8, u8, u8, u8, u8, u8);
#endif

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }
static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline s32 irand(Beam *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}

static inline f32 frand(Beam *r) { return irand(r) * (1.0f / 65536.0f); }

void SpellSGHeatVision_v5(Beam *self)
{
    V3 side;
    V3 dir;
    V3 t30;
    V3 t40;
    V3 t50;
    V3 t60;
    V3 t70;
    V3 t80;
    f32 len, k;
    s32 i;

    if (self->on <= 0)
        return;
    {
        s32 ang = o_yaw(self->o);
        f32 c = FUN_00142d50(ang);

        v3_set(&side, -c, FUN_00142c98(ang), 0.0f);
    }
    v3_add3(&dir, &self->org, &side);
#ifdef __mips__
    face_sprite_add(dir, 0.0f, 1689.6f, 196, 16, 8, 128, D_003FAC0C, 0, 0);
#else
    face_sprite_add(BYREF_ARG(dir), 0.0f, 1689.6f, 196, 16, 8, 128, D_003FAC0C, 0, 0);
#endif
    v3_sub3(&dir, &self->org, &side);
#ifdef __mips__
    face_sprite_add(dir, 0.0f, 1689.6f, 196, 16, 8, 128, D_003FAC0C, 0, 0);
#else
    face_sprite_add(BYREF_ARG(dir), 0.0f, 1689.6f, 196, 16, 8, 128, D_003FAC0C, 0, 0);
#endif
    len = v3_len(&self->ray);
    dir = self->ray;
    v3_norm(&t30, &dir);
    for (k = 1.0f; k > 0.0f; k -= 0.025f) {
        v3_mul(&t50, &dir, len);
        v3_mul(&t40, &t50, k);
        v3_add3(&t30, &self->org, &t40);
        if (!FUN_001c5090(&t30, 0.5f)) {
            v3_mul(&t60, &dir, len);
            v3_mul(&t40, &t60, k);
            dir = t40;
            break;
        }
    }
    for (i = 19; i >= 0; i--) {
        f32 f = (frand(self) - 0.5f) + 1.5f;
        s32 r, g, b, a;

        t50 = side;
        v3_mul(&t40, &t50, f);
        v3_add3(&t30, &self->org, &t40);
        t70 = side;
        v3_mul(&t50, &t70, f);
        v3_sub3(&t40, &self->org, &t50);
        r = (irand(self) & 0x3F) + 191;
        g = irand(self) & 0xF;
        b = irand(self) & 0xF;
        a = (u32)irand(self) % 15 + 15;
        v3_add3(&t50, &t30, &dir);
#ifdef __mips__
        FUN_0018c398(t30, t50, r, g, b, a, r, g, b, a, 10.0f);
#else
        FUN_0018c398(BYREF_ARG(t30), BYREF_ARG(t50), 10.0f, r, g, b, a, r, g, b, a);
#endif
        v3_add3(&t50, &t40, &dir);
#ifdef __mips__
        FUN_0018c398(t40, t50, r, g, b, a, r, g, b, a, 10.0f);
#else
        FUN_0018c398(BYREF_ARG(t40), BYREF_ARG(t50), 10.0f, r, g, b, a, r, g, b, a);
#endif
    }
    {
        s32 j;

        for (j = 5; j >= 0; j--) {
            f32 f = (frand(self) - 0.5f) * 0.1f + 1.0f;

            t50 = side;
            v3_mul(&t40, &t50, f);
            v3_add3(&t30, &self->org, &t40);
            t80 = side;
            v3_mul(&t50, &t80, f);
            v3_sub3(&t40, &self->org, &t50);
            v3_add3(&t50, &t30, &dir);
#ifdef __mips__
            FUN_0018c398(t30, t50, 255, 255, 255, 128, 255, 255, 255, 128, 10.0f);
#else
            FUN_0018c398(BYREF_ARG(t30), BYREF_ARG(t50), 10.0f, 255, 255, 255, 128, 255, 255, 255, 128);
#endif
            v3_add3(&t50, &t40, &dir);
#ifdef __mips__
            FUN_0018c398(t40, t50, 255, 255, 255, 128, 255, 255, 255, 128, 10.0f);
#else
            FUN_0018c398(BYREF_ARG(t40), BYREF_ARG(t50), 10.0f, 255, 255, 255, 128, 255, 255, 255, 128);
#endif
        }
    }
    {
        f32 dist, d;

        dist = v3_len(&dir);
        t30 = self->ray;
        v3_norm(&t40, &t30);
        for (d = 0.0f; d < dist; d += 10.0f) {
            v3_mul(&t50, &t30, d);
            v3_add3(&t40, &self->org, &t50);
#ifdef __mips__
            face_sprite_add(t40, 20.0f, 8000.0f, 200, 0, 0, 55, D_003FAC0C, 0, 6);
#else
            face_sprite_add(BYREF_ARG(t40), 20.0f, 8000.0f, 200, 0, 0, 55, D_003FAC0C, 0, 6);
#endif
        }
    }
}
