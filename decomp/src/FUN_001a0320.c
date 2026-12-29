/* FUN_001a0320: construtor de SmokeGen (base FUN_00188550); simula o tempo de vida inteiro para já nascer
 * com fumaça. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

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

extern VE D_003B7258[];
extern void GameObject_construct_00188550(Self *, void *, V3 *, s32);
extern void FUN_001a0400(Self *);
extern void FUN_001a05a8(Self *);
extern s64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, s64);
extern void FUN_00181ce8(Self *);

Self *SmokeGen_construct(Self *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    s32 n;
    s32 i;

    GameObject_construct_00188550(self, 0, &pos, 0);
    self->vt = D_003B7258;
    self->nextGust = 0;
    self->tick = 0;
    FUN_001a0400(self);
    self->head = 0;
    self->tail = 0;
    n = (s32)(self->life * 60.0f);
    for (i = 0; i < n; i++)
        FUN_001a05a8(self);
    FUN_00188fd0(self, actor_get_flags(self) | 0x04040200);
    FUN_00181ce8(self);
    return self;
}
