#include "../include/common.h"

typedef struct Q { u8 f0; u8 n; u8 p2[2]; s32 e[8]; } Q;

extern s32 D_003C9C80[8][4];
extern s32 D_003C9D00[3][8];
extern void FUN_001115d8(Q *, s32);
extern void FUN_00111370(Q *);

void FUN_00111458(Q *q)
{
    s32 i, j, k;

    if (q->n == 4) {
        for (k = 0; k < 8; k++) {
            for (j = 0; j < 4; j++)
                if (D_003C9C80[k][j] != q->e[j])
                    break;
            if (j == 4) {
                FUN_001115d8(q, k);
                FUN_00111370(q);
            }
        }
    } else if (q->n == 8) {
        for (i = 8; i < 11; i++) {
            for (j = 0; j < 8; j++)
                if (D_003C9D00[i - 8][j] != q->e[j])
                    break;
            if (j == 8)
                FUN_001115d8(q, i);
        }
        FUN_00111370(q);
    }
}
