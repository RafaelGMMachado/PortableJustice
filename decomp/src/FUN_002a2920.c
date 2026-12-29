/* Acompanha a altura dos quatro efeitos do objeto e solta particulas ao longo do feixe.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct {
    u8 pad0[0x1C];
    f32 top;
    u8 pad20[8];
    f32 base;
    u8 pad2C[8];
    f32 bottom;
} Fx;
typedef struct {
    struct VEnt *vt;
    u8 pad4[0x54];
    f32 height;
    f32 size;
    u8 pad60[0x7C - 0x60];
    Fx *fx[4];
} Self;

extern s32 D_003FAC0C;
extern void FUN_002a2058(Fx *);
extern void face_sprite_add(V3 *v, f32 f10, f32 scale, s32 b14, s32 b15, s32 b16, s32 x, s32 i18, s32 h1C, s32 h1E);

typedef V3 *(*PosFn)(void *);
#define POS(o) (((PosFn)(o)->vt[1].fn)((char *)(o) + (o)->vt[1].delta))

void DarkseidFireTower_v24(Self *self)
{
    s32 i;
    s32 j;
    s32 size;
    f32 len;
    f32 t;

    for (i = 0; i < 4; i++) {
        self->fx[i]->top = POS(self)->z + self->height;
        self->fx[i]->base = POS(self)->z + self->height;
    }
    for (j = 0; j < 4; j++)
        FUN_002a2058(self->fx[j]);

    size = (s32)(self->size * 76.0f);
    len = self->fx[0]->top - self->fx[0]->bottom;
    for (t = 0.0f; t < 0.85f; t += 0.25f) {
        V3 v = *POS(self);

        v.z = self->fx[0]->top - len * t;
        face_sprite_add(&v, 40.0f, 70000.0f, 200, 100, 50, size, D_003FAC0C, 0, 6);
    }
}
