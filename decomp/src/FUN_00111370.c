#include "../include/function_names.h"
extern void lib_memset(void *, int, int);

void FUN_00111370(char *p)
{
    lib_memset(p + 4, 0, 0x20);
    p[1] = 0;
}
