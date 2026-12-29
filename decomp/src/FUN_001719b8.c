/* Copies the table out and returns its count. */
#include "../include/function_names.h"
extern char D_00575DD0[];
extern int D_003FAD8C;
extern void lib_memcpy(void *, const void *, int);

int FUN_001719b8(void *dst)
{
    lib_memcpy(dst, D_00575DD0, D_003FAD8C * 4);
    return D_003FAD8C;
}
