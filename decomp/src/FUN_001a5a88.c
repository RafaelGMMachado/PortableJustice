#include "../include/function_names.h"
extern int lump_get_entry(int, int, int);
extern void FUN_001a43f8(int, int, float);

void FUN_001a5a88(int a0, int a1, int a2, float f)
{
    FUN_001a43f8(lump_get_entry(a0, a1, 1), a2, f);
}
