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

extern u32 FUN_00318990(u32 size, u32 levels, u32 minLog);

/* Divide a largura e a altura em ladrilhos: mínimo de 64 de largura e 32 de altura. */
void FUN_00318a10(FTiles *t, u32 w, u32 h)
{
    u32 n, pos, size, rem;

    t->w = w;
    t->h = h;
    rem = w;
    n = 0;
    pos = 0;
    t->texW = 0;
    do {
        size = FUN_00318990(rem, 3 - n, 6);
        t->logW[n] = size;
        size = 1 << size;
        t->x[n] = pos;
        t->cw[n] = rem < size ? rem : size;
        n++;
        t->texW += size;
        if (size >= rem)
            break;
        rem -= size;
        pos += size;
    } while (n < 4);
    t->cols = n;
    rem = h;
    t->texH = 0;
    pos = 0;
    n = 0;
    do {
        size = FUN_00318990(rem, 3 - n, 5);
        t->logH[n] = size;
        size = 1 << size;
        t->y[n] = pos;
        t->ch[n] = rem < size ? rem : size;
        n++;
        t->texH += size;
        if (size >= rem)
            break;
        rem -= size;
        pos += size;
    } while (n < 4);
    t->rows = n;
}
