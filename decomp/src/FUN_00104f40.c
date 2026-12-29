/* Descompacta uma matriz 3x4 de s16 da tabela: três colunas em escala 1/4096 e a translação em 1/64. */
#include "../include/common.h"

typedef struct {
    s16 m[3][4];
} PackedMatrix;

typedef struct {
    f32 m[4][3];
} Matrix;

typedef struct {
    char pad[0x10];
    PackedMatrix tab[1];
} Self;

static inline s16 get(PackedMatrix *e, s32 row, s32 col)
{
    s16 *p = &e->m[0][col];

    return p[row * 4];
}

void FUN_00104f40(Self *self, s32 idx, Matrix *out)
{
    PackedMatrix *tab = self->tab;
    s32 i;

    for (i = 0; i < 3; i++) {
        out->m[i][0] = get(&tab[idx], 0, i) * 0.000244140625f;
        out->m[i][1] = get(&tab[idx], 1, i) * 0.000244140625f;
        out->m[i][2] = get(&tab[idx], 2, i) * 0.000244140625f;
    }
    out->m[3][0] = get(&tab[idx], 0, 3) * 0.015625f;
    out->m[3][1] = get(&tab[idx], 1, 3) * 0.015625f;
    out->m[3][2] = get(&tab[idx], 2, 3) * 0.015625f;
}
