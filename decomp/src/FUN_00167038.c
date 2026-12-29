#include "../include/function_names.h"
extern void lib_memset(void *, int, int);

void FUN_00167038(char *self, int a1, int a2)
{
    lib_memset(self, 0, 0x38);
    *(int *)self = a2;
    *(int *)(self + 0x14) = a1;
    *(int *)(self + 0x20) = -1;
    *(int *)(self + 0x1C) = -1;
}
