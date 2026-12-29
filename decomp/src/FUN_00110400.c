#include "../include/common.h"

asm(".extern D_003F6E10, 4");

extern s32 D_003F6E10;
#ifdef __mips__
extern s32 D_003FA940, D_003FA944; /* escalares: com D_003FA940[2] a ordem das gravacoes muda */
#define COUNT_P1 D_003FA940
#define COUNT_P2 D_003FA944
#else
extern s32 D_003FA940[2];
#define COUNT_P1 D_003FA940[0]
#define COUNT_P2 D_003FA940[1]
#endif
extern s32 D_003FA948;
extern s32 D_003FA94C;
extern s32 D_003FA950;
extern s32 D_003FABF0;
extern s32 D_004BFEC0[][2][4];
extern s32 D_004BFF20[2][4];
extern s32 D_004C0000[2][4];
extern s16 D_004C0020[2][4];

extern void FUN_0010f230(s32 player, s32 id);

void FUN_00110400(s32 *out)
{
    s32 i, j, n;

    D_003FA950--;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 4; i++) {
            D_004C0000[j][i] = -1;
            D_004BFF20[j][i] = D_004BFEC0[D_003FA950][j][i];
        }
    }
    n = (D_003F6E10 >> 1) - 1;
    D_004C0020[0][n] = -0x2904;
    COUNT_P2 = n;
    D_003FA948 = D_003FABF0;
    D_003FA94C = 1;
    D_004C0020[1][n] = -0x5208;
    COUNT_P1 = n;
    out[0] = D_004BFF20[0][COUNT_P1];
    out[1] = D_004BFF20[1][COUNT_P2];
    FUN_0010f230(0, out[0]);
    FUN_0010f230(1, out[1]);
    COUNT_P1 = COUNT_P2 = D_003F6E10 >> 1;
}
