#include "../include/function_names.h"
extern int lump_get_entry(char *, char *, int);
extern int FUN_001a43f8(int, int, float);
extern void FUN_001a36b8(int);

void FUN_001a5b60(char *self, int a1)
{
    if (*(int *)(self + 0x40) == -1) {
        int r = FUN_001a43f8(lump_get_entry(self, self + 0x20, 1), a1, 1.0f);
        *(int *)(self + 0x40) = r;
        FUN_001a36b8(r);
    }
}
