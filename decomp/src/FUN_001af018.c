/* Monta a tabela de 256 bytes que reordena os indices de uma textura de 8 bits. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

extern u8 D_006B77C0[];

void texture_index_table_init(void)
{
    s32 n = 0;
    s32 x, y, k;

    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++) {
            for (k = 0; k < 4; k++) {
                s32 lo = ((x & 1) | ((y & 1) << 1) | ((x & 6) << 1)) << 2;
                s32 a = (((y >> 1) & 3) << 6) + lo + k;
                s32 block, col;
                u32 row;

                block = (a >> 6) & 3;
                col = ((a >> 2) & 1) | (((a >> 2) & 0xC) >> 1) | ((a & 2) << 2);
                row = (((a >> 2) & 2) >> 1) | ((a & 1) << 1);
                col ^= (((a >> 6) & 1) ^ (row >> 1)) << 2;
                D_006B77C0[n] = col + (((block << 2) + row) << 4);
                n++;
            }
        }
    }
}
