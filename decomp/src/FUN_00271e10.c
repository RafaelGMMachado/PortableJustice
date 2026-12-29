#include "../include/function_names.h"
extern char D_003BCF48[];
extern void BreakableCar_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void StandardModel_destroy(char *, int);

void PoliceCar_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003BCF48;
    StandardModel_destroy((void *)((char *)self + 0x288), 2);
    StandardModel_destroy((void *)((char *)self + 0x258), 2);
    StandardModel_destroy(self + 0x228, 2);
    BreakableCar_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
