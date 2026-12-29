// A dupla de uma fase, quando ela deixou de ser fixa (free_play.c): a última escolhida, que o save também guarda.
#include "../../decomp/include/function_names.h"
#include "../../decomp/include/common.h"
#define FUN_001c2cd8 port_level_heroes
#include "../../decomp/src/FUN_001c2cd8.c"
#undef FUN_001c2cd8

extern s32 port_free_level(const char *level);

void FUN_001c2cd8(void)
{
    const s32 one = D_004BFEC0[0][0][0], two = D_003FABF0 == 2 || !D_003F75AC ? D_004BFEC0[0][1][0] : D_004BFEC0[0][0][1];

    port_level_heroes();
    if (!port_free_level(D_00575A21) || one == two || one < 0 || one >= 15 || two < 0 || two >= 15)
        return;
    D_006C2D60[0].id = one;
    FUN_001cd4b0(0, 1);
    D_006C2D60[1].id = two;
    FUN_001cd4b0(1, 1);
}
