/* FUN_00110350: copia D_004BFF20 para a rodada atual de D_004BFEC0 e reinicia as tabelas com -1. Nomes sao hipoteses. */
#include "../include/common.h"

extern s32 D_003FA940[2];
extern s32 D_003FA948;
extern s32 D_003FA94C;
extern s32 D_003FA950;
extern s32 D_003FABF0;
extern s32 D_004BFEC0[][2][4];
extern s32 D_004BFF20[2][4];
extern s32 D_004C0000[2][4];

void FUN_00110350(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            D_004BFEC0[D_003FA950][i][j] = D_004BFF20[i][j];
            D_004BFF20[i][j] = -1;
            D_004C0000[i][j] = -1;
        }
    }
    D_003FA950++;
    D_003FA94C = 0;
    D_003FA948 = D_003FABF0 - 1;
    D_003FA940[1] = 0;
    D_003FA940[0] = 0;
}
