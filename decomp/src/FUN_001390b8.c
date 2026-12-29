/* Atualiza um efeito de 25 cores: enquanto o tempo de vida e longo, cada canal oscila entre
 * dois limites; no fim, apaga, e o objeto se destroi. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Color { f32 r, g, b; } Color;

typedef struct Self {
    u8 pad0[8];
    VEnt *vt;
    u8 padC[0x6C];
    Color color[25];   /* 0x078 */
    s32 up_r[25];      /* 0x1A4 */
    s32 up_g[25];      /* 0x208 */
    s32 up_b[25];      /* 0x26C */
    s32 life;          /* 0x2D0 */
} Self;

typedef void (*DeleteFn)(void *, s32);

static inline void destroy(Self *o) {
    if (o != 0) {
        VEnt *e = &o->vt[21];
        ((DeleteFn)e->fn)((char *)o + e->delta, 3);
    }
}

s32 LoogieStuckOnYouEffect_v2(Self *self) {
    s32 i;
    s32 fading;

    self->life--;
    fading = self->life < 30;
    for (i = 0; i < 25; i++) {
        if (fading) {
self->color[i].r -= 0.01f;
self->color[i].g -= 0.01f;
self->color[i].b -= 0.01f;
if (self->color[i].r < 0.0f)
 self->color[i].r = 0.0f;
if (self->color[i].g < 0.0f)
 self->color[i].g = 0.0f;
if (self->color[i].b < 0.0f)
 self->color[i].b = 0.0f;
        } else {
            if (self->up_r[i] == 0)
                self->color[i].r -= 0.006f;
            else
                self->color[i].r += 0.006f;
            if (self->up_g[i] == 0)
                self->color[i].g -= 0.008f;
            else
                self->color[i].g += 0.008f;
            if (self->up_b[i] == 0)
                self->color[i].b -= 0.01f;
            else
                self->color[i].b += 0.01f;
            if (self->color[i].r >= 0.55f || self->color[i].r <= 0.4f)
                self->up_r[i] ^= 1;
            if (self->color[i].g >= 0.75f || self->color[i].g <= 0.35f)
                self->up_g[i] ^= 1;
            if (self->color[i].b >= 0.65f || self->color[i].b <= 0.3f)
                self->up_b[i] ^= 1;
        }
    }
    if (self->life < 0) {
        destroy(self);
        return 0;
    }
    return 1;
}
