/* Monta a celula de efeito (indice, velocidade, cor inicial e variacao por passo). Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct {
    s32 cell;
    s32 index;
    s32 pad8;
    s32 mode;
    s32 step;
    s32 flags;
    union { s32 i; f32 f; } u0;
    s32 v0;
    f32 size;
    f32 speed;
    s32 u1;
    s32 v1;
    void *owner;
    f32 start;
    f32 color[4];
    f32 delta[4];
} Sprite;

extern s32 D_003A59E0[];

static inline s32 eq2(s32 a, s32 b) { return a == b; }
static inline s32 is3(Sprite *s) { return s->mode == 3; }
static inline s32 *imin(s32 *a, s32 *b) { return *b < *a ? b : a; }
static inline s32 *imax(s32 *a, s32 *b) { return *b < *a ? a : b; }
static inline s32 clamp(s32 *x, s32 lo, s32 hi) { return *imax(imin(x, &hi), &lo); }

void FUN_0018b2c0(Sprite *self, s32 r0, s32 g0, s32 b0, s32 a0, s32 r1, s32 g1, s32 b1, f32 from, f32 to,
                  f32 size, s32 a1, s32 step, s32 mode, s32 tile, s32 flags)
{
    f32 inv;

    from *= 100.0f;
    mode = clamp(&mode, 0, 3);
    self->mode = mode;
    size *= 1.0f / 256.0f;
    step = clamp(&step, 0, 3);
    to *= 100.0f;
    inv = 1.0f / (f32)D_003A59E0[step];
    self->size = size;
    self->flags = flags;
    self->cell = (step * 16 + mode * 64) >> 4;
    self->mode = mode;
    self->step = step;
    if (eq2(mode, 2)) {
        self->u0.f = size;
        self->speed = from * 0.01f;
    } else {
        s32 v = tile & 15;
        s32 u = tile >> 4;
        self->u0.i = (v * 32 + 1) << 4;
        self->v0 = (u * 32 + 1) << 4;
        self->u1 = (v * 32 + 31) << 4;
        self->v1 = (u * 32 + 31) << 4;
        self->speed = (to - from) * inv;
    }
    self->start = from;
    self->owner = self;
    if (is3(self)) {
        self->color[0] = r0;
        self->color[1] = g0;
        self->color[2] = b0;
        self->color[3] = a0;
    } else {
        self->color[0] = r0 + 8388608.0f;
        self->color[1] = g0 + 8388608.0f;
        self->color[2] = b0 + 8388608.0f;
        self->color[3] = a0 + 8388608.0f;
    }
    self->delta[0] = (r1 - r0) * inv;
    self->delta[1] = (g1 - g0) * inv;
    self->delta[2] = (b1 - b0) * inv;
    self->delta[3] = (a1 - a0) * inv;
}
