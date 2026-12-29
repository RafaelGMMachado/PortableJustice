/* FUN_0014ac50: desenha o rastro (lista circular de pontos relativos ao objeto) e o brilho do emissor
 * (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 index;
    void (*fn)(void);
} VEnt;

typedef struct Rec {
    s16 x, y, z;
    s16 pad[2];
} Rec;

typedef struct Self {
    VEnt *vt;                   /* 0x000 */
    char pad4[0x64];
    f32 grow;                   /* 0x068 */
    f32 life;                   /* 0x06C */
    f32 rate;                   /* 0x070 */
    f32 spread;                 /* 0x074 */
    char pad78;
    s8 hidden;                  /* 0x079 */
    s8 glow;                    /* 0x07A */
    s8 big;                     /* 0x07B */
    char pad7C[6];
    s16 count;                  /* 0x082 */
    s16 head;                   /* 0x084 */
    s16 tail;                   /* 0x086 */
    s32 fading;                 /* 0x088 */
    char pad8C[0x424];
    Rec *ring;                  /* 0x4B0 */
} Self;

typedef V3 *(*PosFn)(void *self);

asm(".extern D_003F736C, 16");
extern s32 D_003F736C;
asm(".extern D_003FAC0C, 16");
extern s32 D_003FAC0C;
asm(".extern D_003FAC20, 16");
extern s32 D_003FAC20;
extern void face_sprite_add(V3 *pos, f32 size, f32 depth, s32 r, s32 g, s32 b, s32 a, s32 tex, s16 angle, s32 mode);

static inline V3 *pos_of(Self *s)
{
    return ((PosFn)s->vt[1].fn)((char *)s + s->vt[1].delta);
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3add(V3 *out, V3 *a, V3 *b)
{
    v3set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline f32 fmin(f32 a, f32 b)
{
#ifdef __mips__
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a < b ? a : b;
#endif
}

static inline f32 lerp(f32 a, f32 b, f32 t)
{
    return a + (b - a) * t;
}

void StaticFire_v24(Self *self)
{
    s32 i = self->tail;
    V3 p;

    if (self->glow && self->fading && !self->hidden) {
        V3 off;
        V3 *q = pos_of(self);
        f32 depth = self->life * 59.0f + 12000.0f;

        v3set(&off, 0.0f, 0.0f, 12.0f);
        v3add(&p, q, &off);
        face_sprite_add(&p, 26.0f, depth * self->rate, 0xB9, 0x68, 0x51, 0x6E, D_003FAC0C, 0, 6);
    }
    while (i != self->head) {
        Rec *rec = &self->ring[i];
        f32 x, y;
        f32 size;
        f32 alpha;
        f32 r, g, b;
        s32 angle;

        x = pos_of(self)->x + rec->x * 0.0625f;
        y = pos_of(self)->y + rec->y * 0.0625f;
        v3set(&p, x, y, pos_of(self)->z + rec->z * 0.0625f);
        size = rec->z * self->grow;
        if (size > 1.0f)
            size = 1.0f;
        alpha = size;
        if (self->big) {
            size = alpha + alpha;
            if (size > 1.0f)
                size = 1.0f;
        }
        do {
        if (self->fading && self->glow) {
            f32 t;

            t = 1.0f - fmin(1.0f, rec->z * 0.0625f / (self->life * self->rate));
            r = lerp(size * -46.0f + 56.0f, 188.0f, t);
            g = lerp(size * -43.0f + 56.0f, 83.0f, t);
            b = lerp(size * -42.0f + 56.0f, 69.0f, t);
        } else {
            r = (size * -46.0f + 56.0f) * 0.5f;
            g = (size * -43.0f + 56.0f) * 0.5f;
            b = (size * -42.0f + 56.0f) * 0.5f;
        }
        } while (0);
        angle = (s32)((__PTRDIFF_TYPE__)self + D_003F736C) * 0xB3 % 0x10000;
        if (i & 1)
            angle = -angle;
        face_sprite_add(&p, 5.0f, (self->spread - 4800.0f) * size + 4800.0f, r, g, b, alpha * -171.0f + 171.0f, D_003FAC20, angle, 1);
        if (++i == self->count)
            i = 0;
    }
}
