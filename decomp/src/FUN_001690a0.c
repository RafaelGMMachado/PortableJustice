/* Quantos dos 8 itens da linha `row` de D_00575A38 estão ligados, sem contar `except` nem os que outro
   item da linha já cobre (5 pelo 2, 4 pelo 1, 6 e 7 pelo 3). Nomes são hipóteses. */
#include "../include/common.h"

extern s32 D_00575A38[][8];

s32 FUN_001690a0(s32 row, s32 except)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_00575A38[row][i] == 0)
            continue;
        if (i == 5 && D_00575A38[row][2] != 0)
            continue;
        if (i == 4 && D_00575A38[row][1] != 0)
            continue;
        if (i == 6 && D_00575A38[row][3] != 0)
            continue;
        if (i == 7 && D_00575A38[row][3] != 0)
            continue;
        if (except != i)
            count++;
    }
    return count;
}
