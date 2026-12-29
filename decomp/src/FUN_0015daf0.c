#include "../include/function_names.h"
extern char *FUN_0015c9f8(int, int *);
extern void FUN_00384ee0(void *, int);

void GadsManagerImpl_v26(int key, int *name, int row, int col)
{
    char *s = FUN_0015c9f8(key, name);
    FUN_00384ee0(s + 0x38, row * *(int *)(s + 0xC) + col);
}
