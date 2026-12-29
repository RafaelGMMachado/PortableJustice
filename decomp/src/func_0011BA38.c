#include "../include/function_names.h"
int EffectOnFire_v7(char *a, char *b)
{
    *(float *)(a + 0x2C) = *(float *)(b + 0x2C);
    *(int *)(a + 0x30) += *(int *)(b + 0x30);
    return 0;
}
