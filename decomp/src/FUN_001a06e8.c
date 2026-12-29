/* FUN_001a06e8 (SmokeGen): desenha as baforadas, com cor e tamanho interpolados pela altura. Nomes são
 * hipóteses. */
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

extern s32 FUN_00162a20(V3 *, f32);
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);

static inline V3 *get_pos(Self *o)
{
    VE *e = &o->vt[1];
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline f32 mix(s32 a, s32 b, f32 t)
{
    return a + (b - a) * t;
}

void SmokeGen_v24(Self *self)
{
    V3 c = *get_pos(self);

    if (FUN_00162a20(&c, 750.0f)) {
        V3 p;
        f32 limit;
        s32 i;

        v3_zero(&p);
        limit = (f32)(self->rise * 60) * self->life;
        i = self->tail;
        while (i != self->head) {
            Puff *q = &self->puffs[i];
            f32 t;
            s16 rot;
            s32 r, g, b, a;
            f32 size;

            p.x = get_pos(self)->x + q->x * 0.03125f;
            p.y = get_pos(self)->y + q->y * 0.03125f;
            p.z = get_pos(self)->z + q->z * 0.03125f + self->height;
            t = q->z / limit;
            r = (s32)mix(self->r0, self->r1, t);
            g = (s32)mix(self->g0, self->g1, t);
            b = (s32)mix(self->b0, self->b1, t);
            a = (s32)mix(self->a0, self->a1, t);
            size = mix(self->size0, self->size1, t);
            rot = self->tick * self->spin % 65536;
            if (i & 1)
                rot = -rot;
            face_sprite_add(BYREF_ARG(p), 5.0f, size, r, g, b, a, self->tex, rot, 5);
            i++;
            if (i == 100)
                i = 0;
        }
    }
}
