/* FUN_00304348: preenche as tabelas de ataque de um chefe: cinco golpes com três níveis cada e cinco golpes avulsos.
 * Nomes são hipóteses. */
#include "../include/common.h"

typedef struct Hit {        /* 0x1C */
    f32 t;                  /* 0x00: instante do golpe, em segundos (quadro / 60) */
    f32 x;                  /* 0x04 */
    f32 y;                  /* 0x08 */
    f32 w;                  /* 0x0C */
    f32 z;                  /* 0x10 */
    f32 dmg;                /* 0x14 */
    u32 flags;              /* 0x18 */
} Hit;

typedef struct Attack {     /* 0xAC */
    f32 min;                /* 0x00 */
    f32 max;                /* 0x04 */
    f32 ang;                /* 0x08 */
    s32 n0;                 /* 0x0C */
    s32 b10;                /* 0x10 */
    s32 b14;                /* 0x14 */
    s32 n18;                /* 0x18 */
    s32 nHits;              /* 0x1C */
    Hit hit[5];             /* 0x20 */
} Attack;

JLH_ASSERT_SIZE(Attack, 0xAC);

/* cinco golpes, três níveis cada */
extern Attack D_006CD040[3], D_006CD248[3], D_006CD450[3], D_006CD658[3], D_006CD860[3];
extern Attack D_006CDA68, D_006CDB18, D_006CDBC8, D_006CDC78, D_006CDD28;

