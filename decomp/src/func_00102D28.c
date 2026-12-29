#include "../include/function_names.h"
extern int D_003F85F8;

int script_checkPlayerMinGold(void)
{
    int n = D_003F85F8;
    int i = 1;
    if (i < n) {
    again:
        i++;
        if (i < n)
            goto again;
    }
    return 0;
}
