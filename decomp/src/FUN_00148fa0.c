#include "../include/function_names.h"
extern int D_003F75AC;
extern int D_003F85F8;
extern int D_003F7388;
extern char D_003F738C;
asm(".extern D_003F7388, 4");
asm(".extern D_003F738C, 1");
extern void FUN_001498b0(int);
extern void heap_free(int);

void FUN_00148fa0(void)
{
    int i;
    if (D_003F75AC) {
        for (i = 0; i < D_003F85F8; i++)
            FUN_001498b0(i);
        D_003F738C = 0;
        if (D_003F7388) {
            heap_free(D_003F7388);
            D_003F7388 = 0;
        }
    }
}
