/* Grava uma string de 16 bits no cursor, alinhado a 2, com terminador; devolve o tamanho em bytes. */
typedef int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct { u8 *cur; } FUN_003863f8_Writer;

s32 FUN_003863f8(FUN_003863f8_Writer *w, const u16 *s)
{
    const u16 *p;

    if ((s32)(__SIZE_TYPE__)w->cur & 1) {
        *w->cur = 0xFF;
        w->cur++;
    }
    p = s;
    while (*s != 0) {
        *(u16 *)w->cur = *s++;
        w->cur += 2;
    }
    *w->cur = 0;
    w->cur++;
    *w->cur = 0;
    w->cur++;
    return (s - p + 1) * 2;
}
