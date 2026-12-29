#include "../include/function_names.h"
extern int card_update(int *);

int FUN_0017a7c0(int *p)
{
    int r;
    do {
        r = card_update(p);
        if (*p)
            return 1;
    } while (r);
    return 0;
}