void FUN_00304348(void)
{
    Attack *p;

    p = &D_006CD040[0];
    p->min = 160.0f;
    p->max = 205.0f;
    p->ang = 15.0f;
    p->n0 = 30;
    p->b10 = 0;
    p->b14 = 1;
    p->n18 = 30;
    p->nHits = 1;
    p->hit[0].t = 53 / 60.0f;
    p->hit[0].x = 100.0f;
    p->hit[0].y = 190.0f;
    p->hit[0].w = 30.0f;
    p->hit[0].z = 0.0f;
    p->hit[0].dmg = 400.0f;
    p->hit[0].flags = 0x40000000;

    p = &D_006CD248[0];
    p->min = 0.0f;
    p->max = 285.0f;
    p->ang = 8.0f;
    p->n0 = 10;
    p->b10 = 0;
    p->b14 = 1;
    p->n18 = 0;
    p->nHits = 1;
    p->hit[0].t = 68 / 60.0f;
    p->hit[0].x = 0.0f;
    p->hit[0].y = 130.0f;
    p->hit[0].w = 65.0f;
    p->hit[0].z = 0.0f;
    p->hit[0].dmg = 400.0f;
    p->hit[0].flags = 0x10000000;

    p = &D_006CD450[0];
    p->min = 0.0f;
    p->max = 120.0f;
    p->ang = 15.0f;
    p->n0 = 15;
    p->b10 = 0;
    p->b14 = 1;
    p->n18 = 45;
    p->nHits = 1;
    p->hit[0].t = 45 / 60.0f;
    p->hit[0].x = 0.0f;
    p->hit[0].y = 120.0f;
    p->hit[0].w = 60.0f;
    p->hit[0].z = 40.0f;
    p->hit[0].dmg = 400.0f;
    p->hit[0].flags = 0x10000000;

    p = &D_006CD658[0];
    p->min = 0.0f;
    p->max = 120.0f;
    p->ang = 15.0f;
    p->n0 = 10;
    p->b10 = 1;
    p->b14 = 0;
    p->n18 = 0;
    p->nHits = 1;
    p->hit[0].t = 36 / 60.0f;
    p->hit[0].x = 0.0f;
    p->hit[0].y = 120.0f;
    p->hit[0].w = 45.0f;
    p->hit[0].z = 0.0f;
    p->hit[0].dmg = 400.0f;
    p->hit[0].flags = 0x10000000;

    p = &D_006CD860[0];
    p->min = 200.0f;
    p->max = 480.0f;
    p->ang = 5.0f;
    p->n0 = 10;
    p->b10 = 0;
    p->b14 = 1;
    p->n18 = 0;
    p->nHits = 0;

    p = &D_006CD040[1];
    p->min = 160.0f;
    p->max = 240.0f;
    p->ang = 15.0f;
    p->n0 = 15;
    p->b10 = 0;
    p->b14 = 1;
    p->n18 = 30;
    p->nHits = 2;
    p->hit[0] = p[-1].hit[0];
    p->hit[0].dmg = 500.0f;
    p->hit[1].t = 64 / 60.0f;
    p->hit[1].x = 180.0f;
    p->hit[1].y = 210.0f;
    p->hit[1].w = 25.0f;
    p->hit[1].z = 0.0f;
    p->hit[1].dmg = 500.0f;
    p->hit[1].flags = 0x40000000;

    p = &D_006CD248[1];
    p->min = 110.0f;
    p->max = 280.0f;
    p->ang = 8.0f;
    p->n0 = 10;
    p->b10 = 0;
    p->b14 = 1;
    p->n18 = 0;
    p->nHits = 3;
    p->hit[0].t = 40 / 60.0f;
    p->hit[0].x = 0.0f;
    p->hit[0].y = 130.0f;
    p->hit[0].w = 45.0f;
    p->hit[0].z = 0.0f;
    p->hit[0].dmg = 450.0f;
    p->hit[0].flags = 0;
    p->hit[1].t = 59 / 60.0f;
    p->hit[1].x = 0.0f;
    p->hit[1].y = 130.0f;
    p->hit[1].w = 45.0f;
    p->hit[1].z = 0.0f;
    p->hit[1].dmg = 450.0f;
    p->hit[1].flags = 0;
    p->hit[2].t = 78 / 60.0f;
    p->hit[2].x = 0.0f;
    p->hit[2].y = 130.0f;
    p->hit[2].w = 45.0f;
    p->hit[2].z = 0.0f;
    p->hit[2].dmg = 450.0f;
    p->hit[2].flags = 0;

    p = &D_006CD450[1];
    p->min = 0.0f;
    p->max = 120.0f;
    p->ang = 15.0f;
    p->n0 = 10;
    p->b10 = 0;
    p->b14 = 1;
    p->n18 = 45;
    p->nHits = 2;
    p->hit[0].t = 36 / 60.0f;
    p->hit[0].x = 0.0f;
    p->hit[0].y = 160.0f;
    p->hit[0].w = 35.0f;
    p->hit[0].z = 0.0f;
    p->hit[0].dmg = 500.0f;
    p->hit[0].flags = 0x10000000;
    p->hit[1] = p[-1].hit[0];
    p->hit[1].dmg = 500.0f;

    p = &D_006CD658[1];
    *p = D_006CD658[0];
    p->hit[0].dmg = 600.0f;

    p = &D_006CD860[1];
    *p = p[-1];

    p = &D_006CD040[2];
    *p = p[-1];

    p = &D_006CD248[2];
    p->min = 110.0f;
    p->max = 315.0f;
    p->ang = 8.0f;
    p->n0 = 10;
    p->b10 = 0;
    p->b14 = 1;
    p->n18 = 0;
    p->nHits = 5;
    p->hit[0] = p[-1].hit[0];
    p->hit[1] = p[-1].hit[1];
    p->hit[2] = p[-1].hit[2];
    p->hit[3].t = 92 / 60.0f;
    p->hit[3].x = 0.0f;
    p->hit[3].y = 150.0f;
    p->hit[3].w = 45.0f;
    p->hit[3].z = 0.0f;
    p->hit[3].dmg = 400.0f;
    p->hit[3].flags = 0x40000000;
    p->hit[4].t = 108 / 60.0f;
    p->hit[4].x = 0.0f;
    p->hit[4].y = 150.0f;
    p->hit[4].w = 45.0f;
    p->hit[4].z = 0.0f;
    p->hit[4].dmg = 400.0f;
    p->hit[4].flags = 0x40000000;

    p = &D_006CD450[2];
    p->min = 0.0f;
    p->max = 120.0f;
    p->ang = 15.0f;
    p->n0 = 10;
    p->b10 = 0;
    p->b14 = 1;
    p->n18 = 45;
    p->nHits = 3;
    p->hit[0] = p[-1].hit[0];
    p->hit[0].dmg = 400.0f;
    p->hit[0].flags = 0x4000000;
    p->hit[1] = p[-1].hit[1];
    p->hit[1].dmg = 400.0f;
    p->hit[2].t = 55 / 60.0f;
    p->hit[2].x = 0.0f;
    p->hit[2].y = 150.0f;
    p->hit[2].w = 35.0f;
    p->hit[2].z = 0.0f;
    p->hit[2].dmg = 400.0f;
    p->hit[2].flags = 0x10000000;

    p = &D_006CD658[2];
    *p = p[-1];

    p = &D_006CD860[2];
    *p = p[-1];

    p = &D_006CDA68;
    p->min = 305.0f;
    p->max = 10000.0f;
    p->ang = 15.0f;
    p->n0 = 8;
    p->b10 = 1;
    p->b14 = 1;
    p->n18 = 0;
    p->nHits = 1;
    p->hit[0].t = 4.0f;
    p->hit[0].y = 120.0f;

    p = &D_006CDB18;
    p->min = 205.0f;
    p->max = 350.0f;
    p->ang = 15.0f;
    p->n0 = 8;
    p->b10 = 0;
    p->b14 = 1;
    p->n18 = 0;
    p->nHits = 0;
    p->hit[0].y = 0.0f;

    p = &D_006CDBC8;
    p->min = 120.0f;
    p->max = 350.0f;
    p->ang = 15.0f;
    p->n0 = 8;
    p->b10 = 1;
    p->b14 = 0;
    p->n18 = 0;
    p->nHits = 1;
    p->hit[0].y = 120.0f;

    p = &D_006CDC78;
    p->min = 320.0f;
    p->max = 450.0f;
    p->ang = 15.0f;
    p->n0 = 20;
    p->b10 = 0;
    p->b14 = 1;
    p->n18 = 0;
    p->nHits = 5;
    p->hit[0].t = 37 / 60.0f;
    p->hit[1].t = 52 / 60.0f;
    p->hit[2].t = 71 / 60.0f;
    p->hit[3].t = 89 / 60.0f;
    p->hit[4].t = 105 / 60.0f;

    p = &D_006CDD28;
    p->min = 160.0f;
    p->max = 800.0f;
    p->ang = 15.0f;
    p->n0 = 20;
    p->b10 = 1;
    p->b14 = 1;
    p->n18 = 0;
    p->nHits = 3;
    p->hit[0].t = 13 / 60.0f;
    p->hit[1].t = 33 / 60.0f;
    p->hit[2].t = 53 / 60.0f;
}
