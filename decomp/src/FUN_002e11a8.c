#include "../include/common.h"

typedef struct {
    u8 cell[8][11];
    s32 f58;
    s32 f5C;
    char pad60[8];
    s32 f68;
} Grid;

Grid *FUN_002e11a8(Grid *self)
{
    s32 r;
    s32 c;
    s32 i;
    s32 j;

    self->f5C = -1;
    self->f58 = 0;
    self->f68 = 0;
    for (i = 0; i < 8; i++)
        for (j = 0; j < 11; j++)
            self->cell[i][j] = 0;
    self->cell[0][3] = 1;
    self->cell[0][4] = 1;
    self->cell[0][6] = 1;
    self->cell[0][7] = 1;
    r = 1;
    self->cell[r][3] = 1;
    self->cell[r][7] = 1;
    r = 2;
    for (c = 1; c < 10; c++)
        self->cell[r][c] = 1;
    r = 3;
    for (c = 0; c < 11; c++)
        self->cell[r][c] = 1;
    r = 4;
    for (c = 0; c < 11; c++)
        self->cell[r][c] = 1;
    r = 5;
    for (c = 1; c < 10; c++)
        self->cell[r][c] = 1;
    r = 6;
    for (c = 2; c < 9; c++)
        self->cell[r][c] = 1;
    r = 7;
    for (c = 2; c < 9; c++)
        self->cell[r][c] = 1;
    return self;
}
