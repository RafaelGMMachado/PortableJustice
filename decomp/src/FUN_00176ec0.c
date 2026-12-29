#include "../include/function_names.h"
extern int *FUN_00176d48(char *);
extern void FUN_00118290(int, char *);
extern void debug_print(int, char *, char *);
extern void FUN_00350a48(char *, char *);
extern char D_003D0560[];

int *lump_get(char *name)
{
    int *r = FUN_00176d48(name);

    if (r == 0) {
        FUN_00118290(1, name);
        debug_print(2, D_003D0560, name);
        FUN_00350a48(D_003D0560, name);
        *r = 0;
    }
    return r;
}
