/* FUN_001a09c8 (SmokeGen): solta uma baforada num ponto ao acaso, se houver lugar no anel. Nomes são
 * hipóteses. */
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

extern V3 FUN_00188d68(Self *);
extern f32 FUN_00188c88(Self *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

void FUN_001a09c8(Self *self)
{
    V3 v;
    V3 d;
    s32 i;
    s32 next;

    d = FUN_00188d68(self);
    v3_scale(&v, &d, self->radius);
    i = self->head;
    next = i + 1;
    if (next == 100)
        next = 0;
    if (next != self->tail) {
        Puff *p = &self->puffs[i];

        p->x = (s32)(v.x * 32.0f);
        p->y = (s32)(v.y * 32.0f);
        p->z = 0;
        p->vx = (s32)(self->spread * (FUN_00188c88(self) - 0.5f));
        p->vy = (s32)(self->spread * (FUN_00188c88(self) - 0.5f));
        self->head = next;
    }
}
