/* Converte os deslocamentos do bloco carregado em ponteiros. Nomes sao hipoteses. */
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

typedef struct { u8 *ptr; s32 pad04; } FUN_001065b8_Entry;
typedef struct {
    u8 pad00[8];
    u8 *p08;
    u8 *p0C;
    u8 *p10;
    u8 pad14[0x20];
    FUN_001065b8_Entry *table;
    u8 *p38;
} FUN_001065b8_Image;

#define FUN_001065b8_OFF(p) ((u32)(__SIZE_TYPE__)(p))

void FUN_001065b8(FUN_001065b8_Image *img)
{
    s32 i;

    img->p08 = (u8 *)(__SIZE_TYPE__)(FUN_001065b8_OFF(img->p08) + (u32)(__SIZE_TYPE__)img);
    img->p10 = (u8 *)(__SIZE_TYPE__)(FUN_001065b8_OFF(img->p10) + (u32)(__SIZE_TYPE__)img);
    img->p0C = (u8 *)(__SIZE_TYPE__)(FUN_001065b8_OFF(img->p0C) + (u32)(__SIZE_TYPE__)img);
    if (img->table != 0) {
        img->table = (FUN_001065b8_Entry *)(__SIZE_TYPE__)(FUN_001065b8_OFF(img->table) + (u32)(__SIZE_TYPE__)img);
        for (i = 0; img->table[i].ptr != 0; i++)
            img->table[i].ptr = (u8 *)(__SIZE_TYPE__)(FUN_001065b8_OFF(img->table[i].ptr) + (u32)(__SIZE_TYPE__)img);
    }
    if (img->p38 != 0)
        img->p38 = (u8 *)(__SIZE_TYPE__)(FUN_001065b8_OFF(img->p38) + (u32)(__SIZE_TYPE__)img);
}
