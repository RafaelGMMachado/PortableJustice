#include "../include/function_names.h"
#include "../include/common.h"
typedef unsigned int u128 __attribute__((mode(TI)));

/* Quadro de vídeo dividido em até 3x3 texturas de lado potência de 2. */
typedef struct {
    u32 cols, rows;         /* 0x00 */
    u32 w, h;               /* 0x08 */
    u32 texW, texH;         /* 0x10 */
    u32 x[3], y[3];         /* 0x18, 0x24 */
    u32 cw[3], ch[3];       /* 0x30, 0x3C */
    u32 logW[3], logH[3];   /* 0x48, 0x54 */
} FTiles;

typedef struct {            /* sceDmaTag */
    u16 qwc;
    u8 mark;
    u8 id;
    void *next;
    u32 pad[2];
} DmaTag;

typedef struct {            /* sceGifTag */
    u64 nloop : 15;
    u64 eop : 1;
    u64 pad16 : 16;
    u64 id : 14;
    u64 pre : 1;
    u64 prim : 11;
    u64 flg : 2;
    u64 nreg : 4;
    u64 regs0 : 4;
    u64 regs1 : 4;
    u64 rest : 56;
} GifTag;

extern s32 screen_width(void);      /* largura da tela */
extern s32 FUN_0031c488(void);      /* altura da tela */

/* Desenha os ladrilhos como sprites texturizados, no retângulo (x, y, w, h) da tela. */
void FUN_00318e20(DmaTag **pp, FTiles *t, s32 tbp, s32 x, s32 y, u32 w, u32 h)
{
    u32 i, j, n;
    s32 x0, y0;
    GifTag *gif;
    u64 *p, *q;

    x0 = ((0x1000 - screen_width()) / 2 + x) << 4;
    y0 = ((0x1000 - FUN_0031c488() / 2) / 2 + y) << 4;
    n = t->cols * 0x60 * t->rows + 0x40;
    (*pp)->id = 0x10;
    (*pp)->next = 0;
    n >>= 4;
    (*pp)->qwc = n;
    p = (u64 *)*pp;
    *pp += n + 1;
    gif = (GifTag *)(p + 2);
    *(u128 *)gif = 0;
    gif->nloop = n - 1;
    gif->nreg = 1;
    gif->regs0 = 0xE;
    gif->eop = 1;
    p[4] = 0;
    p[5] = 0x3F;
    p[6] = 0x60;
    p[7] = 0x14;
    p[8] = 5;
    p[9] = 8;
    ((u64 *)gif)[7] = 8;     /* o original grava o CLAMP duas vezes */
    q = p + 10;
    for (j = 0; j < t->rows; j++) {
        for (i = 0; i < t->cols; i++) {
            q[0] = tbp | (u64)(1 << (t->logW[i] - 6)) << 14 | (u64)t->logW[i] << 26
                 | (u64)t->logH[j] << 30 | (u64)1 << 35;
            q[1] = 6;
            q[2] = 0x116;
            q[3] = 0;
            q[4] = 0;
            q[5] = 3;
            q[6] = (u64)(x0 + t->x[i] * (w << 4) / t->w) | (u64)(y0 + t->y[j] * (h << 4) / t->h) << 16;
            q[7] = 5;
            q[8] = (u64)(t->cw[i] << 4) | (u64)(t->ch[j] << 4) << 16;
            q[9] = 3;
            q[10] = (u64)(x0 + (t->x[i] + t->cw[i]) * (w << 4) / t->w)
                  | (u64)(y0 + (t->y[j] + t->ch[j]) * (h << 4) / t->h) << 16;
            q[11] = 5;
            q += 12;
            tbp += ((1 << (t->logW[i] + t->logH[j])) + 63) >> 6;
        }
    }
}
