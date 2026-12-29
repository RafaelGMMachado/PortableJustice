#include "../include/common.h"

/* Zera o estado da partida: contadores, nome da fase inicial e as vagas dos dois lados. */
typedef struct Name8 { char c[8]; } Name8;

asm(".extern D_003F6E08, 4");
extern s16 D_003FABBC;
extern s32 D_003F7870, D_003F6E08, D_003FA934, D_003FAC34, D_003FA944, D_003FA940;
extern s32 D_003F8064, D_003FA94C, D_003FA950;
extern s8 D_003F7D90, D_003F8534;
extern Name8 D_003F6E18[], D_00575A18[];
extern s32 D_004BFEC0[][2][4];
extern s32 D_004BFF20[][4], D_004C0000[][4];
extern u64 D_004BFFC0[][4];
extern s16 D_004C0020[][4], D_004C0030[][4];
extern void *D_004C0060[][4];
extern s32 D_004C00A0[][4], D_004C00C0[][4], D_004C00E0[][4], D_004C0100[][4];

void FUN_0010eed0(void) {
    s32 i, j;

    D_003FABBC = -10500;
    D_003F6E08 = 1;
    D_003F7870 = 1;
    D_003FA934 = 0;
    D_003F7D90 = 0;
    D_003FAC34 = 0;
    D_003F8534 = 0;
    D_003FA944 = 0;
    D_003FA940 = 0;
    D_00575A18[0] = D_003F6E18[0];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            D_004C0060[i][j] = 0;
            D_004BFEC0[0][i][j] = i;
            D_004BFEC0[1][i][j] = i + 5;
            D_004BFEC0[2][i][j] = i + 10;
            D_004BFF20[i][j] = -1;
            D_004BFFC0[i][j] = 0;
            D_004C0000[i][j] = -1;
            D_004C00A0[i][j] = 0;
            D_004C00C0[i][j] = 0;
            D_004C0100[i][j] = 0;
            D_004C00E0[i][j] = 0;
            D_004C0020[i][j] = i != 0 ? -21000 : -10500;
            D_004C0030[i][j] = 0;
        }
    }
    D_003F8064 = 0;
    D_003FA94C = 0;
    D_003FA950 = 0;
}
