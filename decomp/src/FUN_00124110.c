/* FUN_00124110: EffectPowSprite, atualização e desenho por quadro. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    s16 d;
    s16 i;
    void *f;
} VEnt;
typedef struct V3 {
    f32 x, y, z;
} V3;
/* EffectPowSprite: figura que cresce, gira e muda de cor entre dois valores. */
typedef struct PowSprite {
    s32 f0;
    s32 owner;   /* 0x04 */
    VEnt *vt;    /* 0x08 */
    s32 tex;     /* 0x0C */
    V3 pos;      /* 0x10 */
    f32 size0;   /* 0x1C: tamanho no começo, */
    f32 size1;   /* 0x20: em um terço */
    f32 size2;   /* 0x24: e no fim */
    s32 angle0;  /* 0x28 */
    s32 angle1;  /* 0x2C */
    u32 color0;  /* 0x30: RGBA */
    u32 color1;  /* 0x34 */
    s32 age;     /* 0x38 */
    s32 life;    /* 0x3C */
} PowSprite;

extern void face_sprite_add(V3 *p, f32 z, f32 size, s32 r, s32 g, s32 b, s32 a, s32 tex, s16 angle, s32 kind);

static inline f32 lerp(f32 a, f32 b, f32 t)
{
    return a + (b - a) * t;
}

static inline s32 lerp_u(u32 a, u32 b, f32 t)
{
    return (f32)a + ((f32)b - (f32)a) * t;
}

static inline f32 fraction(f32 a, f32 b, f32 x)
{
    return x / (b - a);
}

static inline void destroy(PowSprite *self)
{
    if (self) {
        VEnt *e = &self->vt[21];
        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

#define CHAN(c, k) (((c) >> (k)) & 0xFF)

s32 EffectPowSprite_v2(PowSprite *self)
{
    f32 t = fraction(0.0f, self->life, self->age);
    f32 size;
    s32 angle;
    s32 r, g, b, a;
    V3 pos;

    if (t < 0.3333f) {
        size = lerp(self->size0, self->size1, t / 0.3333f);
    } else {
        size = lerp(self->size1, self->size2, (t - 0.3333f) / 0.6667f);
    }
    angle = (s32)lerp(self->angle0, self->angle1, t);
    r = lerp_u(CHAN(self->color0, 0), CHAN(self->color1, 0), t);
    g = lerp_u(CHAN(self->color0, 8), CHAN(self->color1, 8), t);
    b = lerp_u(CHAN(self->color0, 16), CHAN(self->color1, 16), t);
    a = lerp_u(CHAN(self->color0, 24), CHAN(self->color1, 24), t);
    a = (s32)(a * 2.0f * __builtin_fabsf(t - 0.5f));
    pos = self->pos;
    face_sprite_add(&pos, 100.0f, size, r, g, b, a, self->tex, angle, 0);
    if (++self->age > self->life) {
        destroy(self);
    }
    return 1;
}
