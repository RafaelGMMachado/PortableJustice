/* Construtor: grade rows x cols (dois vetores de eixo e um de celulas). Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

typedef struct {
    u8 data[0x14];
} Vec;

typedef struct {
    s32 unk0;             /* 0x00 */
    s32 unk4;             /* 0x04 */
    u8 pad8[8];
    Vec rows;             /* 0x10 */
    Vec cols;             /* 0x24 */
    Vec cells;            /* 0x38 */
    u8 pad4C[4];
    s32 unk50;            /* 0x50 */
    u32 unk54;            /* 0x54 */
} FUN_0015e120_Self;

extern void *DArray_SharedString_construct(Vec *, s32);
extern void *DArray_GadsQueryResult_construct(Vec *, s32);
extern void FUN_00385de8(Vec *, s32);
extern void FUN_00385df0(Vec *, s32);

FUN_0015e120_Self *FUN_0015e120(FUN_0015e120_Self *self, s32 rows, s32 cols)
{
    DArray_SharedString_construct(&self->rows, rows);
    DArray_SharedString_construct(&self->cols, cols);
    DArray_GadsQueryResult_construct(&self->cells, rows * cols);
    FUN_00385de8(&self->rows, 2);
    FUN_00385de8(&self->cols, 2);
    FUN_00385df0(&self->cells, 5);
    self->unk4 = 0;
    self->unk54 = 0xFFFFFFFFu;
    self->unk0 = 0;
    self->unk50 = 0;
    return self;
}
