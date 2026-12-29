typedef signed char s8;
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

/* Quadro de vídeo dividido em até 3x3 texturas de lado potência de 2. */
typedef struct {
    u32 cols, rows;         /* 0x00 */
    u32 w, h;               /* 0x08 */
    u32 texW, texH;         /* 0x10 */
    u32 x[3], y[3];         /* 0x18, 0x24 */
    u32 cw[3], ch[3];       /* 0x30, 0x3C */
    u32 logW[3], logH[3];   /* 0x48, 0x54 */
} FTiles;

asm(".extern D_003F9E70, 4");
extern s32 D_003F9E70;
extern s32 FUN_00357280(void *, u8 *, s32, u32, u32, u32, u32, u32, u32, u32, u32);

/* Copia o quadro do Bink para cada ladrilho; devolve 1 se o quadro foi pulado. */
s32 FUN_003191a8(void *bink, FTiles *t, u8 *dst)
{
    u32 i, j;

    if (FUN_00357280(bink, dst, 1 << (t->logW[0] + 2), t->ch[0], 0, 0, t->x[0], t->y[0],
                     t->cw[0], t->ch[0], D_003F9E70 ? 0x80003 : 3) == 1 && D_003F9E70 == 0)
        return 1;
    dst += 1 << (t->logW[0] + t->logH[0] + 2);
    i = 1;
    for (j = 0; j < t->rows; j++) {
        for (; i < t->cols; i++) {
            FUN_00357280(bink, dst, 1 << (t->logW[i] + 2), t->ch[j], 0, 0, t->x[i], t->y[j],
                         t->cw[i], t->ch[j], 0x80003);
            dst += 1 << (t->logW[i] + t->logH[j] + 2);
        }
        i = 0;
    }
    return 0;
}
