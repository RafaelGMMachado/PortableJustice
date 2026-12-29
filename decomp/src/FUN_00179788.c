/* FUN_00179788: marca o nibble alto de todas as celulas da grade. Nomes sao hipoteses. */
typedef unsigned char u8; typedef int s32;

typedef struct Cell { u8 a; u8 flags; } Cell;

asm(".extern D_003FAE1C, 4");
extern s32 D_003FAE10;
extern s32 D_003FAE14;
extern s32 D_003FAE1C;
extern u8 D_005B6BD0[];

void FUN_00179788(void) {
    s32 i, j;

    for (i = 0; i < D_003FAE14; i++) {
        for (j = 0; j < D_003FAE10; j++) {
            ((Cell *)(D_005B6BD0 + j * 2 + i * 0x1B0))->flags |= 0xF0;
        }
    }
    D_003FAE1C = 1;
}
