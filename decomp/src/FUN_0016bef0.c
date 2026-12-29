#include "../include/function_names.h"
extern int D_003F78D4;
extern char D_003CFA20[];
extern char D_003CFA38[];
extern int *lump_find_entry(int, char *, int);

void FUN_0016bef0(char *o)
{
    int t;

    t = lump_find_entry(D_003F78D4, D_003CFA20, 1)[1];
    *(int *)(o + 0x758) = t;
    t = lump_find_entry(D_003F78D4, o + 0x654, 1)[1];
    *(int *)(o + 0x75C) = t;
    t = lump_find_entry(D_003F78D4, D_003CFA38, 1)[1];
    *(int *)(o + 0x7A8) = t;
}
