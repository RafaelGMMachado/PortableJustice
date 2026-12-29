#include "../include/common.h"


extern s8 D_003FAACA;
extern s8 D_003FAACB;
extern s32 D_003FAAD0;
extern s8 D_00561790[];

s32 FUN_00149a80(s32 from)
{
    s32 i;
    s32 k;

    if (D_003FAAD0 != 0)
        k = from * D_003FAACB + 1;
    else
        k = from + 1;
    for (i = 0; i < D_003FAACA; i++) {
        s32 id = D_00561790[k];

        if (id != -1) {
            D_00561790[k] = -1;
            return id;
        }
        k = (k + 1) % D_003FAACA;
    }
    return -1;
}
