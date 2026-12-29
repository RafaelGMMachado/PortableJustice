#include "../include/function_names.h"
extern int D_003F736C;
extern void handle_set(char *, int);

void StandardPlayerBot_v4(char *o, int flags, int a)
{
    if (a) {
        handle_set(o + 0x148, a);
        *(int *)(o + 0x164) = D_003F736C;
    } else if (flags & 1) {
        *(int *)(o + 0x164) = D_003F736C;
        handle_set(o + 0x148, 0);
    }
}
