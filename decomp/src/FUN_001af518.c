/* Esvazia a fila circular de blocos de textura. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct FSprite {
    s16 width;      /* 0x00 */
    char p2[2];
    u16 blocks;     /* 0x04 */
    u16 size;       /* 0x06 */
    u16 flags;      /* 0x08 */
    u16 magic;      /* 0x0A */
    char pC[4];
    s32 data;       /* 0x10 */
    s32 cache;      /* 0x14 */
    s16 vram;       /* 0x18 */
    s16 slot;       /* 0x1A */
    s32 frame;      /* 0x1C */
} FSprite;

typedef struct Canal {
    FSprite *spr;
    u16 a;
    u16 b;
    u16 c;
} Canal;

asm(".extern D_003F845C, 1");
extern s8 D_003F845C;
extern Canal D_006B44C0[16];
extern FSprite D_006B4580[];
extern struct { s32 v; } D_003FB114;
extern s32 D_003FB118;

void texture_queue_flush(void)
{
    s32 i;
    s32 k;

    if (D_003F845C != 0 && D_003F845C < 10)
        D_003F845C++;
    i = D_003FB118;
    D_006B44C0[i].spr->vram = 0;
    while (i != D_003FB114.v) {
        i = (i + 1) & 15;
        D_006B44C0[i].spr->vram = 0;
    }
    D_003FB118 = 0;
    D_003FB114.v = 0;
    for (k = 0; k < 16; k++) {
        D_006B44C0[k].spr = D_006B4580;
        D_006B44C0[k].a = 0;
        D_006B44C0[k].b = 0;
        D_006B44C0[k].c = 0;
    }
}
