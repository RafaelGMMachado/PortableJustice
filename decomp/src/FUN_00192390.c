/* Celula da grade (indice linear) para a posicao em pixels; cada celula tem 24. */
#include "../include/common.h"

typedef struct {
    u8 pad00[0x28];
    s32 x0;          /* 0x28 */
    s32 y0;          /* 0x2C */
    s32 width;       /* 0x30 */
} Grid;

extern Grid *D_003F7368;

void FUN_00192390(s32 index, s32 *x, s32 *y)
{
    s32 col = index % D_003F7368->width;
    s32 row = index / D_003F7368->width;

    *x = (col + D_003F7368->x0) * 24;
    *y = (row + D_003F7368->y0) * 24;
}
