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

/* Monta o envio de cada ladrilho para a memória do GS: BITBLTBUF/TRXPOS/TRXREG/TRXDIR e a imagem em
 * blocos de até 0x7FFF qwords por referência. */
void FUN_00318b70(DmaTag **pp, FTiles *t, s32 tbp, u8 *data)
{
    u32 i, j;

    for (j = 0; j < t->rows; j++) {
        for (i = 0; i < t->cols; i++) {
            GifTag *gif;
            u64 *p;
            u8 *src;
            s32 n;

            (*pp)->id = 0x10;
            (*pp)->next = 0;
            (*pp)->qwc = 5;
            p = (u64 *)*pp;
            *pp += 6;
            gif = (GifTag *)(p + 2);
            *(u128 *)gif = 0;
            gif->nloop = 4;
            gif->nreg = 1;
            gif->regs0 = 0xE;
            p[4] = (u64)tbp << 32 | (u64)(1 << (t->logW[i] - 6)) << 48;
            p[5] = 0x50;
            p[6] = 0;
            p[7] = 0x51;
            p[8] = (u64)(1 << t->logW[i]) | (u64)(1 << t->logH[j]) << 32;
            p[9] = 0x52;
            p[10] = 0;
            p[11] = 0x53;

            src = data;
            n = 1 << (t->logW[i] + t->logH[j]);
            data += n * 4;
            tbp += (n + 63) >> 6;
            n >>= 2;
            while (n) {
                s32 k;

                (*pp)->id = 0x10;
                (*pp)->next = 0;
                (*pp)->qwc = 1;
                k = 0x7FFF < n ? 0x7FFF : n;
                gif = (GifTag *)(*pp + 1);
                *pp += 2;
                *(u128 *)gif = 0;
                gif->nloop = k;
                gif->flg = 2;
                gif->eop = k == n;
                n -= k;
                (*pp)->id = 0x30;
                (*pp)->next = src;
                src += k * 16;
                (*pp)->qwc = k;
                *pp += 1;
            }
        }
    }
}
