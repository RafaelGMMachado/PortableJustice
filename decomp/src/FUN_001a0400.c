/* FUN_001a0400 (SmokeGen): valores padrão da fumaça. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE {
    s16 d;
    s16 pad;
    void *f;
} VE;

/* Baforada: posição relativa e velocidade em 1/32 de unidade. */
typedef struct Puff {
    s16 x, y, z;
    s16 vx, vy;
} Puff;

/* SmokeGen: gerador de fumaça com um anel de 100 baforadas. */
typedef struct Self {
    VE *vt;             /* 0x000 */
    char p4[0x54];
    s32 tex;            /* 0x058 */
    Puff puffs[100];    /* 0x05C */
    s16 tail;           /* 0x444 */
    s16 head;           /* 0x446 */
    s32 r0, g0, b0, a0; /* 0x448: cor inicial */
    s32 r1, g1, b1, a1; /* 0x458: cor final */
    s32 size0, size1;   /* 0x468 */
    s32 rise;           /* 0x470 */
    s32 spread;         /* 0x474 */
    s32 wind;           /* 0x478 */
    s16 rate;           /* 0x47C */
    s16 spin;           /* 0x47E */
    f32 life;           /* 0x480: segundos */
    f32 radius;         /* 0x484 */
    f32 height;         /* 0x488 */
    s32 gust;           /* 0x48C */
    s32 nextGust;       /* 0x490 */
    s32 tick;           /* 0x494 */
} Self;

typedef struct Tex { s32 id; } Tex;

extern Tex D_003FAA5C, D_003FAC0C, D_003FAC10, D_003FAC14, D_003FAC18, D_003FAC1C, D_003FAC20, D_003FAC24;

void FUN_001a0400(Self *self)
{
    s16 spin;
    s16 rate;

    self->r0 = 10;
    self->g0 = 10;
    self->b0 = 10;
    self->a0 = 196;
    self->r1 = 10;
    self->g1 = 10;
    self->b1 = 10;
    self->a1 = 0;
    spin = 133;
    rate = 12;
    self->life = 12.0f;
    self->radius = 7.5f;
    self->height = -19.0f;
    self->size0 = 1230;
    self->size1 = 19260;
    self->rate = rate;
    self->rise = 10;
    self->spread = 2;
    self->wind = 2;
    self->spin = spin;
    self->gust = 31;
    {
        s32 tex[8] = { D_003FAA5C.id, D_003FAC0C.id, D_003FAC10.id, D_003FAC14.id, D_003FAC18.id, D_003FAC1C.id, D_003FAC20.id, D_003FAC24.id };

        self->tex = tex[7];
    }
}
