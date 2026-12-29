/* FUN_001a05a8 (SmokeGen): um quadro: solta baforadas, sopra o vento e move o anel. Nomes são hipóteses. */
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

extern u32 FUN_00188c60(Self *);
extern void FUN_001a09c8(Self *);
extern void FUN_001a0ae0(Self *);

void FUN_001a05a8(Self *self)
{
    f32 limit;
    s32 i;

    if ((s32)FUN_00188c60(self) % self->rate == 0)
        FUN_001a09c8(self);
    if (self->gust > 0 && self->tick >= self->nextGust)
        FUN_001a0ae0(self);
    limit = (f32)(self->rise * 60) * self->life;
    i = self->tail;
    while (i != self->head) {
        Puff *p = &self->puffs[i];

        p->x += p->vx;
        p->y += p->vy;
        p->z += self->rise;
        if ((f32)p->z >= limit) {
            self->tail++;
            if (self->tail == 100)
                self->tail = 0;
        }
        i++;
        if (i == 100)
            i = 0;
    }
    self->tick++;
}
