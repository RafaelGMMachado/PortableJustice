/* Clears the 128-byte table and its count. */
#include "../include/function_names.h"
extern char D_00575DD0[];
extern int D_003FAD8C;
extern void lib_memset(void *, int, int);

void FUN_00171580(void)
{
    D_003FAD8C = 0;
    lib_memset(D_00575DD0, 0, 0x80);
}
