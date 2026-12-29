#include "../include/common.h"

asm(".extern D_003F6E10, 4");

typedef struct { s16 v[2]; } Pair;

extern s32 D_003F6E10;
extern const Pair D_003F6E20[];
extern s32 D_003FA940[2];
extern s32 D_003FA948;
extern s32 D_003FA94C;
extern s32 D_003FABF0;
extern s32 D_004BFF20[2][4];
extern s16 D_004C0020[2][4];
extern s16 D_004C0030[2][4];

void FUN_00110600(s32 player, s32 id)
{
    s32 n = D_003FA940[player];

    if (n < (D_003F6E10 >> 1)) {
        Pair start;
        s32 d;

        D_004BFF20[player][n] = id;
        D_003FA940[player] = n + 1;
        if (D_003FABF0 == 1 && player == 0 && D_003FA940[0] == (D_003F6E10 >> 1)) {
            D_003FA94C = 1;
            D_003FA948 = 1;
        }
        start = D_003F6E20[0];
        d = start.v[player] - D_004C0020[player][n];
        if (d > 0x8000)
            d -= 0xFFFF;
        else if (d < -0x8000)
            d += 0xFFFF;
        D_004C0030[player][n] = d / 15;
        if (D_003FABF0 == 1 && player == 0) {
            D_004C0020[1][D_003FA940[1]] = start.v[1];
            D_004C0030[1][D_003FA940[1]] = 0;
        }
    }
}
