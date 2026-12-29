#include "../include/function_names.h"
extern char D_003FAE2D;
extern int D_003FAE60;
extern int D_003FAE64;
extern int D_003FAE68;
extern int D_003FAE6C;
extern void FUN_00179e90(int, int);
extern int card_is_busy(void);
extern void FUN_00179dc0(void);

void FUN_00179d48(void)
{
    if (!D_003FAE2D) {
        D_003FAE68 = -1;
        D_003FAE6C = 0;
        D_003FAE60 = 0;
        D_003FAE64 = 0;
        FUN_00179e90(-1, 0);
        if (card_is_busy())
            FUN_00179dc0();
    }
}
