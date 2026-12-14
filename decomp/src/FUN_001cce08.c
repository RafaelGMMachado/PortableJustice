#include "../include/common.h"

extern s32 D_003FABC4;
extern s8 D_003FB1C8[2]; /* controlling_right_hero: 1 = controlando o herói da direita */

void FUN_001cce08(void)
{
    s32 i;

    D_003FABC4 = 0;
    for (i = 0; i < 2; i++)
        D_003FB1C8[i] = i;
}
