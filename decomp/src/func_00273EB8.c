#include "../include/function_names.h"
int CreatureAnimation_v9(char *o)
{
    int t = *(int *)(o + 4);
    t = *(short *)(t + 0x88);
    return t;
}
