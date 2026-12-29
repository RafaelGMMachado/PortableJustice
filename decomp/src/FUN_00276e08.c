#include "../include/function_names.h"
extern int FUN_00277ba8(void *);

int Creature_v55(void *self)
{
    int r = FUN_00277ba8(self);
    int x;
    if (r == 1)
        return 4;
    x = 0;
    if (r == 2)
        x = 10;
    return x;
}
