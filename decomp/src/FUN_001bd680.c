/* Reinicia o cenário carregado: peças, texturas animadas e efeitos. Nomes são hipóteses. */
#include "../include/common.h"

asm(".extern D_003F8560, 4");
asm(".extern D_003F8548, 4");
asm(".extern D_003F854C, 4");
asm(".extern D_003F8550, 4");
asm(".extern D_003F8558, 4");
asm(".extern D_003F8564, 4");
asm(".extern D_003F855C, 4");

typedef struct Actor { char pad0[0x12A0]; s32 f12A0; } Actor;

typedef struct Model { char pad0[8]; Actor *actor; } Model;

typedef struct Ent {
    Model *model;   /* 0x00 */
    s32 f4;         /* 0x04 */
    char pad08[0x1C];
    s32 flags;      /* 0x24 */
    s32 f28;        /* 0x28 */
    s32 f2C;        /* 0x2C */
    s32 f30;        /* 0x30 */
    s16 f34;
    s16 f36;        /* 0x36 */
    s16 f38;        /* 0x38 */
} Ent;              /* 0x3C */

typedef struct Tex { char pad0[0x10]; u16 flags; char pad12[0x12]; } Tex;   /* 0x24 */

typedef struct Range {
    s32 first;      /* 0x00 */
    s16 count;      /* 0x04 */
    u16 flags;      /* 0x06 */
    s32 f8;         /* 0x08 */
    s32 fC;         /* 0x0C */
    s32 f10;        /* 0x10 */
    s16 f14;        /* 0x14 */
    s16 f16;        /* 0x16 */
    s16 tex;        /* 0x18 */
} Range;            /* 0x1C */

typedef struct World {
    s32 count;      /* 0x00 */
    char pad04[0x1C];
    Tex *tex;       /* 0x20 */
    Ent *ents;      /* 0x24 */
    char pad28[8];
    s32 w;          /* 0x30 */
    s32 h;          /* 0x34 */
    s32 *cells;     /* 0x38 */
    char pad3C[0x16];
    s16 nranges;    /* 0x52 */
    Range *ranges;  /* 0x54 */
} World;

typedef struct Fx { s32 f0; s8 on; char pad5[0x23]; s32 f28; s32 f2C; } Fx;     /* 0x30 */

extern Fx D_006BF160[64];
extern f32 D_003F8560;
extern f32 D_003F8548;
extern f32 D_003F854C;
extern s32 D_003F8550;
extern s32 D_003F8558;
extern s32 D_003FB154;
extern s32 D_003F8564;
extern s32 D_003F855C;
extern s32 D_003FB158;

void FUN_001bd680(World *w)
{
    s32 i, j, i2, i3, j3, i4;
    s32 cw = w->w;
    s32 ch = w->h;

    for (i = 0; i < ch; i++) {
        for (j = 0; j < cw; j++)
            w->cells[i * cw + j] &= 0xFF;
    }
    for (i2 = 0; i2 < w->count; i2++) {
        Ent *e = &w->ents[i2];
        Model *m;

        if ((e->flags & 0x80) && (m = e->model)->actor != 0) {
            m->actor->f12A0 = 0;
            m->actor = 0;
        }
        if (e->flags & 0x800)
            e->f4 = 0;
    }
    for (i3 = 0; i3 < w->nranges; i3++) {
        Range *r = &w->ranges[i3];

        r->flags &= ~1;
        for (j3 = 0; j3 < r->count; j3++) {
            w->ents[r->first + j3].f28 = r->f8;
            w->ents[r->first + j3].f2C = r->fC;
            w->ents[r->first + j3].f30 = r->f10;
            w->ents[r->first + j3].f36 = r->f14;
            w->ents[r->first + j3].f38 = r->f16;
            w->tex[r->tex].flags &= ~2;
        }
    }
    for (i4 = 0; i4 < 64; i4++) {
        D_006BF160[i4].f28 = 0;
        D_006BF160[i4].on = 0;
    }
    D_003F8560 = 0.0234375f;
    D_003F8548 = 41.0f;
    D_003F854C = 4.0f;
    D_003F8550 = 6;
    D_003F8558 = 0x62;
    D_003FB154 = 0x808080;
    D_003F8564 = 0;
    D_003F855C = 0;
    D_003FB158 = 0;
}
