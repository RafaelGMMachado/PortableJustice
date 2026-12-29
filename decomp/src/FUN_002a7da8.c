#include "../include/function_names.h"
extern void FUN_002a8330(void *, int);
int PlanerForceField_v27(void *o, int *buf)
{
    int *start = buf;
    buf++;
    FUN_002a8330(o, buf[-1]);
    return (char *)buf - (char *)start;
}
