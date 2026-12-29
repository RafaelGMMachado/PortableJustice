/* FUN_00110760: retira o ultimo valor da pilha i de D_004BFF20; -1 se vazia. */
#include "../include/common.h"

extern s32 D_003FA940[2];
extern s32 D_003FA948;
extern s32 D_003FA94C;
extern s32 D_003FABF0;
extern s32 D_004BFF20[2][4];

s32 FUN_00110760(s32 i)
{
    s32 r = -1;

    if (D_003FA940[i] > 0) {
        D_003FA940[i]--;
        r = D_004BFF20[i][D_003FA940[i]];
    } else if (D_003FABF0 == 1 && D_003FA94C == 1 && i == 1) {
        D_003FA94C = 0;
        D_003FA948 = 0;
        D_003FA940[0]--;
        r = D_004BFF20[0][D_003FA940[0]];
    }
    return r;
}
