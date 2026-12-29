/* Clears state flags unless D_003F6DF8 is set. */
#include "../include/function_names.h"
extern int D_003F6DF8;
extern int D_003FAC4C;
extern int D_003F786C;
extern char D_003F7E90;
extern void level_select_by_index(int);

void FUN_0015f4d0(int a)
{
    if (D_003F6DF8 == 0) {
        D_003FAC4C = 0;
        D_003F786C = 0;
        D_003F7E90 = 0;
        if (a >= 0)
            level_select_by_index(a);
    }
}
