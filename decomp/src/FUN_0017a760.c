#include "../include/function_names.h"
extern int D_003FAED0;
extern int sceMcSync(int, int, int);
extern int FUN_0017b218(void);

int card_is_busy(void)
{
    if (D_003FAED0 == 1)
        return 1;
    if (sceMcSync(1, 0, 0) != -1)
        return 1;
    if (FUN_0017b218())
        return 0;
    return 1;
}
